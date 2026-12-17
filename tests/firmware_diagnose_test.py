"""Public BOOTSEL diagnostics with no hardware or mode transitions."""

import io
import unittest
from contextlib import redirect_stderr, redirect_stdout
from unittest.mock import patch

import firmware


class DiagnoseTest(unittest.TestCase):
    serial = "0123456789ABCDEF"

    def setUp(self):
        self.commands = []
        self.devices = f"type: RP2350\nchipid: {self.serial}\n"
        self.security = "secure boot: 0\ndebug enable: 1\n"
        self.fail_lock = False

    def transport(self, tool, args, label, timeout):
        self.commands.append(args)
        if args[:2] == ["info", "-d"]:
            return self.devices
        self.assertIn("--ser", args)
        self.assertIn(self.serial, args)
        if args[:2] == ["info", "-b"]:
            return self.devices + self.security + "boot_random: hidden\nboot type: bootsel\n"
        if args[:2] == ["otp", "get"]:
            self.assertEqual(args[2:6], ["-c", "1", "-r", "-n"])
            row = int(args[-1], 16)
            self.assertIn(row, range(0xFF0, 0xFF6))
            if self.fail_lock:
                raise firmware.PicotoolError("access denied")
            return f"ROW {row:#x}: VALUE {0x3C3C3C if row == 0xFF5 else 0:#x}"
        if args[0] == "verify":
            return "OK"
        self.fail(f"Unexpected operation {args}")

    def invoke(self, *args):
        out = io.StringIO()
        with (
            patch.object(firmware, "run", self.transport),
            patch.object(firmware, "tool_path", return_value="picotool"),
            patch.object(firmware, "management_access", side_effect=AssertionError),
            redirect_stdout(out),
            redirect_stderr(out),
        ):
            result = firmware.main(["diagnose", *args])
        self.assertNotIn(self.serial, out.getvalue())
        self.assertNotIn("hidden", out.getvalue())
        return result, out.getvalue()

    def test_read_only_and_redacted(self):
        rc, text = self.invoke()
        self.assertEqual(rc, 0)
        self.assertIn("Possible legacy", text)
        self.assertIn("Secure Boot is off", text)
        self.assertEqual(len(self.commands), 8)

    def test_fused_board_and_unavailable_locks(self):
        self.security = "secure boot: 1\ndebug enable: 1\n"
        self.fail_lock = True
        rc, text = self.invoke("-s", self.serial.lower())
        self.assertEqual(rc, 0)
        self.assertIn("Debug is enabled", text)
        self.assertIn("unknown", text)

    def test_multiple_boards_do_not_trigger_further_io(self):
        self.devices *= 2
        self.assertEqual(self.invoke()[0], 1)
        self.assertEqual(len(self.commands), 1)

    def test_optional_compare(self):
        with patch.object(firmware, "uf2_file", return_value="installed.uf2"):
            self.assertEqual(self.invoke("installed.uf2")[0], 0)
        self.assertEqual(self.commands[-1], ["verify", "installed.uf2", "--ser", self.serial])

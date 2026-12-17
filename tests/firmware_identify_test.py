"""Board identification by Management AID over mocked PC/SC; only the SELECT is sent to non-target readers."""

import unittest
from unittest.mock import MagicMock, call, patch

from smartcard.Exceptions import CardConnectionException, NoCardException

import firmware

SERIAL = "00112233445566AA"
OTHER = "11223344556677BB"
MANAGEMENT_AID = firmware.MANAGEMENT_AID
NOT_SELECTED = ([], 0x6A, 0x82)


def answer_for(serial):
    return ([0, 0, 1, 0, *bytes.fromhex(serial)], 0x90, 0)


def reader(name, answer=None, error=None):
    """Mock reader; its connection either answers the AID or fails to connect."""
    mocked = MagicMock()
    mocked.__str__.return_value = name
    connection = mocked.createConnection.return_value
    if error is not None:
        connection.connect.side_effect = error
    else:
        connection.transmit.return_value = answer
    return mocked, connection


class IdentifyTest(unittest.TestCase):
    def scan(self, readers, **kwargs):
        with patch("smartcard.System.readers", return_value=readers):
            return firmware.management_access(**kwargs)

    def test_board_is_found_by_aid_answer_whatever_its_reader_name(self):
        other, _ = reader("Yubico YubiKey OTP+FIDO+CCID 0", NOT_SELECTED)
        renamed, connection = reader("BlueFunny bf-key OTP Keyboard 0", answer_for(SERIAL))
        self.assertEqual(self.scan([other, renamed]), [SERIAL])
        connection.transmit.assert_called_once_with(MANAGEMENT_AID)

    def test_selected_board_receives_command_after_aid_match(self):
        renamed, connection = reader("BlueFunny bf-key OTP Keyboard 0")
        connection.transmit.side_effect = [answer_for(SERIAL), ([], 0x90, 0)]
        self.assertEqual(self.scan([renamed], serial=SERIAL, command=[0x80, 0x1F, 1, 0, 0]), b"")
        self.assertEqual(connection.transmit.call_args_list, [call(MANAGEMENT_AID), call([0x80, 0x1F, 1, 0, 0])])
        connection.disconnect.assert_called_once()

    def test_pico_all_named_reader_that_does_not_answer_aid_is_ignored(self):
        bad_answers = [NOT_SELECTED, ([], 0x90, 0), (answer_for(SERIAL)[0][:11], 0x90, 0)]
        for answer in bad_answers:
            named, connection = reader("Pico All CCID", answer)
            self.assertEqual(self.scan([named]), [])
            connection.transmit.assert_called_once_with(MANAGEMENT_AID)
            connection.disconnect.assert_called_once()

    def test_empty_and_busy_readers_are_skipped_without_aborting_scan(self):
        empty, empty_connection = reader("Empty 0", error=NoCardException("no card", hresult=0x8010000C - 0x100000000))
        busy, busy_connection = reader("Busy 0", error=CardConnectionException("sharing violation"))
        board, _ = reader("Renamed 1", answer_for(SERIAL))
        self.assertEqual(self.scan([empty, busy, board]), [SERIAL])
        empty_connection.transmit.assert_not_called()
        busy_connection.transmit.assert_not_called()
        busy_connection.disconnect.assert_called_once()

    def test_busy_reader_is_not_fatal_for_listing_or_bootsel_detection(self):
        busy, _ = reader("Busy 0", error=CardConnectionException("sharing violation"))
        self.assertEqual(self.scan([busy]), [])
        with patch.object(firmware, "bootsel_boards", return_value=[SERIAL]):
            with patch("smartcard.System.readers", return_value=[busy]):
                self.assertEqual(firmware.detect_board("tool", None), (SERIAL, "bootsel"))

    def test_busy_board_for_targeted_command_is_reported_as_pcsc_error(self):
        busy, _ = reader("Busy 0", error=CardConnectionException("sharing violation"))
        with self.assertRaisesRegex(firmware.FirmwareError, "PC/SC"):
            self.scan([busy], serial=SERIAL, command=[0x80, 0x1F, 1, 0, 0])
        with self.assertRaisesRegex(firmware.FirmwareError, "Connect exactly"):
            self.scan([busy], serial=SERIAL, command=[0x80, 0x1F, 1, 0, 0], waiting=True)

    def test_serial_filter_keeps_only_selected_board_and_releases_others(self):
        first, first_connection = reader("Renamed A", answer_for(OTHER))
        second, second_connection = reader("Renamed B", answer_for(SERIAL))
        self.assertEqual(self.scan([first, second], serial=SERIAL), [SERIAL])
        first_connection.transmit.assert_called_once_with(MANAGEMENT_AID)
        first_connection.disconnect.assert_called_once()
        second_connection.disconnect.assert_called_once()

    def test_listing_returns_every_board_found_by_aid(self):
        first, _ = reader("Renamed A", answer_for(OTHER))
        second, _ = reader("Pico All CCID", answer_for(SERIAL))
        third, _ = reader("Empty 0", error=NoCardException("no card", hresult=0x8010000C - 0x100000000))
        self.assertEqual(self.scan([first, second, third]), [OTHER, SERIAL])


if __name__ == "__main__":
    unittest.main()

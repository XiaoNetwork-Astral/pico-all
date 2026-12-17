# Pico All

English | [中文](README.zh.md)

Turn a **Waveshare RP2350-One** into a USB security key with FIDO2/U2F, OpenPGP/PIV, SmartCard-HSM and OATH/OTP in one firmware.

## Features

- Passkeys, smart-card keys, one-time passwords and programmable OTP slots
- Desktop management with [PicoForge All](https://github.com/XiaoNetwork-Astral/pico-forge-all)
- Optional security-event logging with signed checkpoints and calendar timestamps
- Per-status light colours, brightness and breathing or steady mode
- Local firmware signing, verified updates and optional Secure Boot / Secure Lock
- Device button confirmation with a default 60-second window

## Download and install

Download the unsigned UF2 from [Releases](https://github.com/XiaoNetwork-Astral/pico-all/releases/latest). The examples use 8.4. Substitute the name of the file you downloaded.

> [!WARNING]
> Published firmware is unsigned. Sign it locally before installation. You can use **PicoForge All → Firmware** with your local signing key. A device with Secure Boot enabled needs a signing key it already trusts. Back up that key offline.

1. Install [picotool 2.3.1+](https://github.com/raspberrypi/picotool/releases) and make it available on PATH, or set the `PICOTOOL` environment variable
2. Open PicoForge All → Firmware, select the UF2 and your secp256k1 PEM signing key, then select **Sign** and **Flash**
3. When the light flashes, press and release the device button (BOOTSEL)

On a blank RP2350-One, hold BOOTSEL while connecting the board, then release it. You can try Pico All without enabling Secure Boot or Secure Lock. Signing a file does not program either setting. Skip security provisioning during evaluation. Back up any credentials using the original firmware before changing products.

For command-line use, download `firmware.py` and `requirements.txt` from this repository:

```sh
python -m pip install -r requirements.txt
python firmware.py sign pico_all-8.4-unsigned.uf2 -k .private/my-key.pem --new-key
python firmware.py --help
```

Use `--new-key` only when creating your first key. Use the same key for later updates. Ordinary Pico All updates preserve stored credentials; reset and erase operations do not.

### If the board returns to BOOTSEL

Leave it in BOOTSEL and use the 8.4 or newer management script. The first command reads public boot information and application page locks. The optional second command also compares the **exact file you installed** with flash.

```sh
python firmware.py diagnose
python firmware.py diagnose pico_all-8.4-unsigned.signed.uf2
```

Neither command reboots the board or writes flash or OTP. Include the report, physical board model, previous firmware and picotool version in your issue. Never share a private key, full OTP dump or flash backup. A valid file signature alone cannot establish that the board trusts its signer.

Here OTP means one-time programmable memory. Starting with 8.4, a board with Secure Boot off can use NO-OTP mode with a recognized legacy Pico Keys layout on page 58 and empty, unlocked pages 56–57. Application storage must be fully erased, contain only the recognized initialization metadata of an empty Pico Keys filesystem, or already use the Pico All format. A page lock alone is inconclusive.

PicoFIDO may have written a device key or certificate even if you never registered a passkey. The firmware treats those files as data and does not import legacy keys or credentials.

Other layouts, incompatible storage or a missing protected root can still prevent startup. Preserve the original data if the layout is uncertain. Erasing flash cannot reset OTP.

## Usage

PicoForge All manages credentials, PINs, status lights, event logs and firmware. FIDO has no factory PIN; create one before managing stored passkeys. Event recording is off by default; enable it on the Audit page. Events recorded before clock synchronization show an unknown date.

| Status | Default colour |
| --- | --- |
| Ready / processing | Cyan |
| Button confirmation | Yellow |
| Firmware update | Blue |
| Success | Green |
| Timeout / error | Red |

Secure Boot and Secure Lock are permanent hardware settings. Review the security setup in PicoForge All before applying them; erasing Flash cannot undo them. RP2350 A2 hardware limitations still apply.

The OTP root protects stored keys. With Secure Boot enabled, debug disabled and empty storage, the device creates its OTP root automatically on boot. A Secure Boot device without this root does not run applications and reboots into BOOTSEL mode. Only devices without Secure Boot derive keys from the public serial number instead ("NO-OTP" mode), which is weaker.

## Build

Requires an Arm toolchain, Pico SDK 2.3.1, CMake 3.31+ and Ninja.

```sh
git clone https://github.com/XiaoNetwork-Astral/pico-all.git
cd pico-all
cmake -S . -B build -G Ninja -DPICO_SDK_PATH=/path/to/pico-sdk
cmake --build build
```

Output: unsigned `build/pico_all.uf2`; the default board is RP2350-One. Protocol and storage tests are in `tests/`.

## License and credits

[AGPL-3.0](LICENSE). Based on [Pico FIDO](https://github.com/polhenarejos/pico-fido), [Pico OpenPGP](https://github.com/polhenarejos/pico-openpgp), [Pico HSM](https://github.com/polhenarejos/pico-hsm) and [Pico Keys SDK](https://github.com/polhenarejos/pico-keys-sdk) by Pol Henarejos and contributors. See the [reviewed revisions](upstream.json).

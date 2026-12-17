# Pico All

English | [中文](README.zh.md)

Pico All turns a **Waveshare RP2350-One** into a USB security key. It supports FIDO2/U2F, OpenPGP, PIV, SmartCard-HSM, and OATH/OTP.

## Installation

### Install a release

Back up your credentials before switching to Pico All. Secure Boot and Secure Lock are optional and irreversible.

1. Download the UF2 file from [Releases](https://github.com/XiaoNetwork-Astral/pico-all/releases/latest).
2. For a new board, hold **BOOTSEL** while connecting it to your computer, then release the button.
3. Open **Firmware** in [PicoForge All](https://github.com/XiaoNetwork-Astral/pico-forge-all), select the UF2 file and your local key, and click **Sign**. If Secure Boot is enabled, use a key the board trusts.
4. Click **Flash** and follow the prompts.

### Build from source

Install the Arm GNU Toolchain, [Pico SDK 2.3.1](https://github.com/raspberrypi/pico-sdk/tree/2.3.1), CMake 3.31+, and Ninja. Replace `/path/to/pico-sdk` with your SDK directory.

```sh
git clone https://github.com/XiaoNetwork-Astral/pico-all.git
cd pico-all
cmake -S . -B build -G Ninja -DPICO_SDK_PATH=/path/to/pico-sdk
cmake --build build
```

Flash `build/pico_all.uf2` using the steps above.

## Support

Report issues on [GitHub](https://github.com/XiaoNetwork-Astral/pico-all/issues). Never include private keys or device backups in your reports.

## License

[AGPL-3.0](LICENSE)

Based on [Pico FIDO](https://github.com/polhenarejos/pico-fido), [Pico OpenPGP](https://github.com/polhenarejos/pico-openpgp), [Pico HSM](https://github.com/polhenarejos/pico-hsm), and [Pico Keys SDK](https://github.com/polhenarejos/pico-keys-sdk) by Pol Henarejos and contributors.

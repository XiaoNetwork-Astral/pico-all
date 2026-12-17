# Pico All

[English](README.md) | 中文

Pico All 是适用于 **Waveshare RP2350-One** 的 USB 安全密钥固件，支持 FIDO2/U2F、OpenPGP、PIV、SmartCard-HSM 和 OATH/OTP。

## 安装

### 安装发行版

从其他固件切换前，请先备份凭据。安全启动和安全锁定均为可选项，开启后无法撤销。

1. 从 [Releases](https://github.com/XiaoNetwork-Astral/pico-all/releases/latest) 下载 UF2 文件。
2. 若为新开发板，请按住 **BOOTSEL** 键接入电脑，随后松开。
3. 在 [PicoForge All](https://github.com/XiaoNetwork-Astral/pico-forge-all) 的「固件」页面选择 UF2 文件和本地密钥，点击「签名」。若已开启安全启动，请使用设备信任的密钥。
4. 点击「刷写」，按提示完成安装。

### 从源码构建

安装 Arm GNU 工具链、[Pico SDK 2.3.1](https://github.com/raspberrypi/pico-sdk/tree/2.3.1)、CMake 3.31+ 和 Ninja。将 `/path/to/pico-sdk` 替换为 SDK 所在目录。

```sh
git clone https://github.com/XiaoNetwork-Astral/pico-all.git
cd pico-all
cmake -S . -B build -G Ninja -DPICO_SDK_PATH=/path/to/pico-sdk
cmake --build build
```

按上述步骤刷写 `build/pico_all.uf2`。

## 支持

通过 [GitHub Issues](https://github.com/XiaoNetwork-Astral/pico-all/issues) 反馈问题。请勿上传私钥或设备备份。

## 许可证

[AGPL-3.0](LICENSE)

本项目基于 Pol Henarejos 及贡献者维护的 [Pico FIDO](https://github.com/polhenarejos/pico-fido)、[Pico OpenPGP](https://github.com/polhenarejos/pico-openpgp)、[Pico HSM](https://github.com/polhenarejos/pico-hsm) 和 [Pico Keys SDK](https://github.com/polhenarejos/pico-keys-sdk) 构建。

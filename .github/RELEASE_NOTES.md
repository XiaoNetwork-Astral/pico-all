> [!WARNING]
> This UF2 file is unsigned. Sign it locally in **[PicoForge All](https://github.com/XiaoNetwork-Astral/pico-forge-all) → Firmware** before flashing. If Secure Boot is enabled, use a key the device trusts. Signing the file does not enable Secure Boot or Secure Lock.

## What's changed

- Improved startup on **Waveshare RP2350-One** boards previously used with Pico Keys. With Secure Boot off, v8.4 recognizes certain legacy devices with erased storage, an empty Pico Keys filesystem or existing Pico All storage. It does not migrate old keys or credentials.
- Added `python firmware.py diagnose` to [firmware.py](https://github.com/XiaoNetwork-Astral/pico-all/blob/v8.4/firmware.py). It reads boot information from a board already in BOOTSEL without writing data or rebooting. You can also pass the UF2 you installed to compare it with flash.
- Updated FIDO PIN and token checks, backup authorization, OATH access control, credential confirmation and Brainpool support. Credentials without an explicit touch policy use the device default.
- Improved smart-card commands, USB initialization, BOOTSEL button handling and HSM file protection. PIV now supplies default card capabilities when no custom object exists.

---

> [!WARNING]
> 此 UF2 文件未签名。刷写前，请在 **[PicoForge All](https://github.com/XiaoNetwork-Astral/pico-forge-all) → 固件** 中使用本地密钥签名。若已开启安全启动，请使用设备信任的密钥。签名不会开启安全启动或安全锁定。

## 更新内容

- 改进 **Waveshare RP2350-One** 从 Pico Keys 切换到 Pico All 时的启动兼容性。未开启安全启动时，v8.4 可识别部分旧设备，支持已擦除的存储区、空的 Pico Keys 文件系统和已有的 Pico All 存储。不会迁移旧密钥或凭据。
- [firmware.py](https://github.com/XiaoNetwork-Astral/pico-all/blob/v8.4/firmware.py) 新增 `python firmware.py diagnose` 命令。可读取已处于 BOOTSEL 模式的设备启动信息，不写入数据或重启设备。也可传入实际刷写的 UF2 文件进行比对。
- 更新 FIDO PIN 与令牌检查、备份恢复授权、OATH 访问控制、凭据按键确认和 Brainpool 支持。未指定按键策略的凭据沿用设备默认值。
- 改进智能卡命令、USB 初始化、BOOTSEL 按键处理和 HSM 文件保护。未自定义卡能力对象时，PIV 会提供默认值。

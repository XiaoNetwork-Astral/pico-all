## Pico All 8.4

This unsigned UF2 targets the **Waveshare RP2350-One**. Sign it locally with PicoForge All or `firmware.py`. Signing a file leaves Secure Boot and Secure Lock unchanged. Devices that enforce Secure Boot need a key they already trust.

- Added a startup compatibility check for boards with a recognized legacy Pico Keys page 58, Secure Boot off and empty, unlocked pages 56–57. Supported storage includes erased flash, a recognized empty Pico Keys filesystem and existing Pico All storage. No legacy keys or credentials are imported.
- Added `python firmware.py diagnose` for boards already in BOOTSEL. An optional UF2 argument compares the installation with the file.
- Updated FIDO PIN and token checks, backup authorization, OATH access control, credential confirmation and Brainpool support. Credentials without an explicit touch policy now follow the device default.
- Updated smart-card command handling, USB initialization, BOOTSEL polling and HSM file protections. PIV now supplies default card capabilities when no custom object exists.

If startup fails, preserve the original data and follow the [BOOTSEL troubleshooting steps](https://github.com/XiaoNetwork-Astral/pico-all/blob/v8.4/README.md#if-the-board-returns-to-bootsel). Do not provision security settings as a troubleshooting step.

---

## Pico All 8.4 中文说明

此未签名固件适用于 **Waveshare RP2350-One**。请用 PicoForge All 或 `firmware.py` 在本地签名。签名不会改变安全启动或安全锁定设置。已开启安全启动的设备仍需使用已有的受信任密钥。

- 增加旧版 Pico Keys 第 58 页的格式识别。适用条件为安全启动关闭、第 56 至 57 页未使用且未锁定。支持已擦除的应用存储区、可识别的旧版 Pico Keys 空文件系统和已有的 Pico All 文件系统。不会导入旧密钥或旧凭据。
- 新增 `python firmware.py diagnose`。设备已在 BOOTSEL 时可读取公开状态，也可提供 UF2 文件比对写入内容。
- 更新 FIDO PIN、令牌权限、备份恢复授权、OATH 访问控制、凭据按键确认和 Brainpool 支持。未明确指定按键策略的凭据现在遵循设备默认值。
- 更新智能卡命令处理、USB 初始化、BOOTSEL 按键读取和 HSM 文件保护。PIV 缺少自定义卡能力对象时会提供默认值。

遇到启动问题时，请保留原始数据并参阅[排查步骤](https://github.com/XiaoNetwork-Astral/pico-all/blob/v8.4/README.zh.md#设备反复进入-bootsel-时)。请勿为了排查问题而写入永久安全设置。

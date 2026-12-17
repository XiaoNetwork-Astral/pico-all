# Pico All

[English](README.md) | 中文

将 **Waveshare RP2350-One** 变成 USB 安全密钥，在同一固件中使用 FIDO2/U2F、OpenPGP/PIV、SmartCard-HSM 和 OATH/OTP

## 功能

- 通行密钥、智能卡密钥、动态口令和可编程 OTP 槽位
- 使用 [PicoForge All](https://github.com/XiaoNetwork-Astral/pico-forge-all) 管理设备
- 可选安全事件记录，支持签名验证和日历时间
- 各状态独立设置指示灯颜色、亮度和呼吸／常亮模式
- 本地固件签名、写入校验，以及可选的安全启动和安全锁定
- 需要按键确认的操作默认等待 60 秒

## 下载与安装

从 [Releases](https://github.com/XiaoNetwork-Astral/pico-all/releases/latest) 下载未签名的 UF2。下方命令以 8.4 为例，使用时请替换为实际文件名。

> [!WARNING]
> 请在安装前使用 **PicoForge All → 固件** 在本地签名。已开启安全启动的设备需要使用它已经信任的签名密钥，请妥善离线备份。

1. 安装 [picotool 2.3.1+](https://github.com/raspberrypi/picotool/releases)，将其加入 PATH，或设置 `PICOTOOL` 环境变量
2. 打开 PicoForge All → 固件，选择 UF2 文件和 secp256k1 PEM 签名密钥，依次点击“签名”和“刷写”
3. 指示灯闪烁时，按下并松开设备按键（BOOTSEL）

使用空白 RP2350-One 时，按住 BOOTSEL 接入电脑，然后松开。试用 Pico All 无需开启安全启动或安全锁定，给文件签名也不会写入这两项硬件设置。试用期间请跳过安全配置流程。已有凭据的设备请先在原固件中完成备份。

命令行用户可从本仓库下载 `firmware.py` 和 `requirements.txt`：

```sh
python -m pip install -r requirements.txt
python firmware.py sign pico_all-8.4-unsigned.uf2 -k .private/my-key.pem --new-key
python firmware.py --help
```

仅首次创建密钥时使用 `--new-key`，后续更新沿用原密钥；普通固件更新会保留已有凭据，重置和擦除操作则会删除相应数据

### 设备反复进入 BOOTSEL 时

保持设备处于 BOOTSEL，使用 8.4 或更新版本的管理脚本读取固件信息、启动状态和应用页锁标记。第二条命令可选，用于比较 Flash 与**实际刷入的那个文件**。

```sh
python firmware.py diagnose
python firmware.py diagnose pico_all-8.4-unsigned.signed.uf2
```

诊断不会重启设备，也不会写入 Flash 或 OTP。反馈时请附上诊断输出、实际板型、此前使用的固件和 picotool 版本。不要提供私钥、完整 OTP 转储或 Flash 备份。文件签名有效并不能证明设备信任该签名密钥。

这里的 OTP 指 RP2350 的一次性可编程存储。自 8.4 起，未开启安全启动的旧板在同时满足以下条件时可进入 NO-OTP 模式。

- 第 58 页符合可识别的旧版 Pico Keys 完整格式。仅凭锁标记无法判断。
- 第 56、57 页空白且未锁定。
- 应用存储区已完全擦除、仅含可识别的旧版 Pico Keys 空文件系统初始化信息，或已有 Pico All 文件系统。

即使没有注册过通行密钥，PicoFIDO 也可能已写入设备密钥或证书。这类存储不会被当作空文件系统。固件不会导入旧密钥或迁移旧凭据。其他 OTP 格式、无法识别的存储或受保护设备缺少根密钥，仍可能导致启动失败。情况不明时请先保留原始数据，擦除 Flash 无法重置 OTP。

## 使用

PicoForge All 可管理凭据、PIN、指示灯、审计日志和固件；FIDO 没有默认 PIN，管理已存储的通行密钥前需先设置 PIN；事件记录默认关闭，可在“审计”页面开启；设备校时前记录的事件会显示“时间未知”

| 状态 | 默认颜色 |
| --- | --- |
| 就绪／处理中 | 青色 |
| 等待按键确认 | 黄色 |
| 固件更新 | 蓝色 |
| 成功 | 绿色 |
| 超时／错误 | 红色 |

安全启动和安全锁定属于永久硬件设置，操作前请核对 PicoForge All 中的安全配置说明；擦除 Flash 无法撤销这些设置，也无法消除 RP2350 A2 本身的硬件限制

OTP 根用于保护已存储的密钥。开启安全启动、关闭调试且存储为空时，设备会在启动时自动生成 OTP 根。已开启安全启动但缺少 OTP 根的设备不会运行应用，并会重启进入 BOOTSEL 模式。只有未开启安全启动的设备才会改为由公开的序列号派生密钥（“NO-OTP”模式），这种方式较弱

## 构建

需要 Arm 工具链、Pico SDK 2.3.1、CMake 3.31+ 和 Ninja

```sh
git clone https://github.com/XiaoNetwork-Astral/pico-all.git
cd pico-all
cmake -S . -B build -G Ninja -DPICO_SDK_PATH=/path/to/pico-sdk
cmake --build build
```

默认目标为 RP2350-One，生成未签名的 `build/pico_all.uf2`；协议和存储测试位于 `tests/`

## 许可与致谢

采用 [AGPL-3.0](LICENSE)，基于 Pol Henarejos 及贡献者维护的 [Pico FIDO](https://github.com/polhenarejos/pico-fido)、[Pico OpenPGP](https://github.com/polhenarejos/pico-openpgp)、[Pico HSM](https://github.com/polhenarejos/pico-hsm) 和 [Pico Keys SDK](https://github.com/polhenarejos/pico-keys-sdk)；参见[上游核对版本](upstream.json)。

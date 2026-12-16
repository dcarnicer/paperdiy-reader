# PaperDIY Reader

**语言：** [Español](README.md) · [English](README.en.md) · **简体中文** · [日本語](README.ja.md)

面向 **M5Stack PaperDIY**（ESP32-S3 + 4.7 英寸 ED047TC1 电子墨水屏，960×540，
16 级灰度）的功能丰富的阅读固件，基于
[CrossPoint Reader](https://github.com/crosspoint-reader/crosspoint-reader)
2.1（`develop` 分支，MIT）构建。目标不是 POC：而是一个具备书库、设置、字体、词典、同步、
OPDS/Calibre 以及日常使用所需一切功能的电子书阅读器。

从 `2.0.0-12` 起，它也以实验性方式支持 **Waveshare ESP32-S3-ePaper-3.97**
（见 [Waveshare ESP32-S3-ePaper-3.97](#waveshare-esp32-s3-epaper-397实验性)）。

> **最后版本：** `2.1.0-9` 是本 fork 为 Waveshare 3.97 提供镜像的最后一个版本；
> 上游已发布 `crosspoint-2.1.0-ws397.bin`，fork 的下一个版本将仅为 PaperDIY。

> **状态：** 固件已在真实 PaperDIY 上编译、启动，并用于日常阅读。最新发布：
> [`2.1.0-9`](https://github.com/dcarnicer/paperdiy-reader/releases/latest)（2026-12-16），基于 CrossPoint
> `2.1.0`（`ebccd997`）和 FreeInk SDK `f588436f`。它的 `make smoke`（25 步）
> 已在 PaperDIY 上通过。
>
> 已在硬件上验证：屏幕、按键、电池、SD、Wi-Fi、网页界面、EPUB 阅读、OPDS、
> Calibre 无线传输、KOReader Sync、OTA、USB 存储、StarDict 词典、带封面的
> 自动休眠，以及 250+ 页无错误、无泄漏的连续阅读。待完成：配对真实的 BLE
> 遥控器、测量休眠电流，以及长时间阅读后目视检查残影。验证历史见
> [`CHANGELOG.md`](CHANGELOG.md)（西班牙语）、
> [`docs/paperdiy/06-porting.zh-CN.md`](docs/paperdiy/06-porting.zh-CN.md) 和
> [`docs/paperdiy/12-serial-testing.md`](docs/paperdiy/12-serial-testing.md)
> （西班牙语）。
>
> **下游分支：** `main` 镜像 `upstream/develop`；`paperdiy` 是我们的工作
> 分支。`freeink-sdk` 已内置到仓库，因此克隆后无需子模块即可编译。见
> [`docs/paperdiy/10-fork-maintenance.md`](docs/paperdiy/10-fork-maintenance.md)。

## 安装

在 PaperDIY 上：

- **M5Burner**（最简单）：选择 *M5Stack PaperDIY*，找到
  **CrossPoint for PaperDIY (community port)**；如果板子上装有其他固件，先按
  *Erase*，再按 *Burn*。
- **M5Launcher**：在 `M5Launcher > OTA` 中安装；见 [M5Launcher](#m5launcher)。
- **esptool**：从[最新发布](https://github.com/dcarnicer/paperdiy-reader/releases/latest)下载
  `crosspoint-paperdiy-latest.bin`，让板子进入下载模式（按住电源键约 10 秒，
  直到红色 LED 闪烁），然后写入 `0x0`（会清除之前固件的设置，但不会删除 SD
  上的书）：

  ```bash
  esptool --chip esp32s3 --port /dev/cu.usbmodemXXXX write-flash 0x0 crosspoint-paperdiy-latest.bin
  ```

插入装有 `.epub` 图书的 FAT32/exFAT microSD 卡并开机。之后的版本可以通过
`Check for Updates`（界面为英文）获取，也可以把 release 中的
`crosspoint-paperdiy-<版本>-ota.bin` 复制到 SD 卡根目录，然后使用
`SD Card Firmware Update`。在 M5Launcher 下，阅读器只会提示有新版本；请从
Launcher 更新。

Waveshare 3.97 使用单独的镜像；见
[对应章节](#waveshare-esp32-s3-epaper-397实验性)。

## 为什么有这个仓库

`melastmohican/m5paperdiy-arduino-examples` 示例仓库证明了屏幕和按键可以
工作，但它的 `EpubReader` 只是 atomic14 阅读器的移植：没有持久化、没有
书库、没有设置、没有 Wi-Fi、没有深度休眠，而且每页都整屏刷新。CrossPoint
已经解决了 EPUB 引擎、排版、字体、SD 缓存、书库、词典、OPDS、Calibre、
KOReader Sync、网页界面和 OTA。缺少的正是 PaperDIY 的板级支持层。

本仓库补上了这一层：

- `freeink-sdk` 中的 `M5PAPER_DIY` 配置（屏幕、按键、电池、电源、唤醒）；
- `BoardPaperDiy`，包含 ED047TC1 并行总线和 **M5PM1** 的 EPD 电源轨；
- 复用 PaperS3 总线的 `paperdiyLgfxConfig`（除 OE 外引脚相同）；
- 通过 M5PM1 读取电池/充电状态；
- 将 PM1 电源键映射为 `BTN_POWER`，电池模式下关机，USB 下回退到深度
  休眠并用 A/B 唤醒；
- PSRAM 中的帧缓冲（`FREEINK_FB_PSRAM`）；
- 可配置的 OTA（`CROSSPOINT_OTA_RELEASES_URL`），避免下载官方固件；
- PlatformIO 环境 `paperdiy`。

## 硬件

| | PaperDIY |
|---|---|
| SoC | ESP32-S3-WROOM-1-N16R8，240 MHz |
| Flash / PSRAM | 16 MB / 8 MB Octal |
| 屏幕 | ED047TC1 4.7 英寸 960×540，16 级灰度，8 位并行总线 |
| 输入 | 2 个用户按键（GPIO4 = A，GPIO3 = B），电源键由 PM1 管理 |
| 电源 | M5PM1；140 mAh 电池；USB-C |
| SD | SPI microSD（SCLK39 / MISO40 / MOSI38 / CS47） |
| 连接 | 2.4 GHz Wi-Fi + BLE 5 |
| 不支持 | 触摸、前置灯、RTC、IMU、音频 |

屏幕总线 **除 OE 外与 M5Paper S3 相同**：D0–D7 =
6,14,7,12,9,11,8,10；CL=16，LE=15，SPH=13，SPV=17，CKV=18，PWR=46。
PaperDIY 还需要 M5PM1 的 EPD 电源轨（GPIO2，通过 SDA41/SCL42 的 I²C
控制），XOE 跟随该电源轨：没有用于 OE 的 GPIO，G45（S3 的 OE）是 FPC-I2S
接口的 MCLK。

### 3D 外壳

M5Stack **PaperDIY Complete Kit** 附带 PLA 打印外壳。我们当前的外壳是
**v21**，以 STL 文件形式放在 [`hardware/3d/v21/`](hardware/3d/v21/)：带 MagSafe
磁吸环凹槽的后盖、前框、A/B 翘板和 C 键（电源）拨杆。旧版本
[`hardware/3d/PaperDIY_kit_completo.3mf`](hardware/3d/PaperDIY_kit_completo.3mf)
是保留三个原装按键的官方模型修改版，可作为 Bambu Studio 项目打开。

原始模型、M5Stack 的 MIT 许可证以及 M2 螺丝警告见
[`hardware/README.zh-CN.md`](hardware/README.zh-CN.md)。

## 操作（两个按键）

CrossPoint 使用 `InputStyle::DigitalTwoButton`，专为两个按键设计：

| 操作 | 动作 |
|---|---|
| **A**（GPIO4）短按 | 上 / 上一页 / 选择上移 |
| **B**（GPIO3）短按 | 下 / 下一页 / 选择下移 |
| **A** 长按 | 返回 / 退出 |
| **B** 长按 | 确认 / 选择 |
| **A + B** | 电源键（电源菜单 / 休眠） |
| 电源短按 | 已配置动作；默认休眠/关机（PM1 将点击事件交给固件） |
| 电源双击 | 硬件关机（如果 PM1 保持启用） |
| 电源约 10 秒 | 下载模式（红色 LED；屏幕可能冻结） |
| 关机状态下按电源 | 开机 |

电源行为与出厂固件不同：当
`PAPERDIY_PM1_APP_POWER_BUTTON=1`（默认）时，PM1 的单击复位被禁用，让点击
事件到达 CrossPoint。如果你更喜欢出厂复位，可使用
`-DPAPERDIY_PM1_APP_POWER_BUTTON=0` 编译；然后使用 A+B 休眠。

导航是主要的硬件限制。计划包括按键重映射、上下文快捷键和 **BLE 翻页器**
（已编译），以便用遥控器或手机翻页。

## 包含功能（继承自 CrossPoint 2.1）

- **EPUB 2/3 引擎**：CSS、图片、断词、字距调整、表格、脚注、章节导航、
  CJK 注音、RTL、专注模式、屏幕方向。
- **书库**：标题/作者索引、封面、最近阅读、搜索、文件浏览器、SD 缓存。
- **阅读**：保存进度、书签、高亮/摘录、跳转到百分比、自动翻页、主题、
  夜间模式、字体和字号。
- **StarDict 词典**和查词。
- **同步**：KOReader Sync、Calibre 无线、OPDS（支持搜索和分页）、WebDAV、
  用于上传图书的网页界面、OTA。
- **格式**：`.epub`、`.xtc/.xtch`、`.txt`、`.bmp`。
- **字体**：内置字体 + SD 卡上的 TTF/OTF。
- **国际化**：35 种界面语言（包含西班牙语）。
- **PaperDIY**：在 `paperdiy` 环境中启用 BLE HID 主机（翻页器）和 USB
  大容量存储。

## 编译

要求：PlatformIO Core、`python3`，首次编译需要联网（隔离的 core 会下载平台、
框架和工具链；约 5 GB）。

```bash
make build
# 等价于：
core="$(make -s core-dir)" && PLATFORMIO_CORE_DIR="$core" python3 scripts/pio_lock.py pio run -e paperdiy
```

生成的固件位于：

```
.pio/build/paperdiy/firmware.bin          # 应用（偏移 0x10000）
.pio/build/paperdiy/firmware.factory.bin  # 完整镜像（偏移 0x0）
```

如果你的全局 `~/.platformio` 正常，也可以直接运行 `pio run -e paperdiy`。
`Makefile` 使用隔离的 core，即使系统里有旧包也能保证构建可复现。core 由
`scripts/pio_core_dir.py` 选择：每个固定的平台版本一个，位于仓库之外，例如
`~/.platformio-cores/pioarduino-55.03.311`（`make -s core-dir` 会打印路径）。
该版本的所有克隆和 worktree 共用它，因此约 5 GB 的内容每个版本只下载一次；
不同版本使用各自的 core。使用 `custom_sdkconfig` 的环境（`default`、`slim`、
`sticky` 等）仍使用检出目录内的 `.platformio-core/`，因为 pioarduino 会在 core
中重新编译框架。要使用其他目录：`make build CORE_DIR=/路径`。
`make`（build、flash、size、clean）、`scripts/build.sh` 和 `scripts/flash.sh`
会锁定 core（`scripts/pio_lock.py`）：如果两个构建使用同一个 core，后启动的会
等待前一个完成。不经过 `pio_lock.py` 直接运行 `pio run` 不加锁。

如果不编译使用 `custom_sdkconfig` 的环境，以前的构建留下的 `.platformio-core/`
已不再使用，可以删除。升级平台版本后，在没有分支使用旧 core 时，从 `~/.platformio-cores` 删除
它；删除 core 会让该版本的所有检出目录重新下载。`.pio/` 是本地缓存（已被 git
忽略），`make build` 会重新生成。

## 烧录

1. 用 USB-C 连接 PaperDIY。
2. 长按电源键约 10 秒，直到红色 LED 闪烁（下载模式）。
3. 首次安装（完整镜像，包含引导程序和分区表）：

```bash
make flash-factory PORT=/dev/cu.usbmodemXXXX
```

仅更新应用（保留引导程序/分区表）：

```bash
make flash PORT=/dev/cu.usbmodemXXXX
```

或者完全手动控制：

```bash
# 应用更新（保留引导程序/分区表）
esptool --chip esp32s3 --port /dev/cu.usbmodemXXXX \
  write_flash 0x10000 .pio/build/paperdiy/firmware.bin

# 首次安装 / 恢复（完整镜像）
esptool --chip esp32s3 --port /dev/cu.usbmodemXXXX \
  write_flash 0x0 .pio/build/paperdiy/firmware.factory.bin
```

首次烧录前，请备份原始固件：

```bash
esptool --chip esp32s3 --port /dev/cu.usbmodemXXXX \
  read_flash 0 0x1000000 paperdiy-original.bin
```

### M5Launcher

使用 [M5Launcher](https://github.com/bmorcelli/Launcher) 3.0.0 或更新版本
（PaperDIY 移植版）时，可以从 `M5Launcher > OTA` 安装
**CrossPoint for PaperDIY (community port)**，也可以通过 SD 卡
（`SD > Install`）、WebUI 或收藏夹安装 release 中的完整镜像
`crosspoint-paperdiy-latest.bin`。它与 M5Burner 上发布的是同一个镜像；
Launcher 只复制应用部分。

> **Launcher 下的 OTA：** 在 M5Launcher 下，阅读器不会自行更新。
> `Check for Updates` 会提示 Launcher 目录中有新版本；请从
> `M5Launcher > OTA` 安装，**然后删除旧版本**，因为 Launcher 会把每个版本
> 装在旧版本旁边。安装了 Launcher 时，不要把 `firmware.bin` 烧录到
> `0x10000`。

阅读器会检测到 Launcher，并显示 `Settings > System > Exit to M5Launcher`；
SD 卡固件更新会被隐藏，因为 OTA 分区由 Launcher 管理。若想唤醒阅读器时不经过
Launcher 的界面，请在 Launcher 中把 `CFG > GPIO on boot starts Launcher` 设为
A：这样只有开机时按住 A 才会进入 Launcher。见
[`docs/paperdiy/13-m5launcher.en.md`](docs/paperdiy/13-m5launcher.en.md)（英文）。

## Waveshare ESP32-S3-ePaper-3.97（实验性）

[Waveshare ESP32-S3-ePaper-3.97](https://www.waveshare.com/esp32-s3-epaper-3.97.htm)
是本 fork 的第二块板子。它使用同一套固件和独立的 env（`ws397`）；支持来自上游（已合并的 CrossPoint #3386 和 FreeInk SDK #218）。

| | Waveshare 3.97 |
|---|---|
| SoC | ESP32-S3-WROOM-1-N16R8，240 MHz |
| Flash / PSRAM | 16 MB / 8 MB Octal |
| 屏幕 | 3.97 英寸 800×480 黑白，SPI 接口的 SSD1677 控制器，灰度通过 LUT 实现 |
| 输入 | 侧面摇杆（上 / OK / 下）和 BOOT；PWR 键不连到固件 |
| 电源 | AXP2101 PMIC（丝印 TG28）：电池与充电 |
| SD | 4 位 SDMMC 的 microSD |
| 其他 | PCF85063 时钟、QMI8658 IMU、2.4 GHz Wi-Fi + BLE 5；ES8311 音频未使用 |

| 按键 | 动作 |
|---|---|
| 上 / 下 | 移动选择；翻页 |
| OK | 确认 |
| BOOT 短按 | 返回 |
| BOOT 长按 | 休眠 |
| 休眠时按 BOOT | 唤醒（需按住片刻） |

板子没有前面板按键，所以不显示按键提示行。

**安装：** 如果想保留板子自带的固件，请先备份（在我们的板子上，用 esptool 一次性读取整个
flash 会失败；见下方链接的文档）。然后从 release 下载 `crosspoint-ws397-latest.bin`，
用 USB-C 连接板子后烧录：

```bash
esptool --chip esp32s3 --port /dev/cu.usbmodemXXXX write-flash 0x0 crosspoint-ws397-latest.bin
```

烧录到 `0x0` 会清除旧固件的设置，但不会删除 SD 卡上的书。之后的版本可以通过
`Check for Updates`（界面为英文）获取（它会在 release 中查找 `crosspoint-ws397-<版本>-ota.bin`）；
也可以把这个文件复制到 SD 卡根目录，然后使用 `SD Card Firmware Update`。自己编译时可以用
`make flash ENV=ws397`。`File Transfer → USB Drive` 可以把 SD 卡挂载到电脑上。
此板子没有 M5Burner 和 M5Launcher。

详情、烧录、备份和限制见
[`docs/paperdiy/15-waveshare-397.md`](docs/paperdiy/15-waveshare-397.md)（西班牙语）。

## 目录结构

```
.
├── src/                  # CrossPoint 应用（活动、阅读器、UI、网络）
├── lib/                  # Epub、GfxRenderer、EpdFont、HAL 等
├── freeink-sdk/          # 硬件 SDK + 板级配置
│   └── libs/hardware/
│       ├── BoardConfig/  # M5PAPER_DIY + M5Pm1
│       └── BoardPaperDiy/# ED047TC1 总线、PM1 电源轨、关机
├── docs/paperdiy/        # 研究、硬件、路线图、移植、Waveshare 3.97
├── docs/upstream/        # CrossPoint 原始 README/用户指南
├── hardware/3d/          # 3D 外壳（v21 和完整套件修改版）
├── platformio.ini        # `paperdiy` 和 `ws397` 环境（+ `-test`）
└── Makefile
```

## 文档

详细文档目前为西班牙语。[文档索引](docs/paperdiy/README.zh-CN.md)、
[用户指南](docs/paperdiy/07-user-guide.zh-CN.md)、
[硬件](docs/paperdiy/01-hardware.zh-CN.md) 和
[移植笔记](docs/paperdiy/06-porting.zh-CN.md) 也提供中文版本。

- [研究与当前状态](docs/paperdiy/00-research.md)
- [硬件与引脚](docs/paperdiy/01-hardware.md)
- [POC 与生态分析](docs/paperdiy/02-current-state.md)
- [功能矩阵](docs/paperdiy/03-feature-matrix.md)
- [架构](docs/paperdiy/04-architecture.md)
- [路线图](docs/paperdiy/05-roadmap.md)
- [移植笔记与验证](docs/paperdiy/06-porting.md)
- [PaperDIY 用户指南](docs/paperdiy/07-user-guide.md)
- [来源](docs/paperdiy/08-sources.md)
- [先前工作：issue #4005 和 PaperDIY PR](docs/paperdiy/09-prior-art.md)
- [维护 fork 与更新上游](docs/paperdiy/10-fork-maintenance.md)
- [issue #4005 评论草稿](docs/paperdiy/11-upstream-note.md)
- [USB 测试（西班牙语）](docs/paperdiy/12-serial-testing.md)
- [M5Launcher（英文）](docs/paperdiy/13-m5launcher.en.md)
- [确定性硬件回归测试（西班牙语）](docs/paperdiy/14-device-regression.md)
- [Waveshare ESP32-S3-ePaper-3.97，实验性（西班牙语）](docs/paperdiy/15-waveshare-397.md)
- [体积与性能审查，2.1.0-7（西班牙语）](docs/paperdiy/16-revision-tamano-rendimiento.md)

## 已知限制

- 仍待测量：LUT、多页后的残影和休眠电流。续航仅在扩展 604050（1500 mAh）
  上实测（放电测试 45.4 小时 / 5,448 页）；原装 140 mAh 套件电池未参与该
  测试，两条曲线仍待正常阅读验证。
- 不支持触摸、前置灯、RTC、IMU 或音频。界面必须用两个按键操作。
- 140 mAh 电池：休眠时固件会请求 PM1 关机。如果 PM1 切断电源（通常
  如此，USB 连接时也一样），只能用电源键重新开机。2026-11-05 验证：
  USB 连接时 A+B 通过 PM1 关机，A 无法唤醒。如果 USB 保持主板供电，
  则回退到深度休眠并用 A/B 唤醒。
- 物理电源键由 M5PM1 管理；固件通过 I²C 事件接收，而不是 GPIO。
- `paperdiy` 环境的 OTA 检查本仓库的发布（`CROSSPOINT_OTA_RELEASES_URL`），
  并下载 `crosspoint-paperdiy-<version>-ota.bin`（`CROSSPOINT_OTA_ASSET_FORMAT`）；
  两者都在 `platformio.ini` 中设置。
- 基础是 CrossPoint 的 `develop` 分支（`2.1.0`），不是上游的稳定版
  （最新稳定版是 `2.0.0`）。

## 致谢与许可

源代码采用 MIT 许可。引擎和大部分代码来自
[CrossPoint Reader](https://github.com/crosspoint-reader/crosspoint-reader)
（Copyright 2025 CrossPoint Reader organization）；硬件 SDK 是
[FreeInk](https://github.com/Free-Ink/freeink-sdk)（MIT）；屏幕由
M5GFX/LovyanGFX 驱动。第三方库保留各自的许可。

**编译后的固件**（发布版和 M5Burner 的 `.bin`）因包含 wolfSSL 而采用
**GPLv3**。每个发布版都附带 `LICENSE`，内含完整许可文本、第三方声明和源码
版本；见 [`licenses/README.md`](licenses/README.md)。

3D 外壳是 [M5Stack](https://github.com/m5stack/M5_Hardware) MIT 模型的修改版，
同样采用 MIT。见 [LICENSE](LICENSE) 和 [NOTICE](NOTICE)。

> 本文是西班牙语 README 的翻译；如有出入，以西班牙语版为准。详细文档目前
> 只有西班牙语。

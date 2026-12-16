<h1 align="center">星轨钟 · Astra Orbit Clock</h1>

<p align="center">
  <strong>简体中文</strong> · <a href="README.en.md">English</a>
</p>

<p align="center">
  144 颗 LED 排成三圈星轨。读时间，只看其中三颗。
</p>

<p align="center">
  <a href="https://github.com/budoyh/Astra-Orbit-Clock/releases/download/rev-b/Astra-Orbit-Clock-RevB.zip"><strong>下载 Rev B 双版工程与固件</strong></a> ·
  <a href="https://oshwhub.com/eda_dtqgvdox/project_znjmlpyc">立创开源工程</a> ·
  <a href="https://www.douyin.com/video/7719489321195097385">抖音原视频</a> ·
  <a href="LICENSE.md">非商用授权</a>
</p>

![星轨钟日蚀版，黑色钟面上的黄、蓝、绿三圈灯在自检时同时亮起](images/cover.jpg)

<p align="center"><em>日蚀版全亮自检 · 持续 5 秒，随后回到三点读时</em></p>

[「听说你很会画 PCB？」](https://www.douyin.com/video/7719489321195097385) 星轨钟从这句挑战开始。我们把时针、分针、秒针的轨迹画在一块直径 146 mm 的圆形 PCB 上。表心的星座围着主控，背面藏着电源接口、按键和时钟电池。

视频展示的是早期设计。**复刻请用 [Rev B](https://github.com/budoyh/Astra-Orbit-Clock/releases/tag/rev-b)**，这一版重新设计了供电、布线和烧录接口。两版的原理图和 PCB 均已通过规则检查，固件通过了桌面逻辑测试，尚未制板实测。页面中的钟面为工程渲染图。

## 三颗灯，几点了？

![星曜版读时示例，黄灯位于左上方，蓝灯位于下方偏右，绿灯位于右上方](images/stellar.jpg)

**20:26:11**。正面朝向自己，USB-C 朝下，从内圈往外读。三圈都沿顺时针方向计数。

| 灯圈 | 怎样读 | 图中亮起的灯 |
| --- | --- | --- |
| 内圈 · 24 颗黄灯 | 24 小时制。上、右、下、左依次是 00、06、12、18 时 | **20 时** · D021 |
| 中圈 · 60 颗蓝灯 | 从正上方顺时针偏 3° 的第一颗算起，这颗是 00 分 | **26 分** · D065 |
| 外圈 · 60 颗绿灯 | 零点和分钟圈对齐，每秒走一格 | **11 秒** · D102 |

位号和读数的顺序不同。比如小时圈的零点是 D017，下一颗是 D016。改灯效时，可以用[灯位映射表](灯位映射.csv)查到每颗灯的坐标、限流电阻和驱动引脚。

## 按键和显示模式

短按背面的 **MODE**，依次切换三种显示模式。星轨动画运行时，DS3231SN 继续计时。

![三种模式示意。三点模式亮 3 颗，拖尾模式亮 8 颗，星轨模式亮 12 颗，外圈反向旋转](images/modes.svg)

| 三点 · Time | 拖尾 · Trail | 星轨 · Orbit |
| :--- | :--- | :--- |
| 时、分、秒各亮一颗 | 额外点亮前一分钟和前四秒的位置 | 每圈四个等距光点，内圈和中圈顺时针转，外圈逆时针转 |

- **第一次校时**　如果三个零点一起闪烁，按 HOUR 或 MIN 开始设置。要从 00:00 开始走，短按 MODE 确认。
- **调整时间**　HOUR 加一小时，MIN 加一分钟，长按连续调整。两者都会把秒清零。
- **检查灯珠**　长按 MODE 约 3 秒，触发 [5 秒全亮自检](images/eclipse.jpg)。首板先验证三点读时，再监测电压和电流做自检。

## 选一块钟面

两版共用固件和元件位置，各自有独立的原理图和 PCB。差别在走线、过孔和阻焊开窗。

| 版本 | 表面工艺 | 贴装文件 |
| --- | --- | --- |
| **01 Stellar · 星曜** | 蓝油白字，白丝印画出彗尾。首次打样建议选这版，用无铅喷锡 | [BOM](贴片/01%20Stellar/BOM.csv) · [坐标](贴片/01%20Stellar/Place.csv) |
| **02 Eclipse · 日蚀** | 黑油白字，装饰图案开窗沉金（ENIG） | [BOM](贴片/02%20Eclipse/BOM.csv) · [坐标](贴片/02%20Eclipse/Place.csv) |

![日蚀版表心特写，土星、弯月和星座围绕 STM32，金色星轨与白丝印分层呈现](images/eclipse-detail.jpg)

日蚀版的金色线条来自顶层接地铜。阻焊开窗露出铜面，沉金后形成星轨。下单时请与板厂确认保留非焊盘开窗和细小阻焊桥，装饰区不要开钢网。月相是固定图案。

## 复刻与烧录

1. **导入工程**　解压[完整包](https://github.com/budoyh/Astra-Orbit-Clock/releases/download/rev-b/Astra-Orbit-Clock-RevB.zip)，用嘉立创 EDA 专业版打开 [星轨钟.epro2](星轨钟.epro2)。按[复刻手册](复刻手册.md)选定一块板，只从这一版导出 Gerber、钻孔和钢网文件。
2. **核对装配**　对照[采购表](采购与贴装.csv)、[正面位号图](正面装配.svg)和[背面位号图](背面装配.svg)。D001–D144 的阴极朝圆外。J1 是裸露的 SWD 触点，贴片清单里要剔除它。
3. **上电前检查**　先读[装配与首测](装配与首测.md)。断电检查短路和极性，确认无误后装入 CR1220。它只负责断电保时，不能充电。首次用限流电源经 USB-C 输入 5 V，检查 5 V 和 3.3 V 电源轨。
4. **烧录固件**　USB-C 只供电。断电接好 ST-LINK，重新供电后在 STM32CubeProgrammer 中选择 SWD，写入 [clock.hex](固件/clock.hex)，校验并复位。若选 [clock.bin](固件/clock.bin)，起始地址填 `0x08000000`。

**背面朝向自己、USB-C 朝下时，J1 从左到右排列如下。**

| 1 · 3V | 2 · CK | 3 · G | 4 · IO | 5 · RST |
| --- | --- | --- | --- | --- |
| VTref，只检测电压 | SWCLK | GND | SWDIO | NRST |

请用板上的 USB-C 单独供电，不要向 J1 注入电源。全亮自检时，分别测 U2、U9、U16 的 16 脚相对各自 8 脚的电压。任一处低于 4.5 V，或出现错灯、复位、异常升温，立即停止测试。

## 写自己的灯效

STM32F103C8T6 直接驱动 24 颗小时灯，15 片串联的 SN74HCT595 负责另外 120 颗。两条路径都由 [clock.c](固件/clock.c) 中的 `pixel()` 处理，写灯效时只需在 `render()` 里指定灯圈和位置。

例如，在空白帧上点亮图中的三颗灯，位置用时间读数表示。

```c
Frame f = {0};
pixel(&f, 0, 20);  // D021
pixel(&f, 1, 26);  // D065
pixel(&f, 2, 11);  // D102
```

<details>
<summary><strong>编译固件与运行桌面测试</strong></summary>

安装 Arm GNU Toolchain，把 `arm-none-eabi-gcc`、`arm-none-eabi-size` 和 `arm-none-eabi-objcopy` 加入 PATH。在仓库根目录打开 PowerShell，运行[构建脚本](固件/build.ps1)。

```powershell
./固件/build.ps1
```

[桌面测试](固件/verify.c)使用本机 GCC，无需接板。在已安装 GCC 的终端中，从仓库根目录运行以下命令。

```sh
gcc -std=c11 -O2 固件/verify.c -o verify
./verify
```

程序会逐秒检查全天 86,400 个时刻的时间解码和四种状态下的亮灯数，并打印 144 路映射。修改亮灯数量后，请同步更新测试预期。实际亮度、温升和断电保时仍需用样板验证。

</details>

## 分享与授权

设计和固件开发使用了 Codex 辅助。欢迎在 [Issues](https://github.com/budoyh/Astra-Orbit-Clock/issues) 晒出成品、记录首测数据或分享新灯效。如果喜欢这块板，也欢迎给[原视频](https://www.douyin.com/video/7719489321195097385)点赞、收藏，转给想一起复刻的朋友。

原创设计文件、图文和渲染图采用 [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/deed.zh-hans)。分享时请署名、注明改动，改编作品须按相同方式共享。固件另按[非商用许可](LICENSE.md)提供。商业使用请先取得授权。

<h1 align="center">Astra Orbit Clock · 星轨钟</h1>

<p align="center">
  <a href="README.md">简体中文</a> · <strong>English</strong>
</p>

<p align="center">
  144 LEDs trace three orbits. Just three lights tell the time.
</p>

<p align="center">
  <a href="https://github.com/budoyh/Astra-Orbit-Clock/releases/download/rev-b/Astra-Orbit-Clock-RevB.zip"><strong>Download both Rev B designs and firmware</strong></a> ·
  <a href="https://oshwhub.com/eda_dtqgvdox/project_znjmlpyc">OSHWHub</a> ·
  <a href="https://www.douyin.com/video/7719489321195097385">Watch on Douyin</a> ·
  <a href="LICENSE.md">Noncommercial terms</a>
</p>

![Eclipse during the all-LED self-test, with yellow, blue and green rings around the black and gold dial](images/eclipse.jpg)

<p align="center"><em>Eclipse lights all 144 LEDs for a five-second self-test, then returns to three-point timekeeping.</em></p>

[“I hear you're good at PCB design.”](https://www.douyin.com/video/7719489321195097385) That challenge led to a clock built around the paths its hands would trace. The dial is a 146 mm circular PCB. Constellations surround the microcontroller at the center, while the USB-C port, buttons and backup cell sit on the back.

The video shows an early design. **Use [Rev B](https://github.com/budoyh/Astra-Orbit-Clock/releases/tag/rev-b) for your build.** It has a revised power supply, routing and programming interface. Both designs passed schematic and PCB rule checks. The firmware passed host-side logic tests. The boards have yet to be fabricated and tested. The images are PCB renders.

## What time is it?

![Stellar with a yellow light at the upper left, a blue light just right of the bottom and a green light at the upper right](images/stellar.jpg)

**20:26:11.** Face the front of the board with the USB-C port at the bottom. Read from the center out. All three rings count clockwise.

| Ring | How to read it | LED in the image |
| --- | --- | --- |
| Inner · 24 yellow | The top, right, bottom and left positions mark 00, 06, 12 and 18 hours. | **20 h** · D021 |
| Middle · 60 blue | Minute 00 is the first LED clockwise from the top, offset by 3°. | **26 min** · D065 |
| Outer · 60 green | Second 00 lines up with minute 00. The light advances one step per second. | **11 s** · D102 |

PCB reference numbers follow a different order. D017 marks midnight and D016 marks 01:00. The [LED map](灯位映射.csv) lists the coordinates, resistor and driver pin for every position.

## Controls and display modes

Tap **MODE** on the back to cycle through the three displays. The DS3231SN real-time clock keeps time while the animation runs.

![Time lights three LEDs, Trail lights eight, and Orbit lights twelve with the outer ring moving in reverse](images/modes.svg)

| Time | Trail | Orbit |
| :--- | :--- | :--- |
| One light each for hours, minutes and seconds. | Adds the previous minute and the four previous seconds. | Four evenly spaced lights per ring. The inner and middle rings turn clockwise. The outer ring runs in reverse. |

- **First start** — If the three zero positions blink together, press HOUR or MIN to set the time. To start at 00:00, tap MODE to confirm.
- **Set the time** — HOUR advances one hour and MIN advances one minute. Hold either to repeat. Both reset seconds to zero.
- **Test the LEDs** — Hold MODE for about three seconds to start the [five-second self-test](images/cover.jpg). On a new board, verify Time mode first and monitor voltage and current during the test.

## Choose a dial

Both editions share the firmware and component placement. Each has its own schematic and PCB, with different routing, vias and solder mask openings.

| Edition | Finish | Assembly files |
| --- | --- | --- |
| **01 Stellar · 星曜** | White silkscreen draws comet tails over blue solder mask. We recommend lead-free HASL for a first build. | [BOM](贴片/01%20Stellar/BOM.csv) · [Placement](贴片/01%20Stellar/Place.csv) |
| **02 Eclipse · 日蚀** | Black solder mask, white silkscreen and exposed copper finished with immersion gold (ENIG). | [BOM](贴片/02%20Eclipse/BOM.csv) · [Placement](贴片/02%20Eclipse/Place.csv) |

![Saturn, a crescent moon and constellations around the STM32 on the Eclipse dial](images/eclipse-detail.jpg)

The gold artwork on Eclipse follows openings in the solder mask over the top ground pour. Ask your fabricator to preserve the decorative openings and narrow mask bridges. Keep the artwork out of the paste stencil. The lunar phases are fixed artwork.

## Build and flash

1. **Open the project.** Extract the [Rev B package](https://github.com/budoyh/Astra-Orbit-Clock/releases/download/rev-b/Astra-Orbit-Clock-RevB.zip) and import [星轨钟.epro2](星轨钟.epro2) in JLCEDA Pro. Choose one edition and export its Gerbers, drill and stencil files together. The [build guide](复刻手册.md) is in Chinese.
2. **Check assembly.** Compare the [parts list](采购与贴装.csv) with the [front](正面装配.svg) and [back](背面装配.svg) placement drawings. The cathodes of D001–D144 face the outer edge. Exclude J1 from pick-and-place. It consists of bare SWD pads.
3. **Check power.** With all power disconnected, check for shorts and verify polarity before fitting the CR1220. The non-rechargeable cell backs up the clock only. Use a current-limited 5 V supply through USB-C for first power-up and check the 5 V and 3.3 V rails. See the [first-board checklist](装配与首测.md) in Chinese.
4. **Flash the firmware.** USB-C supplies power only. With power off, connect an ST-LINK to J1. Power the board, select SWD in STM32CubeProgrammer, write [clock.hex](固件/clock.hex), verify and reset. For [clock.bin](固件/clock.bin), set the start address to `0x08000000`.

**J1 pinout from left to right, looking at the back with USB-C at the bottom**

| 1 · 3V | 2 · CK | 3 · G | 4 · IO | 5 · RST |
| --- | --- | --- | --- | --- |
| VTref, sense only | SWCLK | GND | SWDIO | NRST |

Power the board through USB-C. Never feed power into J1. During the all-LED test, measure pin 16 relative to pin 8 on each of U2, U9 and U16. Stop immediately if any reading falls below 4.5 V, the wrong LEDs light up, the board resets or a part heats up unexpectedly.

## Write a display mode

The STM32F103C8T6 drives the 24 LEDs on the hour ring directly. A chain of 15 SN74HCT595 shift registers drives the other 120. The `pixel()` function in [clock.c](固件/clock.c) handles both paths, so an effect in `render()` only needs a ring number and a position.

To recreate the three lights in the Stellar image, start with an empty frame and use the time values as positions.

```c
Frame f = {0};
pixel(&f, 0, 20);  // D021
pixel(&f, 1, 26);  // D065
pixel(&f, 2, 11);  // D102
```

<details>
<summary><strong>Build the firmware and run the host tests</strong></summary>

Install the Arm GNU Toolchain and put `arm-none-eabi-gcc`, `arm-none-eabi-size` and `arm-none-eabi-objcopy` on your PATH. Run the [build script](固件/build.ps1) in PowerShell from the repository root.

```powershell
./固件/build.ps1
```

The [host test](固件/verify.c) uses a native GCC compiler and runs without a board. From the repository root, run the following commands.

```sh
gcc -std=c11 -O2 固件/verify.c -o verify
./verify
```

The test checks time decoding and LED counts in all four states for each of the 86,400 seconds in a day. It then prints the mapping for all 144 outputs. Update the expected counts if your effect changes them. Brightness, temperature rise and battery-backed timekeeping still need bench testing.

</details>

## Share your build

Codex assisted with PCB design and firmware development. Share a photo, measurements or a new display mode in [Issues](https://github.com/budoyh/Astra-Orbit-Clock/issues). If you enjoyed the [original video](https://www.douyin.com/video/7719489321195097385), give it a like, save it, or send it to a friend who would build one with you.

The original design files, documentation and renders use [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/). Credit the author, identify changes and share adaptations under the same terms. The firmware has [separate noncommercial terms](LICENSE.md). Commercial use requires prior permission.

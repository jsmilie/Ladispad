# ⌨ Ladispad
[![Visits Badge](https://badges.pufler.dev/visits/ajmandourah/Ladispad)](https://badges.pufler.dev) [![GitHub license](https://img.shields.io/github/license/ajmandourah/Ladispad)](https://github.com/ajmandourah/Ladispad/blob/main/LICENSE) [![GitHub forks](https://img.shields.io/github/forks/ajmandourah/Ladispad)](https://github.com/ajmandourah/Ladispad/network) ![GitHub all releases](https://img.shields.io/github/downloads/ajmandourah/Ladispad/total)

Ladispad is a custom-made 11 key macropad with 2 rotary encoders designed for the **simplicity** and the **ease of assembly for non technical users**. 
Macropads are not a new thing. Browsing the internet will lead to to dozens of open-source macropads that let you print your own PCB and assemble it at home, but most of these macropads use matrixes, which will force you to solder diodes adding a little complexity to the process.

Ladispad uses a **direct pin** approach. That means you **don't need to solder diodes**. Additionally, I managed to add 2 rotary encoders and a fully customizable OLED screen, which can be omitted if you choose.

Ladispad uses a Pro Micro as its main controller. It's very affordable, and there are many variants with different USB ports and sizes. **I designed the PCB so it will be compatible which whatever you choose**.

![Ladispad PCB showing promicro compatibility](/images/IMG-20211108-WA0001.jpg) 

The Ladispad works with [Vial](https://get.vial.today/), so you can change its keys and encoders without flashing the firmware every time.

This fork adds firmware that lets a PC app such as [AppKeys](https://github.com/jsmilie/appkeys) draw on the OLED. **To put it on your pad, see [Flash the firmware](#flash-the-firmware).**

Included are the SVG files for the acrylic cases I made for the pad. You can laser cut it using the online service provider of your choice.

## 👍 What makes the Ladispad unique: 

- Minimal components needed to have a fully functional macropad
- 2 Rotary encoders implemented with extra function with layer switching
- Compatible with different Pro Micro sizes
- Acrylic case cutout included

## 📃 Things you need to get the whole experience:

- Pro Micro (micro USB, mini USB, USB-C)
- 9 cherry MX style switches
- 2 Rotary Encoders (EC11)
- OLED display 128x32 (SSD1306)
- The laser cut acrylic case
- 4 M3 screws

## ⁉ How to make your own:

- Ordering the PCB
  - Download gerber.zip from the [original project's release page](https://github.com/ajmandourah/Ladispad/releases)
  - Order the PCB from a PCB manufacturer site, I have used PCBway and it cost 5$ + shipping for 5 PCBs
- Making the Case
  - Download case.zip from the same release page
  - Submit the files to a laser cutting service provider, or cut it yourself if you are blessed with a laser cutter. I can recommend Elecrow, pretty cheap and reliable.
  - The thickness of the parts is as follows:
    - The top and bottom layers are **3 mm**
    - The middle layers (middle layer 1 and middle layer 2) are **8 mm**
- Buy the parts listed above
- Solder the Pro Micro, switches, rotary encoders, and the OLED screen
- [Flash the firmware](#flash-the-firmware) before assembling the case, because you need to reach two pins on the Pro Micro
- Enjoy your new macropad

## Flash the firmware

These steps are for Windows and a Pro Micro with an ATmega32U4 chip. The same steps work for a new pad and for updating one.

**Use `ladis_vial_screen.hex`.** The files on the original project's release page, and `ladis_vial.hex` in this repo, are older and don't support AppKeys.

1. **Save your layout** if the pad already has one you want to keep. In Vial, choose **File > Save current layout**. Flashing can reset it. Then close Vial.
2. **Download the firmware.** Open [ladis_vial_screen.hex](ladis_vial_screen.hex) and click the **Download raw file** button at the top right of the file.
3. **Install [QMK Toolbox](https://github.com/qmk/qmk_toolbox/releases)** and open it.
4. Click **Open** and choose the file you downloaded. Check that the MCU is **ATmega32U4**, then tick **Auto-Flash**.
5. **Plug in the pad.** Unplug any other Pro Micro or Arduino board first.
6. **Reset the board.** With a piece of wire or tweezers, briefly touch the pins marked **RST** and **GND** together on the Pro Micro. They are next to each other. If nothing happens within 5 seconds, touch them twice quickly.
7. Toolbox finds the board and flashes it, which takes a few seconds. **Don't unplug the pad** until it says the flash is complete. The pad then restarts and shows the Ladispad logo.

### After flashing

A new pad starts with these keys:

| | | | Dial |
|---|---|---|---|
| F13 | F14 | F15 | |
| F16 | F17 | F18 | Top: scroll, press for Home |
| Ctrl | F19 | F20 | Bottom: volume, press to mute |

**F13 to F20 don't do anything in most apps, so the pad can seem dead even when it works.** Give them a job in one of these:

- **[AppKeys](https://github.com/jsmilie/appkeys/releases/latest)** (Windows) chooses what each key does in each app and uses the screen. Your pad appears under **Settings > Devices**.
- **[Vial](https://get.vial.today/)** changes what the pad itself sends, and can load the layout you saved. Close it when you use AppKeys, because AppKeys pauses while Vial is open.

### If something goes wrong

- **Toolbox doesn't react to the reset:** the board only waits for about 8 seconds, so have Auto-Flash ticked first. Try touching the pins twice quickly, and make sure your USB cable carries data and isn't charge-only.
- **The flash fails or stops halfway:** reset the board again. The part that accepts new firmware isn't overwritten, so you can always retry.
- **The screen is dark:** press a key. The logo turns off a minute after the last key press to protect the OLED.
- **The keys are mixed up:** hold **Key 1 and Key 7** (top left and bottom left) while plugging in the pad. This puts back the keys shown above and clears macros.

### Flash from the command line

With [avrdude](https://github.com/avrdudes/avrdude/releases), reset the board and run this within 8 seconds. Replace `COM10` with the port that appears in Device Manager after the reset.

```
avrdude -p atmega32u4 -c avr109 -P COM10 -D -U flash:w:ladis_vial_screen.hex:i
```

## For developers

- To build the firmware, copy this repo to `keyboards/ladis` in vial-qmk and run `make ladis:vial`. The included file was built with vial-qmk from September 2022.
- Every build gets a new ID, and the pad resets its layout when the ID changes.
- The messages an app can send to the screen are described in `keymaps/vial/screen.h`.
- `sh tests/run.sh` in QMK MSYS checks the screen and reset code on the PC.
## 📷 Images:

![](/images/20211129_065114-01.jpeg) 
![](/images/20211129_065213-01.jpeg)
![](/images/20211129_065248-01.jpeg)

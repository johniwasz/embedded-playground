# 02 - Animated OLED display

This is designed to fit into the [Cyberpunk Mini Alley](https://minialley.com/products/neo-ramen-minialley). It comes with a four AA battery power source and supplies 6V to the LEDs. This project accomplishes two goals:

1. Replace the battery supply with a regulated 6 V DC supply from 5 V USB.
1. Add an OLED display with rotating cyberpunk themed images.

## Powering the alley from USB

**One USB cable can power the entire Cyberpunk Alley.** With USB connected, use the Pico 2's VBUS pin to supply the Pololu U3V16F6 regulator. VBUS carries the USB supply's nominal 5 V; see the [Pico 2 pinout](https://pip-assets.raspberrypi.com/categories/1005-raspberry-pi-pico-2/documents/RP-008301-DS-1-Pico-2-Pinout.pdf#page=1).

```mermaid
flowchart TD
    A["5 V USB supply"] --> B["Pico 2"]
    B -->|"3.3 V"| C["OLED"]
    B -->|"VBUS 5 V"| D["U3V16F6"]
    D -->|"6 V"| E["Alley lighting"]
```

### Pico 2 to Pololu U3V16F6

| Raspberry Pi Pico 2 | Pololu U3V16F6 |
| --- | --- |
| VBUS, physical pin 40 | VIN |
| GND, physical pin 38 | GND |

### Pololu U3V16F6 to alley lighting

| Pololu U3V16F6 | Alley lighting |
| --- | --- |
| VOUT | 6 V positive |
| GND | Negative |

The OLED remains connected to the Pico's 3.3 V supply. Confirm that the total lighting load is within the regulator's rating and that the USB power source and cable can supply the required current.

This Arduino sketch targets a Raspberry Pi Pico 2 and a 128 × 128 SH1107 monochrome OLED display connected over I²C. It plays a rotating sequence of animated, retro-futuristic adverts; one example is the Neo-Ramen noodle counter. Every so often, a pirate animation interrupts the regular sequence.

## Files

- [`02-display.ino`](./02-display.ino) initializes the OLED and plays the animations. It also prints the name of each advert to the Serial Monitor.
- [`AdFrames.h`](./AdFrames.h) contains the 128 × 128 bitmap frames used by the sketch.
- [`Preview.gif`](./Preview.gif) previews the Neo-Ramen animation.
- [`3d-print/README.md`](./3d-print/README.md) contains printing, assembly, and hanging instructions for the slim pendant enclosure.
- [`3d-print/Relay07-Slim-face-supported.stl`](./3d-print/Relay07-Slim-face-supported.stl) is the supported pendant face.
- [`3d-print/Relay07-Slim-cover-supported.stl`](./3d-print/Relay07-Slim-cover-supported.stl) is the supported rear cover.
- [`3d-print/Relay07-Slim-fit.pdf`](./3d-print/Relay07-Slim-fit.pdf) is the enclosure fit sheet.

Keep `AdFrames.h` in the same sketch folder as `02-display.ino`.

## Hardware

- Cyberpunk Mini Alley with its 6 V lighting
- Raspberry Pi Pico 2
- 128 × 128 SH1107 I²C OLED module
- Pololu U3V16F6 step-up regulator (6 V output)
- 5 V USB power supply and cable rated for the total load
- Jumper wires for the power and I²C connections

For USB power, disconnect or remove the Mini Alley's original AA battery pack.

For the wiring below, use the **Arduino-Pico (Earle Philhower)** core and its default `Wire` pins (I²C0):

| OLED pin | Raspberry Pi Pico 2 pin | Signal direction |
| --- | --- | --- |
| VCC | 3V3(OUT), physical pin 36 | Pico supplies 3.3 V to the display |
| GND | GND, physical pin 38 | Shared ground |
| SDA | GP4 / I²C0 SDA, physical pin 6 | Bidirectional data |
| SCL | GP5 / I²C0 SCL, physical pin 7 | Clock output from Pico |

```text
Pico 2                             SH1107 OLED
3V3(OUT), pin 36  ----------------> VCC
GND, pin 38       ----------------- GND
GP4 / SDA, pin 6  <---------------> SDA
GP5 / SCL, pin 7  ----------------> SCL
```

Use the Pico's 3.3V supply; do not connect the OLED to 5V. The sketch expects I²C address `0x3C`; check the module documentation if it does not initialize. Pin defaults can differ with other Arduino board cores.

## Build and run

### Install the Arduino-Pico core

1. In the Arduino IDE, open **File → Preferences**.
1. Add `https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json` to **Additional Boards Manager URLs**, then select **OK**.
1. Open **Tools → Board → Boards Manager**, search for `pico`, and install the **Raspberry Pi Pico/RP2040** package by Earle F. Philhower.
1. In **Tools → Board**, select **Raspberry Pi Pico 2**.

See the [Arduino-Pico installation guide](https://arduino-pico.readthedocs.io/en/stable/install.html) for screenshots and troubleshooting.

### Install libraries and upload

1. In **Tools → Manage Libraries**, install **Adafruit GFX Library** and **Adafruit SH110X**.
1. Open `02-display.ino` and select **Raspberry Pi Pico 2** under **Tools → Board**.
1. The first time, unplug the Pico 2 from USB. Press and hold **BOOTSEL**, connect it to the computer with the USB cable while continuing to hold the button, then release **BOOTSEL**. Select the **UF2 Board** port in **Tools → Port** and upload.
1. Open the Serial Monitor at **115200 baud** to see which advert or interruption is playing.

Regular adverts play for about 6 seconds each. The pirate interruption lasts about 10 seconds and is inserted at a randomized point in the sequence.

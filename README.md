# QuietBar

A 200 mm classroom noise meter and quiet-time reward bar built around an ESP32-S3-WROOM-1.

## Why I Made It
My mom is a teacher, so I built this to sit under her smartboard and help her class track how quiet they are. Instead of her constantly reminding students to lower their voices, the bar gives instant visual feedback on room noise and tracks their progress toward a class prize.

## How It Works & How to Use It
1. Plug the 10 ft USB-A to USB-C cable from the classroom smartboard into the USB-C port on the left side of the board.
2. An ICS-43434 digital I2S MEMS microphone samples classroom sound levels continuously.
3. **Background Noise Glow:** 84 white 0603 LEDs driven through an AO3400A MOSFET fade brighter or dimmer in real time to reflect current noise levels.
4. **Quiet Progress Bar:** While room volume stays below the quiet threshold, 41 WS2812B-MINI-V6 RGB LEDs light up sequentially across the 200 mm bar.
5. **Prize Trigger:** Reaching 100% across all 41 RGB LEDs triggers a completion animation for the class prize.

## Hardware & Panelization Design
To stay inside JLCPCB's 100 × 100 mm ($2) board tier while making a 200 mm bar, the PCB is split into two ~99.9 mm halves panelized inside a single < 100 × 100 mm outline. After fabrication, the two halves are separated and joined end-to-end using clipped through-hole component leads soldered across four matching crossover pads (`+5V`, `GND`, `RGB_DATA`, and `WHITE_K`).

* **MCU:** ESP32-S3-WROOM-1-N8 (native USB on `IO19`/`IO20`, onboard PCB antenna)
* **Audio:** ICS-43434 bottom-port I2S mic (`IO4`=WS, `IO5`=SCK, `IO6`=SD) over a 1.5 mm NPTH acoustic hole
* **LEDs:** 41× WS2812B-MINI-V6 (`IO48` via `330 Ω`) + 84× white 0603 LEDs (`IO8` PWM -> AO3400A)
* **Power Budget:** Capped in firmware (~25% RGB brightness, ~45% white PWM duty cycle) to draw ~300–380 mA, staying safely under a 500 mA USB 2.0 smartboard port limit.

## Images


* **Routed PCB**



<img width="1142" height="629" alt="image" src="https://github.com/user-attachments/assets/e988ebb6-c019-4e80-adf3-8753a250d3c4" />



* **(3D View):**


<img width="948" height="565" alt="image" src="https://github.com/user-attachments/assets/687ac8e6-e280-4cf4-b780-0b219a9fde75" />
<img width="994" height="622" alt="image" src="https://github.com/user-attachments/assets/376cc686-e4aa-40eb-8b9d-6231f6a0217c" />




* **Schematic:**


<img width="1122" height="832" alt="image" src="https://github.com/user-attachments/assets/e0b6111d-f2b4-4ea7-8148-b4b60566f4f7" />



## Bill of Materials (BOM)
*Full CSV with links is also in [`bom.csv`](./bom.csv).*
|Part                                                                  |Type    |Quantity|Unit price (USD)|Line total (USD)|Link                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    |Vendor|Funding|Notes                                                      |
|----------------------------------------------------------------------|--------|--------|----------------|----------------|----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|------|-------|-----------------------------------------------------------|
|JLCPCB order                                                          |PCB     |1       |8.32            |8.32            |https://jlcpcb.com                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                      |JLCPCB|Grant  |Panelized (2x 99.9mm halves)                               |
|10ft power cable                                                      |Part    |1       |6.99            |6.99            |https://www.amazon.com/Huukein-Charging-Charger-Braided-Compatible/dp/B0CYLL1MJQ/ref=sr_1_4?crid=2EG6T6FIIW6TJ&dib=eyJ2IjoiMSJ9.QSa8i0MPzFXd3blZqFMwB9REJ70JcfBhL1rDLFk1s0Y8U4_WNiATKOvmX1nfTQpj4s86uqZ5aS3sjD2FdKui4WapS2iRk2lxK9LYOlaDGnCK2R7gYsLpdLiYghWDk2u66neTrb3biy5jgeI0fSuCxwNmvJbl_QvP8EWSATwKmAnWH9jwL2YhtHUZae20tJuki57AZ0E6mBvFlPn41l4gkHLtQT52IfIzzur1lwpKlrk.r3rC683i3xdowJAnh7Ry8n9mzlisA6FaFOJZ4b2-wGo&dib_tag=se&keywords=usb%2Bc%2Bcable%2Blong&qid=1797690067&sprefix=usb%2Bc%2Bcable%2Blong%2Caps%2C148&sr=8-4&th=1|Amazon|Grant  |                                                           |
|Amazon tax + shipping                                                 |Shipping|1       |7.74            |7.74            |https://amazon.com                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                      |Amazon|Grant  |                                                           |
|LCSC (see below)                                                      |Part    |1       |25.40           |25.40           |https://lcsc.com                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |LCSC  |Grant  |Part of everything (includes shipping & fees)              |
|WS2812B-MINI-V6 (C52941386)                                           |Part    |45      |0.00            |0.00            |https://www.lcsc.com/product-detail/C52941386.html                                                                                                                                                                                                                                                                                                                                                                                                                                                                                      |LCSC  |Grant  |Part of LCSC order (SMD3535-4P RGB LED; 41 used + 4 spares)|
|YLED0805W (C25170729)                                                 |Part    |50      |0.00            |0.00            |https://www.lcsc.com/product-detail/C25170729.html                                                                                                                                                                                                                                                                                                                                                                                                                                                                                      |LCSC  |Grant  |Part of LCSC order (0805 White LED; status LED + spares)   |
|YLED0603W (C19273150)                                                 |Part    |100     |0.00            |0.00            |https://www.lcsc.com/product-detail/C19273150.html                                                                                                                                                                                                                                                                                                                                                                                                                                                                                      |LCSC  |Grant  |Part of LCSC order (0603 White LED; 84 used + spares)      |
|ICS-43434 (C5656610)                                                  |Part    |1       |0.00            |0.00            |https://www.lcsc.com/product-detail/C5656610.html                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       |LCSC  |Grant  |Part of LCSC order (I2S MEMS Microphone LGA-6)             |
|AO3400A (C20917)                                                      |Part    |5       |0.00            |0.00            |https://www.lcsc.com/product-detail/C20917.html                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         |LCSC  |Grant  |Part of LCSC order (N-Channel MOSFET SOT-23)               |
|0805W8F3300T5E (C17630)                                               |Part    |100     |0.00            |0.00            |https://www.lcsc.com/product-detail/C17630.html                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         |LCSC  |Grant  |Part of LCSC order (330 Ohm 0805 1% Resistor)              |
|ESP32-S3-WROOM-1-N8 (C2913198)                                        |Part    |1       |0.00            |0.00            |https://www.lcsc.com/product-detail/C2913198.html                                                                                                                                                                                                                                                                                                                                                                                                                                                                                       |LCSC  |Grant  |Part of LCSC order (Wi-Fi/BLE MCU Module)                  |
|AMS1117-3.3 (C6186)                                                   |Part    |5       |0.00            |0.00            |https://www.lcsc.com/product-detail/C6186.html                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          |LCSC  |Grant  |Part of LCSC order (3.3V LDO Regulator SOT-223)            |
|TYPE-C-31-M-12 (C165948)                                              |Part    |1       |0.00            |0.00            |https://www.lcsc.com/product-detail/C165948.html                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |LCSC  |Owned  |Already owned from prior build (USB-C Receptacle)          |
|TS665CJ (C393938)                                                     |Part    |2       |0.00            |0.00            |https://www.lcsc.com/product-detail/C393938.html                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |LCSC  |Owned  |Already owned from prior build (6x6mm Tactile Switch)      |
|Assorted 0603/1206 Resistors & Caps (5.1k / 4.7k / 10k / 100nF / 10uF)|Part    |1       |0.00            |0.00            |https://lcsc.com                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |LCSC  |Owned  |Already owned from prior builds                            |
|Total                                                                 |        |        |                |48.45           |                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        |      |       |                                                           |



## Repository Structure
* `hardware/` — KiCad project (`.kicad_pro`, `.kicad_sch`, `.kicad_pcb`) and `gerbers.zip`
* `cad/` — Enclosure / diffuser `.step` and source CAD files
* `firmware/` — ESP32-S3 Arduino firmware
* `bom.csv` — Complete Bill of Materials with links and total cost

## AI Disclosure
I used an AI assistant to check my netlist and DRC for me to avoid scrolling through 100kb+ files.

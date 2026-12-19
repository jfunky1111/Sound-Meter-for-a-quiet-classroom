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
> *(Replace these paths with your actual screenshots in `/images`)*
* **3D Assembly / Diffuser:** `![3D Assembly](images/cad-assembly.png)`
* **Routed PCB (3D View):** `![PCB 3D View](images/pcb-3d.png)`
* **Schematic:** `![Schematic](images/schematic.png)`

## Bill of Materials (BOM)
*Full CSV with links is also in [`bom.csv`](./bom.csv).*

* **Custom Panelized PCB (Qty 5):** < 100 × 100 mm 2-layer FR-4 — [JLCPCB](https://jlcpcb.com) ($8.32)
* **10 ft USB-A to USB-C Cable (Qty 1):** 5V/3A braided power + data cable — [Amazon](https://amazon.com) ($14.73)
* **WS2812B-MINI-V6 (Qty 45):** 3535 addressable RGB LEDs (`C52941386`) — [LCSC](https://lcsc.com) ($4.85)
* **ESP32-S3-WROOM-1-N8 (Qty 1):** Wi-Fi/BLE + native USB MCU module (`C2913198`) — [LCSC](https://lcsc.com) ($4.41)
* **ICS-43434 (Qty 1):** Bottom-port I2S MEMS microphone (`C5656610`) — [LCSC](https://lcsc.com) ($4.29)
* **YLED0603W & YLED0805W (Qty 100 / 50):** White background & power LEDs (`C19273150`, `C25170729`) — [LCSC](https://lcsc.com) ($1.72)
* **AMS1117-3.3 & AO3400A (Qty 5 ea):** 3.3V LDO (`C6186`) & N-MOSFET (`C20917`) — [LCSC](https://lcsc.com) ($1.41)
* **330 Ω 0805 Resistors (Qty 100):** Current limiters & data series (`C17630`) — [LCSC](https://lcsc.com) ($0.31)
* **Reused Stash Parts:** `TYPE-C-31-M-12` (`C165948`), `TS665CJ` switches (`C393938`), `5.1kΩ`, `4.7kΩ`, `10kΩ`, `100nF`, `10µF` — [LCSC](https://lcsc.com) ($0.00 — owned from prior builds)
* **LCSC Shipping & Fees:** Global Standard Direct Line — ($8.41)
* **Total Project Cost:** **$48.45**

## Repository Structure
* `hardware/` — KiCad project (`.kicad_pro`, `.kicad_sch`, `.kicad_pcb`) and `gerbers.zip`
* `cad/` — Enclosure / diffuser `.step` and source CAD files
* `firmware/` — ESP32-S3 Arduino firmware
* `bom.csv` — Complete Bill of Materials with links and total cost

## AI Disclosure
I used an AI assistant to check my netlist and DRC for me to avoid scrolling through 100kb+ files.

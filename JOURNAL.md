---
title: "Sound Meter for a quiet classroom"
github: "https://github.com/jfunky1111/Sound-Meter-for-a-quiet-classroom"
description: "My mother is a teacher, so I decided to build this for her. It is a panel of lights, and the longer the class stays quiet, the farther an RGB light bar gets across, and if they make it all the way, they get a prize. Uses some kind of plain white light and multiple RGBs for the progress bar. Powered through USB A-C from a smartboard."
created_at: "2026-12-18"
total_time: "12h"
---

# December 19, 2026: Did schematic
<!-- fabricate:entry 6911 -->

During this time, I researched the parts I would need and put them into KiCad's schematic. This includes about 40 daisy-chained RGB LEDS and 2 normal white LEDs for each one of them. I thought this took a while, but placing everything on the PCB is probably going to take longer...

![](https://fabricate.hackclub-assets.com/921605122e35c19cf1bb0f3d5082f14713e396158ee14f098fdc798f8c53133e/image-png/Screenshot%202026-12-19%20080854.png)
![](https://fabricate.hackclub-assets.com/d223f4ab76e79cf41757d2407928f6ee022897efd51b051fee6d387021b1952b/image-png/Screenshot%202026-12-19%20080850.png)
![](https://fabricate.hackclub-assets.com/f487e69878270b6853bee146160ec26cb05815d1d564b538a3ae2c07243d8a97/image-png/Screenshot%202026-12-19%20080840.png)
![](https://fabricate.hackclub-assets.com/73c829483ad7384274450087f713e6367b2d55e87dce1a224ad8cf0afeb25ebb/image-png/Screenshot%202026-12-19%20080826.png)
![](https://fabricate.hackclub-assets.com/47dfa32d7377fa7731062d89b3d6ded70850b39788bdb7aa8500bd37a5544871/image-png/Screenshot%202026-12-19%20080815.png)

**Total time spent: 3h**

# December 19, 2026 (entry 2): Placed and routed the PCB
<!-- fabricate:entry 6918 -->

During this time, I placed all the components on the PCB and routed them all. somehow... Anyway, I made sure to place all the LEDs and their resistors on the front side, and everything else went on the back. I managed to get it to just under 100 mm in width to avoid extra cost in JLC. Then, I did the DRC and fixed the meaningful errors.

![](https://fabricate.hackclub-assets.com/000682642641a2b6d3e013d71ee75ddd6fe039af68c1cdb2e191b8bd4d4da8ce/image-png/Screenshot%202026-12-19%20095255.png)
![](https://fabricate.hackclub-assets.com/30988694235befc9b23e263e61ebb5e36929b1b16d0c07b3989275210e9a91fe/image-png/Screenshot%202026-12-19%20095243.png)
![](https://fabricate.hackclub-assets.com/e612e4eb2ef76a56b4849b7b00ba2952994a53fca8a02d76b095118c67cd1abb/image-png/Screenshot%202026-12-19%20095225.png)
![](https://fabricate.hackclub-assets.com/3f8914659f2d8c19df8e51aad866824c1c63a7a1b4a046bed39a6fdd8b8247c5/image-png/Screenshot%202026-12-19%20095217.png)
![](https://fabricate.hackclub-assets.com/bb8823d992c9e63bf3b851b0188e3d173c2f73f948ea5ad8ca488b67c046031c/image-png/Screenshot%202026-12-19%20095206.png)

**Total time spent: 4h**

# December 19, 2026 (entry 3): Shopping and BOM stuff
<!-- fabricate:entry 6919 -->

During this time, I went to LCSC, JLCPCB, and Amazon to get my components, my board, and my power cable from the smartboard, in that order. I managed to get it for just under 50 dollars for one board's assembly.
![](https://fabricate.hackclub-assets.com/06d42dbda1318a56a0fb7536b8ae1abc596e48d282468745c77ccf80977db55c/image-png/image.png)
![](https://fabricate.hackclub-assets.com/6f703b4a2cb754bf5a17ebbb4efae7eedd0a152cd84cf73f6dd9bee9da18ef2c/image-png/image.png)
![](https://fabricate.hackclub-assets.com/2f22bc6c2eabe12af835cedde2f7915afe7dd36447b2b77b1b16934453c50bcc/image-png/image.png)

**Total time spent: 1h**

# December 19, 2026 (entry 4): Wrote code
<!-- fabricate:entry 6931 -->

During this time, I wrote code that does these things: 
1. Sample and smooth microphone RMS volume
2. Map room noise level to white background LED brightness
3. Advance or drain quiet-time progress bar
4. Update RGB bar or trigger celebration at 100%

It only took one change to verify. I'm getting really good at this

![](https://fabricate.hackclub-assets.com/fc7c5790484e50f9a334ce67b2e3926e459e4c08d406f0c43a2548ce735392f0/image-png/image.png)

**Total time spent: 2h**

# December 23, 2026: Rewrote code in Arduino IDE, this time no debug help
<!-- fabricate:entry 7511 -->

Last time, my code was throwing errors, and I used the VS Code assistant to help, but during this time I rewrote it in Arduino IDE so I wouldn't be tempted.
![](https://fabricate.hackclub-assets.com/7337cd038b3541bb2ebc91886803374336c5ff0a741d17f99308d7477b93bbd4/image-png/image.png)

**Total time spent: 1h 30m**

# December 23, 2026 (entry 2): Fixed DRC and ERC errors
<!-- fabricate:entry 7519 -->

I fixed all of the schematic ERC errors, except for the Input power pin not being driven by the output power pin, and I think that it is only because it is powered from the USB-C port, so it doesn't recognize it as power. Then, I fixed the PCB ones and got all of them away except for errors about the jumpers between the 2 boards overlapping slightly, but it shouldn't matter as there is no drill overlapping.

![](https://fabricate.hackclub-assets.com/c971ae4052656abceddf0d13f5dde4684992661264429c11143be5ed31a51062/image-png/Screenshot%202026-12-23%20084324.png)
![](https://fabricate.hackclub-assets.com/a2a2b19067c5ff17809009829380c6fe0dad0e948c326d30bd5810ba6729b877/image-png/Screenshot%202026-12-23%20084313.png)

**Total time spent: 30m**

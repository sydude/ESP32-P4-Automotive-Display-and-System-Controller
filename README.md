# ESP32-P4 automotive display and system controller · M.2 feature branch

**Incomplete engineering variant.** The [SIM7600G-H-M2 integration notes](docs/modem-variants.md) describe the isolated schematic, off-board footprint group and outstanding work. Use [main](https://github.com/sydude/ESP32-P4-Automotive-Display-and-System-Controller/tree/main) for the Mini-PCIe prototype.

The Raptor dashboard uses a Waveshare ESP32-P4-WIFI6-DB, its 8.8-inch DSI touch display, and a separate vehicle power and functions board. The AUX board supplies the host and display and carries two CAN interfaces, RS-485 and a USB-connected cellular modem.

| Where to start | What it contains |
|---|---|
| [Raptor REV1 board guide](hardware/P4-Power-and-Functions-Aux-Board/kicad/Raptor-REV1.md) | Parked M.2 project and links to the current Mini-PCIe hardware and assembly guide |
| [KiCad 10 project](hardware/P4-Power-and-Functions-Aux-Board/kicad/P4-Power-and-Functions-Aux-Board.kicad_pro) | Schematic, four-layer PCB, libraries and fabrication jobset |
| [Display firmware](firmware/waveshare-p4-lvgl-ui/README.md) | ESP-IDF application and LVGL dashboard for the Waveshare display |
| [Displayman daughterboard](hardware/Displayman-Display-Controller-Daughterboard/kicad/README.md) | Earlier display hardware with its own [requirements](docs/PRD.md) and design records |
| [Modem variants](docs/modem-variants.md) | Electrical and mechanical differences, source revisions and work remaining for M.2 |

`main` carries the Mini-PCIe PCB intended for prototype fabrication. The [SIM7600G-H-M2 feature branch](https://github.com/sydude/ESP32-P4-Automotive-Display-and-System-Controller/tree/feature/sim7600g-h-m2) keeps the earlier modem circuitry and placement available for future integration. Generate manufacturing files from the chosen PCB revision.

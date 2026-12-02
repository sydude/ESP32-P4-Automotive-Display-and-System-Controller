# Raptor REV1 modem variants

| Design | Use |
|---|---|
| [Mini-PCIe on main](https://github.com/sydude/ESP32-P4-Automotive-Display-and-System-Controller/tree/main) | Prototype fabrication baseline, including the last [PCB refinement](https://github.com/sydude/ESP32-P4-Automotive-Display-and-System-Controller/commit/9a11714525f4f96a434c472d706a0fac184ba851). See the [board and assembly guide](../hardware/P4-Power-and-Functions-Aux-Board/kicad/Raptor-REV1.md). |
| [SIM7600G-H-M2 staging branch](https://github.com/sydude/ESP32-P4-Automotive-Display-and-System-Controller/tree/feature/sim7600g-h-m2) | New board layout with the earlier M.2 circuit isolated in its own schematic box and its footprints parked off-board to the left. |
| [Original routed M.2 board](https://github.com/sydude/ESP32-P4-Automotive-Display-and-System-Controller/tree/2fe380153b7506fff29cd3fcb2639bf053260059/hardware/P4-Power-and-Functions-Aux-Board/kicad) | Last M.2 `main` before the conversion. Use this immutable revision for original traces, zones, card outline, schematics and library details. |

| Function | Mini-PCIe build | Original M.2 circuit |
|---|---|---|
| Modem and retention | SIM7600NA-H-PCIE, TE 1775862-2, two Würth 2.7 mm M2.5 standoffs and two loose screws | SIM7600G-H-M2, Amphenol MDT420B01001 B-key, one JAE SM3ZS067U410-NUT1-R1200 and its M2 screw |
| U601 setpoint | 3.3 V, R601 57.6 kΩ | 3.8 V, R601 69.8 kΩ. R602 is 24.9 kΩ in both designs. |
| Supply contacts | J1 pins 2, 24, 39, 41, 52 | J1 pins 2, 4, 70, 72, 74 |
| Power control | Card receives its ignition-switched supply directly. Pin 20 W_DISABLE is open. J410 pin 7 is spare. | Q701/Q702 and R704–R711 drive CARD_RUN on socket pin 6 from P4_MODEM_RUN. R710 couples CARD_RUN to GNSS_EN (pin 26) and R711 to WWAN_EN (pin 8). |
| Wake indication | J1 pin 1 → TP701 with R710 pull-up to LTE_3V3 | Socket pin 23 → TP701. The original R710 serves GNSS control. |
| USB D− / D+ | J1 36 / 38 with ESD9L5.0ST5G at D702 / D701 | J1 9 / 7. The donor used ESD9M5.0ST5G. Evaluate the lower-capacitance Mini-PCIe parts when completing the M.2 layout. |
| SIM VCC / I/O / clock / reset | J1 8 / 10 / 12 / 14. R702 clock series resistor is 22 Ω. | J1 36 / 34 / 32 / 30. Donor R702 is 0 Ω. Both versions use the J702 nano-SIM holder. |

## Resuming the parked M.2 design

1. Start from the staging branch and open the dedicated M.2 sheet. The boxed labels carry the `M2_` prefix, including ground. They maintain donor connections within the block. The shared USB connector, SIM socket and card-side protection stay in their refined positions. R601 and the changed USB and SIM-clock parts are staged once each at their donor values. The LTE regulator feedback loop is open until R601 is reinstalled.
2. Fit the footprint group into the enclosure and place R601 back at U601. The parked footprints retain their original relative coordinates and rotations, including the socket-to-standoff spacing. Move local bypass and protection parts as needed after choosing the final socket location. Restore the card-body keepout and confirm insertion, antenna clearance and SIM lid travel against the [donor](https://github.com/sydude/ESP32-P4-Automotive-Display-and-System-Controller/blob/2fe380153b7506fff29cd3fcb2639bf053260059/hardware/P4-Power-and-Functions-Aux-Board/kicad/P4-Power-and-Functions-Aux-Board.kicad_pcb).
3. Set the LTE rail to 3.8 V using the restored feedback divider, rename the base rail, then explicitly join the staged power, ground, USB, SIM and control nets to the base. Assign P4_MODEM_RUN to a spare harness cavity and update both harness documentation and firmware. J410 pin 12 now carries power-good. Verify startup timing against the module guide before enabling transmission. The earlier implementation allowed at least 100 ms after stable VBAT and 30 s between shutdown and restart.
4. Restore the power distribution and return paths, USB pair, SIM traces, startup controls and local stitching. The original routed revision is linked above. Recheck USB impedance, rail droop at the card, retention geometry and standoff land/drill notes. Generate new ERC/DRC, fabrication plots, BOM, placement data and assembly notes for that completed revision.

The staging branch is an engineering starting point. Manufacturing outputs inherited from Mini-PCIe represent the Mini-PCIe build only. [SIMCom M.2 hardware guide](../hardware/P4-Power-and-Functions-Aux-Board/Mechanical/SIM7600X-M2_Hardware_Design_V1.01.pdf) · [Amphenol socket drawing](../hardware/P4-Power-and-Functions-Aux-Board/Mechanical/mdtxxxxxx001.pdf)

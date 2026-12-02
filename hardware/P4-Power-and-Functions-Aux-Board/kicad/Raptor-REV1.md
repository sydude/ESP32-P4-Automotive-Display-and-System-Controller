# Raptor REV1 AUX board · Mini-PCIe

Open [P4-Power-and-Functions-Aux-Board.kicad_pro](P4-Power-and-Functions-Aux-Board.kicad_pro) in KiCad 10. The design baseline is [the December 2 Mini-PCIe PCB](https://github.com/sydude/ESP32-P4-Automotive-Display-and-System-Controller/blob/9a11714525f4f96a434c472d706a0fac184ba851/hardware/P4-Power-and-Functions-Aux-Board/kicad/P4-Power-and-Functions-Aux-Board.kicad_pcb). J1 is the fitted TE 1775862-2 socket for the customer-supplied SIM7600NA-H-PCIE. J2 is a disabled M.2 schematic reference excluded from the board and BOM. Some sheet names and startup annotations still carry the earlier M.2 wording. The physical J1 pinout and the harness table below describe this build.

## Mounting and layout

The four-layer AUX PCB mounts behind the Waveshare 8.8-inch display. Its outer envelope is 150.00 × 64.60 mm, with a local notch along the upper edge in PCB Editor. The four Ø2.70 mm H1–H4 display mounts retain 58.00 × 49.00 mm center spacing. Relative to the upper-left corner of the board envelope in top PCB view, H4 is at (53.30, 3.80), H3 at (111.30, 3.80), H2 at (53.30, 52.80) and H1 at (111.30, 52.80), in mm. Use the current PCB for placement and connector orientation. The older `Raptor-placement.svg` illustrates the M.2 layout.

The full-size Mini-PCIe card extends left from J1. H701 and H703 accept Würth 9774027151R 2.7 mm SMT standoffs. H702 and H704 are separate M2.5 × 4 mm screws supplied loose. The User.2 fabrication drawing calls out two Ø3.70 mm NPTH locating bores with Ø6.00 mm top solder lands. The standoffs' lands are grounded. Use the TE drawing in [Mechanical](../Mechanical/ENG_CD_1775862_J1.pdf) and check the installed SIM lid, antenna leads, display ribbon and screw access on the first assembly.

## Power

J201 pin 1 accepts constant fused battery positive. Pin 2 is the battery return. Fuse the vehicle harness at its source. F201 is a second, on-board 5 A time-delay fuse. J601 pin 1 accepts a positive, ignition-switched 12 V signal and pin 2 its return. Select a feed that goes low at key-off. Both returns connect to board ground.

U201 retains the LM74800-Q1 input protection, two series MOSFETs, the bidirectional TVS and input filter. Its nominal falling and rising undervoltage thresholds are 7.49 V and 8.15 V, with overvoltage cutoff around 20.18 V. U201 and its dividers remain powered while parked. R605/R606 limit ignition LED current, D601 protects its reverse junction, and U602 enables both bucks using the protected battery rail. The P4 and modem can restart after cranking.

| Supply | Purpose |
|---|---|
| U501 · 5 V | Shared 3 A design budget for the P4, display and local loads. J501 feeds the display separately from J410. |
| U502 · HOST_5V | TPS259470A reverse-blocking eFuse on the J410 host branch. Nominal current threshold is 3.18 A. |
| U503 · AUX_3V3 | TLV75533 powered by SYS_5V supplies interface logic. |
| U601 · LTE_3V3 | LM76003-Q1 with R601 = 57.6 kΩ and R602 = 24.9 kΩ. C613 is the 220 µF modem reservoir. C702 and C703 bypass the socket locally. |

Ignition enables the two buck converters. J1 receives power at pins 2, 24, 39, 41 and 52. Its radio-disable input on pin 20 is open. Pin 1 is WWAN_WAKE, pulled up through R710 and accessible at TP701. This revision has no host CARD_RUN driver or separate GNSS enable. TP1 is the clip-on ground point.

## Raptor host harness

These are J410 connector cavity numbers. Use the physical U10 header numbers for the proposed WIFI6-DB harness and the GPIO numbers for firmware. Identify pin 1 on both mating housings before terminating the cable.

| J410 | AUX net | WIFI6-DB U10 | Function |
|---:|---|---:|---|
| 1 | HOST_5V | 39 | Host power |
| 2, 3 | GND | 38, 28 | Power and signal returns |
| 4 | P4_3V3_REF | 36 | Host 3.3 V reference |
| 5 | P4_CAN1_TX | 35 | GPIO20 |
| 6 | P4_CAN2_TX | 32 | GPIO22 |
| 7 | Open | — | Spare cavity |
| 8 | P4_RS_DE | 26 | GPIO32 |
| 9 | P4_RS_TX | 29 | GPIO26 |
| 10 | P4_CAN2_RX | 31 | GPIO23 |
| 11 | P4_CAN1_RX | 34 | GPIO21 |
| 12 | P4_BUCK6_PG | 24 | GPIO46, modem supply power-good |
| 13 | P4_RS_RX | 27 | GPIO27 |

Use a mating socket strip that spans the required U10 pins on the 21–40 row, including empty cavities. Leave U10 pin 40 unpopulated. Choose crimps, contacts and wire gauge for actual branch current, harness length and ambient temperature. The Nano requires its own host-side harness and a separate power-path check.

**HE1 Lite** can plug directly into the other P4 header row. Allocate U10 pins 4/5/6/7 to SCLK/MOSI/MISO/CS respectively (GPIO31/30/29/28). Use U10 pin 8 for return and branch the host 3.3 V from U10 pin 36. The physical numbers on the HE1 connector depend on the sensor PCB. Verify polarity and SPI edges at the sensor over the installed shifter cable.

[Waveshare host schematic and resources](https://docs.waveshare.com/ESP32-P4-WIFI6-DB/Resources-And-Documents) · [ESP32-P4 pin guidance](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32p4/schematic-checklist-esp32p4.html)

## USB, SIM and vehicle buses

On the reviewed WIFI6-DB schematic, H2 programming USB-C VBUS connects to USB0_5V and U10 pin 40. U10 pin 39 is VCC_5V on the board side of Q2 (AO3401) and its U2 dual-PNP control. The AUX feeds pin 39 through its own reverse-blocking U502. Because Q2 is on the stock board, U502 alone cannot establish laptop-side reverse current. For initial dual-source tests use a current-limited USB source and measure both current direction and VBUS. Test USB alone, ignition alone, both sources and key-off with USB present. Include display FFC, touch and backlight connections when checking rail injection. With USB only, the host reference powers U411. U410 and U411 use partial-power-down tolerant buffers. Measure AUX 5 V, 3.3 V, LTE VBAT and current into the vehicle feed.

- J701 pins 2, 3 and 4 carry D−, D+ and ground from P4 P1 respectively. Leave pin 1 open. J1 pin 36 is D− and pin 38 is D+. D702 and D701 are ESD9L5.0ST5G USB protectors. The board drawing specifies 90 Ω differential on F.Cu over the In1.Cu ground plane, with 0.15 mm traces and a nominal 0.16 mm gap. Confirm against the quoted fabrication stackup.
- J702 is the removable nano-SIM holder. J1 pins 8, 10, 12 and 14 provide SIM power, data, clock and reset. R701–R703 are 22 Ω and D703–D705 protect the card interface. C701 bypasses SIM_VCC at the card.
- J401 and J402 use pins 1/2/3 for CANH/CANL/GND. J3 uses pins 1/2/3 for GND/A/B with pin 4 open. Bridge JP411, JP412 or JP413 only for a port requiring end termination. These are normally open solder jumpers.

## PCBWay prototype handoff

Run [PCBWay.kicad_jobset](PCBWay.kicad_jobset) from the saved release project. The destination is [PCBWay Folder](PCBWay%20Folder/). The job generates a User.2 fabrication PDF, copper/mask/paste/silkscreen/profile Gerbers, plated and non-plated drill data, an SMD placement CSV in mm, and a grouped BOM with per-board quantity and DNP. FID1–FID3 are the board fiducials. Through-hole connectors and loose hardware are specified by the BOM and assembly instructions. M701 is marked DNP for customer installation. F201 is the fuse holder and F202 is its separate blade fuse.

The checked-in job outputs precede the final PCB-only commit. Regenerate and inspect the output before submission. The earlier ZIP under `../fabrication/`, the placement SVG and the November M.2 check results belong to the donor design. See the [historical guide](https://github.com/sydude/ESP32-P4-Automotive-Display-and-System-Controller/blob/2fe380153b7506fff29cd3fcb2639bf053260059/hardware/P4-Power-and-Functions-Aux-Board/kicad/Raptor-REV1.md) for those records and the [modem comparison](../../../docs/modem-variants.md) for the alternate design.

For prototype bring-up measure the 5 V budget at full display brightness, monitor LTE_3V3 at J1 during USB enumeration and transmit, and check key-off current and USB backfeed. Verify the physical mounting and harness pinout on the first board.

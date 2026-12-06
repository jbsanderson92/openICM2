# openICM2

## Table of Contents

- [Support](#support)
- [2003–2006 Saab 9-3 (9440) ICM2 Master I-Bus, P-Bus, SID-HPD & Virtual O-Bus Protocol Specification](#20032006-saab-9-3-9440-icm2-master-i-bus-p-bus-sid-hpd--virtual-o-bus-protocol-specification)
  - [1.1 System & Bus Architecture](#11-system--bus-architecture)
    - [Firmware CAN ID Encoding](#firmware-can-id-encoding)
  - [1.2 Diagram of the I-bus in 4D sedan](#12--diagram-of-the-i-bus-in-4d-sedan)
  - [1.3 Diagram of the P-bus in 4D sedan](#13--diagram-of-the-p-bus-in-4d-sedan)
  - [1.4 Diagram of the O-bus in 4D sedan](#14--diagram-of-the-o-bus-in-4d-sedan)
  - [1.5 ICM2 Pinout (Left-Hand Drive)](#15-icm2-pinout-left-hand-drive)
  - [1.6 Bus & Power Pins (Pins 1–10)](#16-bus--power-pins-pins-110)
  - [1.7 SIDC & Auxiliary Pins (Pins 11–20)](#17-sidc--auxiliary-pins-pins-1120)
- [2. Complete ICM2 Transmit (`TX`) Matrix (All 34 Handles)](#2-complete-icm2-transmit-tx-matrix-all-34-handles)
  - [2.1 Channel 0: P-Bus (`500 kbps`) — 23 TX Handles](#21-channel-0-p-bus-500-kbps--23-tx-handles)
  - [2.2 Channel 1: I-Bus (`33.333 kbps` SWCAN) — 11 TX Handles](#22-channel-1-i-bus-33333-kbps-swcan--11-tx-handles)
- [3. Complete ICM2 Receive (`RX`) Matrix (All 93 Handles)](#3-complete-icm2-receive-rx-matrix-all-93-handles)
  - [3.1 Channel 0: P-Bus (`500 kbps`) — 26 RX Handles](#31-channel-0-p-bus-500-kbps--26-rx-handles)
  - [3.2 Channel 1: I-Bus (`33.333 kbps` SWCAN) — 67 RX Handles](#32-channel-1-i-bus-33333-kbps-swcan--67-rx-handles)
- [4. Bit-Level Specification of ICM2 Application TX Frames](#4-bit-level-specification-of-icm2-application-tx-frames)
  - [4.1 `0x460` — Illumination, Dimmer & Night Panel (I-Bus, `DLC=5`)](#41-0x460--illumination-dimmer--night-panel-i-bus-dlc5)
  - [4.2 `0x310` — ESP Button, Service Reset & Vehicle Customizations (I-Bus, `DLC=8`)](#42-0x310--esp-button-service-reset--vehicle-customizations-i-bus-dlc8)
  - [4.3 `0x670` — Master Clock & Date Write Command (I-Bus, `DLC=8`)](#43-0x670--master-clock--date-write-command-i-bus-dlc8)
  - [4.4 `0x627` — GMLAN Virtual Network Management (`VNMF`, I-Bus, `DLC=8`)](#44-0x627--gmlan-virtual-network-management-vnmf-i-bus-dlc8)
  - [4.5 `0x045` — Infotainment Security & Marriage Response (I-Bus, `DLC=8`)](#45-0x045--infotainment-security--marriage-response-i-bus-dlc8)
  - [4.6 Secondary & Event-Driven TX Frames](#46-secondary--event-driven-tx-frames)
- [5. ICM2 Behavioral Matrix: Input Handling & Bus Responses](#5-icm2-behavioral-matrix-input-handling--bus-responses)
  - [5.1 Ignition, Power State & Bus Sleep Lifecycle](#51-ignition-power-state--bus-sleep-lifecycle)
  - [5.2 Interior Dimming, Ambient Light & Night Panel](#52-interior-dimming-ambient-light--night-panel)
  - [5.3 Master Clock Display & Time Setting](#53-master-clock-display--time-setting)
  - [5.4 Dash Buttons, ESP/TCS OFF & Vehicle Customizations](#54-dash-buttons-esptcs-off--vehicle-customizations)
  - [5.5 Turn-Signal Click & Audible Chime Handling](#55-turn-signal-click--audible-chime-handling)
  - [5.6 SID Warning Evaluation, Door Display & Node-Alive Supervision](#56-sid-warning-evaluation-door-display--node-alive-supervision)
  - [5.7 Infotainment Security & Marriage Handshake (`0x040` → `0x045`)](#57-infotainment-security--marriage-handshake-0x040--0x045)
  - [5.8 Tech 2 GMLAN Diagnostics (`0x247` → `0x647` / `0x547`)](#58-tech-2-gmlan-diagnostics-0x247--0x647--0x547)
- [6. Open-Source ICM2 Replacement: Keeping the Car Happy, Marrying/Unmarrying & Virtual O-Bus Emulation](#6-open-source-icm2-replacement-keeping-the-car-happy-marryingunmarrying--virtual-o-bus-emulation)
  - [6.1 Minimum Bus Contract to Keep the Car Happy](#61-minimum-bus-contract-to-keep-the-car-happy)
  - [6.2 Marrying (`Add`) & Unmarrying (`Remove`) Implementation](#62-marrying-add--unmarrying-remove-implementation)
  - [6.3 Emulating a Working O-Bus (MOST25 Optical Ring) With No Physical Ring](#63-emulating-a-working-o-bus-most25-optical-ring-with-no-physical-ring)
  - [6.4 Platform-Agnostic C99 Reference Implementation](#64-platform-agnostic-c99-reference-implementation)
- [7. SID-HPD (`115,200` bps UART) Protocol Specification](#7-sid-hpd-115200-bps-uart-protocol-specification)
  - [7.1 Physical Layer, Half-Duplex Framing & Checksum](#71-physical-layer-half-duplex-framing--checksum)
  - [7.2 Link, ACK/NAK & Retry State Machine](#72-link-acknak--retry-state-machine)
  - [7.3 ICM2 → SID Transmit Opcodes (All 25 Commands)](#73-icm2--sid-transmit-opcodes-all-25-commands)
  - [7.4 SID → ICM2 Receive Opcodes (All 8 Responses)](#74-sid--icm2-receive-opcodes-all-8-responses)
  - [7.5 Built-In SID Font Metrics](#75-built-in-sid-font-metrics)
  - [7.6 C99 SID-HPD Frame Packer & Checksum](#76-c99-sid-hpd-frame-packer--checksum)
- [Notes](#notes)
  - [My build](#my-build)

> [!CAUTION]
> **Disclaimer:** This software is provided "as is", without warranty of any kind. I am not responsible for any damage, data loss, or other consequences resulting from your use of this project. Use at your own risk.
>
> **Hardware Note:** Removing or disconnecting the ICM2 will disable its infotainment/control functions and may affect connected bus or SID behavior—see **[1.6 Bus & Power Pins (Pins 1–10)](#16-bus--power-pins-pins-110)** for wire passthrough details and verify your wiring and fail-safes before testing on a vehicle.

## Support

If you find this project useful and want to fuel more 3AM builds, consider [buying me a coffee / donating via PayPal](https://www.paypal.com/donate/?business=KK8LANY5RT7ZC&no_recurring=0&item_name=to+support+more+3AM+projects&currency_code=USD).

# 2003–2006 Saab 9-3 (9440) ICM2 Master I-Bus, P-Bus, SID-HPD & Virtual O-Bus Protocol Specification

Open-source technical reference for the Saab 9-3 NG **Infotainment Control Module 2 (ICM2)**, reverse-engineered from factory GlobalTIS firmware (`vip_icm2.gbf`, SW Part Number `12782531 AA`, build `VIP405_ICM2-2.1.5.RC1`) and cross-verified against live vehicle bus captures.

This information will allow you to replace the ICM2 and various other onboard audio equipment without upsetting Trionic engine management.

---

## 1.1 System & Bus Architecture

The ICM2 Vehicle Interface Processor (VIP) is a 32-bit little-endian **NEC V850/SF1** microcontroller executing a 48-task cooperative RTOS driven by a **10 ms base tick**. It acts as the sole gateway between the vehicle's CAN networks, the dash-top SID display, and the optical infotainment ring:

| Interface | Physical Layer | Baud Rate | Role |
|---|---|---|---|
| **Channel 0: P-Bus** | 2-wire High-Speed CAN (ISO 11898) | 500 kbps | Powertrain/chassis telemetry RX (26 IDs), dual-bus `0x740` TX, and MOST-to-OBD diagnostic gateway |
| **Channel 1: I-Bus** | Single-Wire CAN (GMLAN SWCAN + HVWU) | 33.333 kbps | Primary body/interior bus: 67 RX IDs, 11 TX IDs (dimmer, buttons, customizations, clock-set, NM, security) |
| **SID-HPD** | Half-duplex UART over CAN physical layer | 115,200 bps (`8N1`) | Dedicated link to dash-top SID (`384×64` px green LCD + `64×64` px orange icon zone; checksum = `(DLC + sum(payload)) & 0xFF`) |
| **O-Bus (MOST25)** | Plastic optical fiber ring | 22.5 MHz | Infotainment ring master controlling EHU, AMP1/AMP2, CD/CDC, DVD, CU/PU, and audible chimes/clicks |

### Firmware CAN ID Encoding

The V850/SF1 FCAN controller (`0xFF3FF800` base) stores 11-bit standard CAN IDs shifted left by 2 bits in the upper 16-bit halfword of each 32-bit little-endian table entry:

$$\text{CAN\_ID} = (\text{word}_{32} \gg 18) \mathbin{\&} \text{0x7FF}$$

---

## 1.2  Diagram of the I-bus in 4D sedan

![I-Bus Diagram](images/IBusDiagram.png)

## 1.3  Diagram of the P-bus in 4D sedan

![P-Bus Diagram](images/PBusDiagram.png)

## 1.4  Diagram of the O-bus in 4D sedan

![O-Bus Diagram](images/OBusDiagram.png)
> * **Section 6.3:** covers emulating a working O-Bus so you can remove this junk from the vehicle.

## 1.5 ICM2 Pinout (Left-Hand Drive)

<img src="images/ICM2pinout.jpg" alt="ICM2 Pinout" width="600" />

## 1.6 Bus & Power Pins (Pins 1–10)

| Pin | Connected Module / Bus | Signal Type & Function |
| :---: | :--- | :--- |
| **1** | I-Bus | Single-wire CAN data (33.333 kbps) |
| **2** | I-Bus | Single-wire CAN data / pass-through |
| **3** | P-Bus (-) | High-speed CAN Low (500 kbps) — Loop 1 |
| **4** | P-Bus (+) | High-speed CAN High (500 kbps) — Loop 1 |
| **5** | P-Bus (-) | High-speed CAN Low (500 kbps) — Loop 2 / pass-through |
| **6** | P-Bus (+) | High-speed CAN High (500 kbps) — Loop 2 / pass-through |
| **7** | SID (541) Pin 10 | SID differential communication bus (-) |
| **8** | SID (541) Pin 9 | SID differential communication bus (+) |
| **9** | SID (541) | +5V Wake-Up signal supplied by ICM to SID |
| **10** | Ground (G43) | Main chassis ground (right of knee member) |

> * **Bus Passthrough:** Pass-through means the I and P-bus wires run into the plug and out of the plug to complete the circuit.
> * **SID Pin 10 and Pin 9:** Differential half-duplex 115,200 bps UART (`8N1`) running to the SID unit (see [Section 7](#7-sid-hpd-115200-bps-uart-protocol-specification)).

## 1.7 SIDC & Auxiliary Pins (Pins 11–20)

| Pin | Connected Module / Bus | Signal Type & Function |
| :---: | :--- | :--- |
| **11** | SIDC (737) Pin 1 | INFO knob rotary input A (5V pull-up; grounded by SIDC when turned) |
| **12** | SIDC (737) Pin 2 | INFO knob rotary input B (5V pull-up; grounded by SIDC when turned) |
| **13** | SIDC (737) Pin 3 | +5V power supply output from ICM to SIDC |
| **14** | SIDC (737) Pin 4 | Button press & rheostat PWM input (5V, 960 Hz square wave; 10%–90% duty cycle encodes button presses: `~50%` idle, `~70%` INFO knob push/`SET`) |
| **15** | SIDC (737) Pin 5 | Illumination brightness PWM input (5V, 960 Hz square wave from rheostat) |
| **16** | SIDC (737) Pin 6 | System ground supplied by ICM to SIDC |
| **17** | SIDC (737) Pin 7 | +5V Wake-Up line between ICM and SIDC |
| **18** | Not Connected | Unused / empty cavity in OEM harness |
| **19** | Not Connected | Unused / empty cavity in OEM harness |
| **20** | Battery (+30) | Constant +12V supply from dashboard fuse box (22) pin 14 via Fuse 14 |

> * **SIDC PWM:** Rheostat and button lines use a **5V, 960 Hz** square wave—scale 5V down to 3.3V (e.g. `2.5kΩ`/`5kΩ` divider) for ESP32 inputs.

---

## 2. Complete ICM2 Transmit (`TX`) Matrix (All 34 Handles)

### 2.1 Channel 0: P-Bus (`500 kbps`) — 23 TX Handles

Only **one** P-Bus TX handle (`0x740`) is an application message; the remaining 22 handles are strictly GMLAN diagnostic responses.

| Handle | CAN ID | DLC | Period | Min Delay | Purpose | Example Payload (Hex) |
|---|---|---|---|---|---|---|
| `0x00` | **`0x740`** | 6 | 3000 ms | 100 ms | Dual-bus menu/aux status broadcast (mirrored on I-Bus `H[0x17]`) | `00 00 00 00 00 00` |
| `0x01`–`0x0A` | `0x65A`–`0x651` | 8 | Event | — | O-Bus (MOST) to P-Bus USDT diagnostic responses (to `0x25A`–`0x251`) | `01 7E 00 00 00 00 00 00` |
| `0x0B` | `0x647` | 8 | Event | — | ICM2 P-Bus USDT diagnostic response (to `0x247`) | `01 7E 00 00 00 00 00 00` |
| `0x0C`–`0x15` | `0x55A`–`0x551` | 8 | Event | — | O-Bus (MOST) to P-Bus UUDT diagnostic responses (DTC/DPID streaming) | `81 00 00 00 7E 00 00 00` |
| `0x16` | `0x547` | 8 | Event | — | ICM2 P-Bus UUDT diagnostic response | `81 00 00 00 7E 00 00 00` |

### 2.2 Channel 1: I-Bus (`33.333 kbps` SWCAN) — 11 TX Handles

| Handle | CAN ID | DLC | Period | Min Delay | Purpose | Example Payload (Hex) |
|---|---|---|---|---|---|---|
| `0x17` | **`0x740`** | 6 | 3000 ms | 100 ms | Dual-bus menu/aux status broadcast (mirrors P-Bus `0x740`) | `00 00 00 00 00 00` |
| `0x18` | **`0x670`** | 8 | Event | 100 ms | **Master Clock & Date Write Command** (ICM2 to BCM) | `20 00 1A C0 30 70 78 00` |
| `0x19` | `0x647` | 8 | Event | — | ICM2 I-Bus USDT diagnostic response (to `0x247`) | `01 7E 00 00 00 00 00 00` |
| `0x1A` | **`0x627`** | 8 | 3000 ms (NM) | — | **GMLAN Virtual Network Management (`VNMF`)** — Node `0x07` | `01 00 00 00 00 00 00 00` |
| `0x1B` | `0x547` | 8 | Event | — | ICM2 I-Bus UUDT diagnostic response | `81 00 00 00 7E 00 00 00` |
| `0x1C` | **`0x460`** | 5 | 1000 ms + event | 100 ms | **Illumination, Dimmer, Ambient Light & Night Panel** | `00 FF FF 03 FC` |
| `0x1D` | **`0x310`** | 8 | 3000 ms + event | 100 ms | **ESP Button, Service Reset & Vehicle Customizations** | `00 00 00 42 40 00 00 00` |
| `0x1E` | **`0x200`** | 5 | Event | 200 ms | Auxiliary status/command (`b1[5:4]` 2-bit mode, `b2`–`b3` params) | `00 10 01 00 00` |
| `0x1F` | **`0x135`** | 1 | 100 ms | 50 ms | Fast variant switch status (`0x00` on standard sedans) | `00` |
| `0x20` | **`0x100`** | 0 | Event | — | **SWCAN High-Voltage Wake-Up (`HVWU`)** empty frame | *(empty, DLC 0)* |
| `0x21` | **`0x045`** | 8 | Event | 50 ms | **Infotainment Security / Marriage Response** to CIM `0x040` | `01 40 12 34 00 00 00 00` |

---

## 3. Complete ICM2 Receive (`RX`) Matrix (All 93 Handles)

### 3.1 Channel 0: P-Bus (`500 kbps`) — 26 RX Handles

| Idx | CAN ID | DLC | Timeout | Decoded Role, Flags & Bitmasks | Example Payload (Hex) |
|---|---|---|---|---|---|
| `00` | `0x742` | 8 | Event | 8-byte data/transport RX | `00 00 00 00 00 00 00 00` |
| `01` | `0x741` | 8 | Event | 8-byte data/transport RX | `00 00 00 00 00 00 00 00` |
| `02` | `0x518` | 2 | 2500 ms | Reads `b1` (status byte) | `00 01` |
| `03` | `0x510` | 2 | 2500 ms | Reads `b1` (status byte) | `00 01` |
| `04` | `0x380` | 8 | 250 ms | Reads `b7[4]` (`(b7 & 0x1F) >> 4`) | `00 00 00 00 00 00 00 10` |
| `05` | `0x320` | 6 | 250 ms | `b5[7:2]` status; `b3[0]` (`& 0x01`) = SID warning flag | `00 00 00 01 00 00` |
| `06` | `0x301` | 1 | 250 ms | `b0[3]` (`& 0x08`) = SID warning flag | `08` |
| `07` | `0x300` | 2 | 250 ms | `b1[7]` (`>> 7`) = driving-state input | `00 80` |
| `08` | `0x2F0` | 3 | 250 ms | `b0[0]` & `b2[4]` = driving lockout; `b0[1]` (`0x02`), `b1[5]` (`0x20`), `b2[5]` (`0x20`) = SID warnings | `02 20 20` |
| `09` | `0x290` | 8 | 250 ms | 4 × 14-bit ESP/chassis values (`((hi & 0x3F) << 8) \| lo`, valid = `hi[7]`) | `80 00 80 00 80 00 80 00` |
| `10` | `0x280` | 8 | 50 ms | 4 × 15-bit wheel speeds (`((hi & 0x7F) << 8) \| lo`, valid = `hi[7]`) | `80 00 80 00 80 00 80 00` |
| `11`–`20` | `0x25A`–`0x251` | 0 | — | Physical diagnostic requests bridged to O-Bus (MOST) nodes | `01 3E 00 00 00 00 00 00` |
| `21` | `0x247` | 0 | — | ICM2 physical diagnostic request (P-Bus) | `01 3E 00 00 00 00 00 00` |
| `22` | `0x180` | 4 | 30 ms | 16-bit BE `(b2 << 8) \| b3`, valid = `b0[6]` | `40 00 03 E8` |
| `23` | `0x120` | 3 | 30 ms | 12-bit `(b1 << 4) \| (b2 >> 4)`, valid = `b0[7]` | `80 00 00` |
| `24` | `0x110` | 4 | 30 ms | 16-bit BE `(b1 << 8) \| b2`, valid = `b0[7]`; `b3 > 204` (`0xCC`) = driving lockout | `80 00 00 00` |
| `25` | `0x101` | 8 | — | Functional diagnostic broadcast (P-Bus) | `01 3E 00 00 00 00 00 00` |

### 3.2 Channel 1: I-Bus (`33.333 kbps` SWCAN) — 67 RX Handles

| Idx | CAN ID | DLC | Timeout | Decoded Role, Flags & Bitmasks | Example Payload (Hex) |
|---|---|---|---|---|---|
| `00`–`03` | `0x75B`, `0x74E`, `0x745`, `0x741` | 8 | — | Multi-frame / extended data RX | `00 00 00 00 00 00 00 00` |
| `04`–`05` | **`0x700`**, **`0x690`** | 8 | — | **ASCII VIN:** `0x690` = chars 2–9, `0x700` = chars 10–17 | `53 33 46 42 34 39 53 35` |
| `06` | `0x680` | 8 | — | **Extended Clock/Calendar Sync:** `b0[7:5]` mode, `b0[4:0]`/`b1[7:3]` params, `b2` Yr, `b3[7:4]` Mo, `b4[7:3]` Day, `b5[7:3]` Hr, `b6` Min, `b7[7:2]` Sec | `C1 08 1A C0 30 70 1E 04` |
| `07`–`25` | **`0x582`**–**`0x570`** | 1 | — | **19 Node-Alive Monitors:** `b0 >> 5` (3-bit node state; healthy = `1` -> `0x20`) | `20` |
| `26` | `0x535` | 3 | 2500 ms | Fuel level & warning: `b0[5]` (`0x20`) active flag; `b1`–`b2` data | `20 00 00` |
| `27` | `0x532` | 3 | 2500 ms | `b0[7:5]` mode (`1`/`3` active); `b0[4]` (`0x10`), `b0[3]` (`0x08`), `b0[2]` (`0x04`) = SID warnings | `20 00 00` |
| `28` | **`0x530`** | 7 | 2500 ms | **TPMS 4-Corner Status:** `b0[2:0]` & `b0[6:0]`, `b1[2:0]` & `b1[6:0]` (`2` = Low, `3` = Flat); `b6[7]` (`0x80`) fault flag | `01 01 00 00 00 00 00` |
| `29` | **`0x520`** | 6 | 2500 ms | **BCM Master Clock:** `b0`=Yr(`+2000`), `b1[3:0]`=Mo, `b2[4:0]`=Day, `b3[4:0]`=Hr, `b4[5:0]`=Min, `b5[5:0]`=Sec, `b5[7]`=Invalid | `1A 0C 06 0E 1E 2D` |
| `30` | **`0x500`** | 3 | 7500 ms | `b0[1]` = SPA / external audio mute request; `b1`–`b2` params | `02 00 00` |
| `31` | **`0x490`** | 2 | 7500 ms | **5 Door / Trunk / Hood Ajar Bits:** `b0[1:0]` & `b1` four 2-bit fields (`1:0`, `3:2`, `5:4`, `7:6`); FL/FR swapped by `0x210` `b5[7]` | `00 00` *(all closed)* |
| `32` | `0x481` | 1 | 7500 ms | Security / anti-theft status | `00` |
| `33` | **`0x480`** | 1 | 7500 ms | `b0[0]` (`& 0x01`) = Immobilizer / key-not-accepted warning | `00` *(OK)* / `01` *(warn)* |
| `34` | `0x470` | 1 | 7500 ms | Body status: `b0[3:2]` (`(b0 & 0x0F) >> 2`, `0x00` idle) | `00` |
| `35` | `0x450` | 5 | 2500 ms | **Odometer / Trip Counter:** `b0[7]` (`0x80`) valid; `b1..b4` = 32-bit value | `80 00 02 49 F0` |
| `36` | `0x445` | 4 | 2500 ms | **Ambient Outside Temp:** `b1` = temp byte | `00 50 00 00` |
| `37` | **`0x440`** | 3 | 7500 ms | **Body / Alarm / Lighting Warnings (13 bits):** `b0[6,0]`, `b1[7:5,4,3,1]`, `b2[7:0]` (all 8 individual warning flags) | `00 00 00` *(no faults)* |
| `38` | `0x430` | 1 | 3000 ms | `b0[3]` (`& 0x08`) = powertrain-gated warning | `08` |
| `39` | `0x400` | 3 | 2500 ms | Climate / ACC status: `b0[2]` (`& 0x04`) event/trigger flag | `04 00 00` |
| `40` | `0x390` | 4 | 7500 ms | `b0[1]` (`& 0x02`) = ignition-gated warning; `b1` status; `b2`–`b3` data | `02 01 00 00` |
| `41` | **`0x380`** | 6 | 7500 ms | `b0[5]` (`0x20`) = **Brake switch active**; `b0[3:2]`, `b1[7,0]`, `b2[7,4,3:0]`, `b3[7]`, `b5[5:3]` = bulb/body warnings | `20 00 00 00 00 00` |
| `42` | **`0x370`** | 3 | 7500 ms | `b1[7]` (`0x80`) = **Parking/Headlights ON** (dimmer gate); `b0[3]`, `b1[2:0]`, `b2[7:5]` = reverse/fog/bulb-out warnings | `00 80 00` *(lights ON)* |
| `43` | `0x350` | 3 | 7500 ms | `b0[1:0]` 2-bit state; `b2[5]` (`& 0x20`) = warning flag | `01 00 20` |
| `44` | `0x340` | 3 | 7500 ms | `b0[1:0]` 2-bit state; `b2[5]` (`& 0x20`) = warning flag | `01 00 20` |
| `45` | `0x330` | 2 | 7500 ms | `b0[1]` (`& 0x02`) = warning flag; `b1[5:4]` 2-bit state | `02 10` |
| `46` | `0x320` | 6 | 7500 ms | BCM lock/door status: `b0[1:0]` state; `b5[6]` (`& 0x40`) = warning flag | `01 00 00 00 00 40` |
| `47` | `0x300` | 2 | 2500 ms | Light switch state (`00 10` / `00 20` / `00 00`); `b1[3]` (`& 0x08`) = warning | `00 20` |
| `48` | **`0x290`** | 5 | 2500 ms | **Turn-Signal Stalk & Dimmer Input:** `b3` scaled ambient/rheostat; `b4[6]` (`0x40`) = Left, `b4[7]` (`0x80`) = Right | `00 00 00 80 40` |
| `49` | **`0x247`** | 0 | — | **ICM2 Physical Diagnostic Request (I-Bus)** — Tech 2 / SPS entry point | `01 3E 00 00 00 00 00 00` |
| `50` | `0x230` | 1 | 7500 ms | `b0[7]` (`& 0x80`) = warning; `b0[6:0]` (`& 0x7F`, `6:4` gear/shift display) | `00` |
| `51` | `0x220` | 8 | 7500 ms | Steering-wheel angle & status: `b0[4]` (`0x10`), `b0[3]` (`0x08`), `b0[1]` (`0x02`); `b7[4:0]` (`& 0x1F`) | `10 00 00 00 00 00 00 00` |
| `52` | **`0x211`** | 4 | — | **Turn-Signal Audio Click Trigger:** `b2 & 0xC0` (`0xA8` L / `0x54` R), `b3 >> 1` = ON duration in 10 ms ticks | `00 00 A8 43` |
| `53` | **`0x210`** | 8 | 7500 ms | `b0[6:5]` (`1`/`2` active), `b0[4:0]`, `b1[4,3:0]`; **`b4[6:3]==3`** variant mode, `b4[1]`; **`b5[7]` = LHD/RHD**, `b5[6,5,4,1]`; `b7[6,5]` | `28 00 00 00 00 00 00 00` |
| `54` | `0x190` | 1 | 2500 ms | `b0[7]` (`& 0x80`) & `b0[6]` (`& 0x40`) = warning flags | `C0` |
| `55` | `0x183` | 3 | — | `b0[7:6] == 1` & `b0[5]` (`0x20`) gates `b0[4:2]` (`0x1C`) warnings | `64 00 00` |
| `56` | `0x180` | 5 | 2500 ms | Transmission / drivetrain status | `00 00 00 00 00` |
| `57` | `0x170` | 3 | 7500 ms | Coolant temp & service flags: `b0[1:0]` warnings; `b1` temp/status; `b2 == 0xFF` service reset ack | `00 50 FF` |
| `58` | `0x160` | 1 | 2500 ms | `b0[4]` (`& 0x10`) & `b0[0]` (`& 0x01`) = warning flags | `11` |
| `59` | `0x140` | 5 | 2500 ms | Ignition / crank status | `00 00 00 00 00` |
| `60` | **`0x108`** | 6 | 2500 ms | **Powertrain Gate & Speed:** `b0[0]` = engine running; `b0[2:1]` (`1`/`2`) gates oil/coolant alerts; `b0[3]` valid; `b4..b5` = 16-bit BE value | `09 00 00 00 03 E8` |
| `61` | `0x101` | 0 | — | Functional diagnostic broadcast (I-Bus) | `01 3E 00 00 00 00 00 00` |
| `62` | **`0x091`** | 4 | 2500 ms | `b1[7]` (`0x80`) = **Brake switch active**; `b0[3:0]`, `b1[4,1,0]`, `b3[7:5,1]` = cruise/stalk/warning flags | `00 80 00 00` |
| `63` | **`0x090`** | 1 | 2500 ms | ISM status: `b0[7]` (`0x80`) active; `b0[6]` (`0x40`) = warning after 100-tick ignition settle | `80` |
| `64` | `0x070` | 2 | 2500 ms | `b0[7]` (`& 0x80`) & `b0[5]` (`& 0x20`) = warning flags | `A0 00` |
| `65` | **`0x060`** | 3 | 2500 ms | **Master Ignition & Battery:** `b0:b1` = `0000` Off, `4000` Key-In, `0020` Lock/Acc, `0060` On, `00A0` Run (`b1[7:6,5,4,3:0]`); `b2` = battery voltage | `00 60 8C` *(Ign ON)* |
| `66` | **`0x040`** | 8 | — | **CIM Security / Marriage Challenge** (`b0` cmd, `b1 & 0x40` ICM2 mask, `b2:b3` secret) | `00 40 AB CD 00 00 00 00` |

---

## 4. Bit-Level Specification of ICM2 Application TX Frames

### 4.1 `0x460` — Illumination, Dimmer & Night Panel (I-Bus, `DLC=5`)

- **Schedule:** Every **1000 ms** plus immediate transmission (min delay `100 ms`) whenever a field changes.

| Byte | Bits | Signal | Encoding & Behavior |
|---|---|---|---|
| **0** | `7` (`0x80`) | `AmbientInvalid` | `0` = valid (`b3` ambient sensor healthy), `1` = sensor fault/invalid |
| **0** | `6` (`0x40`) | `NightPanelActive` | `0` = normal illumination, `1` = **Night Panel ON** |
| **0** | `5:0` | Reserved | `0` |
| **1** | `7:0` | `ClusterBrightness` | `0x00`–`0xFF` (`0`–`100%`) instrument cluster backlighting. Forced to `0x00` when exterior lights (`0x370` `b1[7]`) are OFF |
| **2** | `7:0` | `SwitchBrightness` | `0x00`–`0xFF` (`0`–`100%`) interior switch backlighting. Tracks `b1` at night; scaled down in Night Panel; `0x00` when lights OFF |
| **3** | `7:0` | `AmbientLightLevel` | `0x00`–`0xFF` filtered dash phototransistor reading |
| **4** | `7:0` | `DisplayBrightness` | `0x00`–`0xFF` LCD / SID-HPD brightness (scaled directly into SID UART `0x80`). Uses hysteresis on change except when dropping to `0x00` |

- **Example (Full Brightness, Night Panel OFF):** `00 FF FF 03 FC`
- **Example (Dimmed, Night Panel ON):** `40 40 20 03 40`

### 4.2 `0x310` — ESP Button, Service Reset & Vehicle Customizations (I-Bus, `DLC=8`)

- **Schedule:** Every **3000 ms** plus immediate transmission (min delay `100 ms`) on button edge or menu change.

| Byte | Bits | Signal | Encoding & Behavior |
|---|---|---|---|
| **0** | `7` (`0x80`) | `AuxToggleInvalid` | Validity flag for `b5[5]` (`0` = valid) |
| **0** | `6` (`0x40`) | `AuxFlagInvalid` | Validity flag for `b5[4]` (`0` = valid) |
| **0** | `5:4` (`0x30`) | `UnitConfig` | `1` (`0x10`) or `2` (`0x20`) — display/climate unit system |
| **0** | `3` (`0x08`) | `CustomOpt_0` | `0` / `1` |
| **0** | `2:1` (`0x06`) | `CustomOpt_1` | `0b00` or `0b11` |
| **0** | `0` (`0x01`) | `ServiceResetReq` | Set to `1` to request service reset; cleared to `0` once acknowledged (`0x108` online & `0x170` `b2 == 0xFF`) |
| **1** | `5` (`0x20`) | `CustomOpt_2` | Speed-warning / alarm option |
| **1** | `4` (`0x10`) | `CustomOpt_3` | `0` / `1` (default `0`) |
| **1** | `2` (`0x04`) | `CustomOpt_4` | `0` / `1` |
| **1** | `0` (`0x01`) | **`EspOffButton`** | Live momentary state of dash **ESP/TCS OFF** switch: `1` = pressed, `0` = released |
| **2** | `7:0` | Reserved | `0x00` |
| **3** | `7:6` (`0xC0`) | `CustomOpt_5` | `0` or `1` (factory default `1` -> `0x40`) |
| **3** | `4:2` (`0x1C`) | `CustomOpt_6` | `0`, `1`, or `4` (default `0`) |
| **3** | `1:0` (`0x03`) | `CustomOpt_7` | `1` or `2` (factory default `2` -> `0x02`) |
| **4** | `6` (`0x40`) | `CustomOpt_8` | `0` or `1` (factory default `1` -> `0x40`) |
| **4** | `5` (`0x20`) | `CustomOpt_9` | `0` or `1` (default `0`) |
| **4** | `4:2` (`0x1C`) | `CustomOpt_10` | `2`, `3`, or `4` |
| **5** | `5` (`0x20`) | `AuxBtnToggle` | Latched toggle driven by secondary dash switch (when `0x210` `b4[6:3] != 3` and ignition ON); auto-clears when ignition turns OFF |
| **5** | `4` (`0x10`) | `AuxFlag` | Paired with `b0[6]` validity bit |
| **5** | `3:2` (`0x0C`) | `AuxMode2Bit` | 2-bit mode request (`0`–`3`), holds VN `0x0B` awake for 6 s on change |
| **6** | `7:4` (`0xF0`) | `DoorLockMask` | 3-bit XOR customization mask (default `0x00`) |
| **7** | `7:4` (`0xF0`) | `AuxStatusFlags` | Two value/validity pairs: `b7[7]/b7[6]` and `b7[5]/b7[4]` |

- **Factory-Default Idle Payload:** `00 00 00 42 40 00 00 00`

### 4.3 `0x670` — Master Clock & Date Write Command (I-Bus, `DLC=8`)

- **Schedule:** Event-driven (min delay `100 ms`).

| Byte | Bits | Field | Encoding / Range |
|---|---|---|---|
| **0** | `7:5` | `CommandMode` | `(cmd & 0x07) << 5` (`1` = set clock/date) |
| **0** | `4:0` | `ParamLo` | `0x00` for standard set |
| **1** | `7:3` | `ParamB1` | `0x00` for standard set |
| **2** | `7:0` | **`Year`** | Years since 2000 (e.g., `2026` -> `0x1A`) |
| **3** | `7:4` | **`Month`** | `(month & 0x0F) << 4` (`1`–`12`, e.g., December = `0xC0`) |
| **4** | `7:3` | **`Day`** | `(day & 0x1F) << 3` (`1`–`31`) |
| **5** | `7:3` | **`Hour`** | `(hour & 0x1F) << 3` (`0`–`23`) |
| **6** | `7:2` | **`Minute`** | `(minute & 0x3F) << 2` (`0`–`59`) |
| **7** | `7:2` | **`Second`** | `(second & 0x3F) << 2` (`0`–`59`) |
| **7** | `1` (`0x02`) | `InvalidFlag` | `0` = valid, `1` = invalid |

### 4.4 `0x627` — GMLAN Virtual Network Management (`VNMF`, I-Bus, `DLC=8`)

- **Schedule:** Sent immediately on VN activation (`b0 = 0x01`), then every **3000 ms** (`b0 = 0x00`) while active. Halted when entering sleep so the bus times out after **8000 ms**.

| Byte | Value | Meaning |
|---|---|---|
| **0** | `0x01` / `0x00` | `0x01` = Initial activation (`VNMF_Init`); `0x00` = Periodic keep-alive (`VNMF_Cont`) |
| **1** | Bitmask (VN `0`–`7`) | Active Virtual Networks requested by ICM2 (Node `0x07`) |
| **2** | Bitmask (VN `8`–`11`) | Upper Virtual Network bits |
| **3:7** | `0x00 00 00 00 00` | Zero-padded |

### 4.5 `0x045` — Infotainment Security & Marriage Response (I-Bus, `DLC=8`)

- **Schedule:** Event-driven (min delay `50 ms`) in direct response to CIM's `0x040` challenge whenever `0x040` has **`b1 & 0x40`** set.

| Byte | Field | Values & Meaning |
|---|---|---|
| **0** | `Status` | `0x01` = Married/Code Present, `0x02` = Blank/Unmarried |
| **1** | `NodeMask` | `0x40` (Fixed ICM2 node identifier) |
| **2:3** | `ResponseCode` | 16-bit Big-Endian stored ICM2 security response code (`0x0000` if blank) |
| **4** | Reserved | `0x00` |
| **5** | `SubStatus` | `0x00` = Married & Verified, `0x01` = Married flag set but codes blank, `0x02` = Unmarried with code present, `0x03` = Unmarried & blank |
| **6:7** | `Aux` | `0x00 00` |

### 4.6 Secondary & Event-Driven TX Frames

- **`0x740` (P-Bus & I-Bus, `DLC=6`, 3000 ms + event):** Dual-bus menu/aux frame. Idle payload is `00 00 00 00 00 00`.
- **`0x135` (I-Bus, `DLC=1`, 100 ms):** Active only on `0x210` `b4[6:3] == 3` variants (`b0[6]` / `b0[5]`). Idle payload is `0x00`.
- **`0x200` (I-Bus, `DLC=5`, Event):** `b1[5:4]` carries a 2-bit status; `b2`–`b3` auxiliary parameters.
- **`0x100` (I-Bus, `DLC=0`, Event):** Empty SWCAN High-Voltage Wake-Up (`HVWU`) frame used to wake a sleeping I-Bus.

---

## 5. ICM2 Behavioral Matrix: Input Handling & Bus Responses

### 5.1 Ignition, Power State & Bus Sleep Lifecycle
- **Input (`0x060`, `0x100`, `0x62x`):** CIM broadcasts `0x060` (`b0:b1`: `00 00` Off $\rightarrow$ `40 00` Key-In $\rightarrow$ `00 20` Lock/Acc $\rightarrow$ `00 60` On $\rightarrow$ `00 A0` Run/Crank).
- **Response:** On wake, ICM2 asserts HVWU (`0x100`), sends `0x627` (`01 ...`), then keeps alive with `00 ...` every **3000 ms**. When `0x060` returns to `00 00` and all Virtual Networks clear, ICM2 stops transmitting `0x627`, `0x460`, `0x310`, and `0x135`, allowing I-Bus to sleep after **8000 ms** of inactivity.

### 5.2 Interior Dimming, Ambient Light & Night Panel
- **Input (`0x370` + local sensors/buttons):** ICM2 monitors `0x370` `b1[7]` (`0x80` = parking/headlights ON) alongside its dash phototransistor, rheostat, and Night Panel switch.
- **Response:** Forces `ClusterBrightness` (`b1`) and `SwitchBrightness` (`b2`) to `0x00` when exterior lights are OFF, while keeping `DisplayBrightness` (`b4`) driven by daytime ambient LUTs. Broadcasts **`0x460`** every **1000 ms** and immediately on change to drive MIU, interior switches, SID-HPD (`0x80`), and O-Bus displays.

### 5.3 Master Clock Display & Time Setting
- **Input (`0x520` from BCM):** **BCM** is the sole broadcaster of `0x520` (`1 Hz`). After battery disconnect, BCM ticks from `2000-01-01 00:00:01` with `b5[7]` (`0x80`) set (invalid/unset).
- **Response (`0x670` to BCM):** ICM2 **never** transmits `0x520`. When the user sets the clock/date, ICM2 sends a single **`0x670`** frame. BCM updates its RTC, clears `b5[7]`, and broadcasts the new time on `0x520`.

### 5.4 Dash Buttons, ESP/TCS OFF & Vehicle Customizations
- **Input (Local switches + `0x210` + `0x108`/`0x170`):** Scans the front button matrix, steering-wheel resistor ladder, and rotary encoders.
- **Response (`0x310` & `0x135`):** Asserts `0x310` `b1[0] = 1` while ESP OFF is held, updates NVM and broadcasts `0x310` on customization menu changes, and holds `0x310` `b0[0] = 1` for service reset until `0x108` is active and `0x170` `b2 == 0xFF`.

### 5.5 Turn-Signal Click & Audible Chime Handling
- **Input (`0x211` & `0x500`):** CIM/BCM sends `0x211` (`b2 = 0xA8` Left, `0x54` Right, `0x00` Off; `b3` = blink half-period). `0x500` `b0[1]` requests audio mute for SPA/chimes.
- **Response:** Triggers **Click ON** when `0x211` `b2 & 0xC0` is non-zero, counts down `b3 >> 1` ticks (10 ms/tick; e.g., `0x43 >> 1 = 330 ms`), and fires **Click OFF**. No CAN reply is sent; output is purely audio (MOST on factory hardware, or synthesized locally).

### 5.6 SID Warning Evaluation, Door Display & Node-Alive Supervision
- **Input:** Evaluates 92 warning conditions gated by ignition state and `0x108` `b0[0]` (engine running): `0x490` (5 door/trunk/hood ajar bits, FL/FR swapped by `0x210` `b5[7]` LHD/RHD), `0x530` (TPMS 4-corner pressure), `0x440`/`0x380`/`0x370` (lighting/body faults), and `0x570`–`0x582` (19 node-alive monitors expecting `byte >> 5 == 1`, i.e., `0x20`).
- **Response:** Displays text/icons on the local LCD and SID-HPD and triggers warning chimes.

### 5.7 Infotainment Security & Marriage Handshake (`0x040` $\rightarrow$ `0x045`)
- **Input (`0x040` from CIM):** On key insertion/unlock, CIM broadcasts an 8-byte challenge on `0x040` (`b0` = command `0x00` verify / `0x03` divorce, `b1` = target mask with `0x40` for ICM2, `b2:b3` = 16-bit Vehicle Secret).
- **Response (`0x045`):**
  - **Married & Valid:** If `0x040` `b2:b3` matches ICM2's stored Vehicle Secret, ICM2 clears its security mismatch flag, passes the security DTC, and replies on `0x045` with **`01 40 <RespHi> <RespLo> 00 00 00 00`**.
  - **Mismatch:** Sets the security mismatch flag, logs a security DTC, and enters a **60-second lockout** (`6000` ticks) ignoring `0x040`.
  - **Unmarried / Blank:** Learns/processes the incoming code and replies on `0x045` with `b5 = 0x01`, `0x02`, or `0x03`.

### 5.8 Tech 2 GMLAN Diagnostics (`0x247` $\rightarrow$ `0x647` / `0x547`)
- **Transport:** Standard **ISO 15765-2 (ISO-TP)** (`0x0N` SF, `0x1N` FF, `0x2N` CF, `0x30`/`0x31` FC). Max payload: 255 B on I-Bus, 266 B on P-Bus. Session times out after **5.04 s** (`504` ticks) without `0x3E` (TesterPresent).
- **Channel Security Policy:** Sensitive write/security services are **blocked on I-Bus** and only accepted on **P-Bus** or **O-Bus (MOST)**.

| GMLAN SID | Service | Allowed Channels |
|---|---|---|
| `0x04` | ClearDiagnosticInformation | P-Bus, I-Bus, O-Bus |
| `0x10` | InitiateDiagnosticOperation | P-Bus, I-Bus, O-Bus |
| `0x1A` | ReadDataByIdentifier (DID) | P-Bus, I-Bus, O-Bus |
| `0x20` | ReturnToNormalMode | P-Bus, I-Bus, O-Bus |
| `0x23` | ReadMemoryByAddress | **P-Bus, O-Bus only** |
| `0x27` | SecurityAccess (Seed/Key) | **P-Bus, O-Bus only** |
| `0x28` | DisableNormalCommunication | P-Bus, I-Bus, O-Bus |
| `0x34` / `0x36` | RequestDownload / TransferData | **P-Bus, O-Bus only** |
| `0x3B` | WriteDataByIdentifier (DID) | **P-Bus, O-Bus only** |
| `0x3E` | TesterPresent | P-Bus, I-Bus, O-Bus |
| `0xA2` | ReportProgrammedState | **P-Bus, O-Bus only** |
| `0xA5` | ProgrammingMode | P-Bus, I-Bus, O-Bus |
| `0xA9` | ReadDiagnosticInformation (DTCs) | P-Bus, I-Bus, O-Bus |
| `0xAA` | ReadDataByPacketIdentifier (DPID) | P-Bus, I-Bus, O-Bus |
| `0xAE` | DeviceControl | **P-Bus, O-Bus only** |

- **UUDT DTC Streaming (`0xA9` $\rightarrow$ `0x547`):** ICM2 tracks 64 DTC slots (active/history mask `0x7E`). Each matching DTC streams on `0x547` as **`81 <DTC_Hi> <DTC_Lo> <Symptom> <Status>`**, terminated by **`81 00 00 00 7E`**. Periodic DTC count updates stream on `0x547` as **`82 00 <Count>`**.

---

## 6. Open-Source ICM2 Replacement: Keeping the Car Happy, Marrying/Unmarrying & Virtual O-Bus Emulation

### 6.1 Minimum Bus Contract to Keep the Car Happy

| Bus | CAN ID | Period / Trigger | Required Behavior |
|---|---|---|---|
| **I-Bus** | **`0x460`** (`DLC=5`) | 1000 ms + on-change | Broadcast dimmer/ambient/Night Panel. Gate `b1`/`b2` to `0x00` when `0x370` `b1[7] == 0`. |
| **I-Bus** | **`0x310`** (`DLC=8`) | 3000 ms + on-change | Broadcast `00 00 00 42 40 00 00 00` (or user settings); assert `b1[0]` for ESP OFF and `b0[0]` for service reset. |
| **I-Bus** | **`0x627`** (`DLC=8`) | 3000 ms while active | Send `01 00 ...` on wake, `00 00 ...` every 3 s while `0x060 != 00 00`. **Must halt when ignition is OFF** so I-Bus sleeps after 8 s. |
| **I-Bus** | **`0x670`** (`DLC=8`) | Event | Send once to set BCM's RTC when `0x520` `b5[7]` is set or user edits time. **Never transmit `0x520` directly.** |
| **I-Bus** | **`0x045`** (`DLC=8`) | Event (on `0x040`) | Reply `01 40 <RespHi> <RespLo> 00 00 00 00` whenever `0x040` `b1 & 0x40` is received with matching Vehicle Secret. |
| **I-Bus** | **`0x211`** (RX only) | Event | Synthesize turn-signal click ON/OFF locally using `b2 & 0xC0` and `b3 >> 1` ticks if factory O-Bus audio is removed. |
| **P-Bus** | **Listen-only** (or `0x740` + Diag) | — | No powertrain ECU depends on ICM2 TX to start or drive. Keep P-Bus passive RX unless implementing Tech 2 diagnostics (`0x647`/`0x547`) and Virtual O-Bus (`0x651`–`0x65A`). |

### 6.2 Marrying (`Add`) & Unmarrying (`Remove`) Implementation

1. **Capturing Your Car's Marriage Pair (Without Tech 2):** Log `0x040` and `0x045` on I-Bus once with the factory married ICM2 installed. Record the 16-bit Vehicle Secret from `0x040` (`b2:b3` when `b1 & 0x40`) and the 16-bit Response Code from `0x045` (`b2:b3`). Store both in your open-source ICM2's non-volatile memory with `married = true`.
2. **Native Tech 2 `Add` (Marry) / `Remove` (Unmarry):**
   - Listen on **P-Bus `0x247`** (ISO-TP) and respond on **`0x647`** (USDT) / **`0x547`** (UUDT).
   - Support `0x10` (DiagSession), `0x3E` (TesterPresent), `0x27` (SecurityAccess Seed/Key), `0x1A`/`0x3B` (Read/Write VIN & marriage DIDs), `0xAE` (DeviceControl), `0xA9` (ReadDTC), and `0x04` (ClearDTC).
   - When `0x040` `b0 == 0x03` (Divorce) or Tech 2 `Remove` is executed, clear `married = false` and zero the stored Vehicle Secret and Response Code so the unit returns to delivery state (`0x045` `b0 = 0x02`, `b5 = 0x03`).

### 6.3 Emulating a Working O-Bus (MOST25 Optical Ring) With No Physical Ring

**Key Architectural Fact:** No other CAN module in the car (CIM, BCM, MIU, Trionic 8, TCM, ABS/ESP) connects to the MOST25 optical fiber ring. **ICM2 is the sole gateway to the O-Bus.** Consequently, if you remove the physical optical ring, EHU, and factory amplifiers, you can make the entire vehicle—and Tech 2—believe a healthy O-Bus is present purely in software:

1. **Zero O-Bus Ring-Break Faults on ICM2 (`0x247` $\rightarrow$ `0x547`/`0x647`):** Never set MOST ring-break or missing-slave DTCs in your ICM2 DTC table; always stream `81 00 00 00 7E` (0 DTCs) on `0x547` in response to `0xA9`.
2. **Virtualize O-Bus Slaves on P-Bus (`0x251`–`0x25A` $\rightarrow$ `0x651`–`0x65A` & `0x551`–`0x55A`):** When Tech 2 scans the car or queries infotainment modules on the O-Bus (EHU, AMP1, AMP2, CD/CDC, etc.), it sends standard GMLAN diagnostic requests to P-Bus IDs **`0x251`–`0x25A`**. Instead of bridging them to optical fiber, your open-source ICM2 intercepts `0x251`–`0x25A` for whichever virtual O-Bus nodes are configured in CIM's module list and answers directly on **`0x651`–`0x65A`** (USDT) and **`0x551`–`0x55A`** (UUDT):
   - `0x3E` (TesterPresent) $\rightarrow$ `0x7E`
   - `0x10` (InitiateDiagnostic) $\rightarrow$ `0x50`
   - `0x20` (ReturnToNormal) $\rightarrow$ `0x60`
   - `0x04` (ClearDTC) $\rightarrow$ `0x44`
   - `0xA9` (ReadDTC) $\rightarrow$ `0x551`–`0x55A` UUDT `81 00 00 00 7E` (zero DTCs)
   - `0x1A <DID>` (ReadDID) $\rightarrow$ `0x5A <DID> <ASCII/part data>` (or `7F 1A 31` for unimplemented DIDs)
3. **Local Audio Synthesis:** Synthesize turn-signal clicks from I-Bus `0x211` and warning chimes from `0x490`/`0x440`/`0x090` through your replacement audio output so no driver feedback is lost.

### 6.4 Platform-Agnostic C99 Reference Implementation

```c
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

/* 1. I-Bus 0x460 (DLC = 5): Illumination, Dimmer, Ambient & Night Panel */
static inline void icm2_pack_0x460(uint8_t out[5], bool ambient_invalid,
                                   bool night_panel, uint8_t cluster_lvl,
                                   uint8_t switch_lvl, uint8_t ambient_lvl,
                                   uint8_t display_lvl) {
  out[0] = (uint8_t)((ambient_invalid ? 0x80u : 0x00u) |
                     (night_panel     ? 0x40u : 0x00u));
  out[1] = cluster_lvl;  /* Must be 0x00 when 0x370 (b1 & 0x80) == 0 */
  out[2] = switch_lvl;   /* Must be 0x00 when 0x370 (b1 & 0x80) == 0 */
  out[3] = ambient_lvl;
  out[4] = display_lvl;
}

/* 2. I-Bus 0x310 (DLC = 8): ESP Button, Service Reset & Factory Customizations */
static inline void icm2_pack_0x310(uint8_t out[8], bool esp_pressed,
                                   bool service_reset_req) {
  static const uint8_t defaults[8] = {
      0x00u, 0x00u, 0x00u, 0x42u, 0x40u, 0x00u, 0x00u, 0x00u};
  memcpy(out, defaults, 8);
  if (service_reset_req) out[0] |= 0x01u;
  if (esp_pressed)       out[1] |= 0x01u;
}

/* 3. I-Bus 0x670 (DLC = 8): Master Clock & Date Write Command (to BCM) */
static inline void icm2_pack_0x670(uint8_t out[8], uint8_t cmd_mode,
                                   uint16_t year, uint8_t month, uint8_t day,
                                   uint8_t hour, uint8_t minute, uint8_t second,
                                   bool invalid) {
  out[0] = (uint8_t)((cmd_mode & 0x07u) << 5);
  out[1] = 0x00u;
  out[2] = (uint8_t)(year >= 2000u ? (year - 2000u) : year);
  out[3] = (uint8_t)((month  & 0x0Fu) << 4);
  out[4] = (uint8_t)((day    & 0x1Fu) << 3);
  out[5] = (uint8_t)((hour   & 0x1Fu) << 3);
  out[6] = (uint8_t)((minute & 0x3Fu) << 2);
  out[7] = (uint8_t)(((second & 0x3Fu) << 2) | (invalid ? 0x02u : 0x00u));
}

/* 4. I-Bus 0x627 (DLC = 8): GMLAN VNMF Keep-Alive (Halt when sleeping) */
static inline void icm2_pack_0x627(uint8_t out[8], bool is_init,
                                   uint16_t vn_mask) {
  memset(out, 0, 8);
  out[0] = is_init ? 0x01u : 0x00u;
  out[1] = (uint8_t)(vn_mask & 0xFFu);
  out[2] = (uint8_t)((vn_mask >> 8) & 0xFFu);
}

/* 5. I-Bus 0x040 -> 0x045 (DLC = 8): Infotainment Security / Marriage Handler */
typedef struct {
  bool     married;
  uint16_t vehicle_secret;  /* Expected from CIM 0x040 b2:b3 */
  uint16_t response_code;   /* Transmitted on ICM2 0x045 b2:b3 */
} icm2_marriage_t;

static inline bool icm2_handle_0x040_marriage(icm2_marriage_t *m,
                                              const uint8_t rx_040[8],
                                              uint8_t tx_045[8]) {
  if ((rx_040[1] & 0x40u) == 0u) {
    return false;  /* Not addressed to ICM2 */
  }
  uint8_t  cmd       = rx_040[0];
  uint16_t rx_secret = (uint16_t)((rx_040[2] << 8) | rx_040[3]);
  bool     codes_ok  = (m->vehicle_secret != 0x0000u && m->vehicle_secret != 0xFFFFu &&
                        m->response_code  != 0x0000u && m->response_code  != 0xFFFFu);

  if (cmd == 0x03u) {  /* Divorce / unmarry command */
    m->married        = false;
    m->vehicle_secret = 0x0000u;
    m->response_code  = 0x0000u;
    return false;
  }
  if (cmd != 0x00u) {
    return false;
  }

  memset(tx_045, 0, 8);
  tx_045[1] = 0x40u;  /* ICM2 node mask */

  if (m->married && codes_ok) {
    if (rx_secret != m->vehicle_secret) {
      return false;  /* Mismatch: enter 60 s lockout, do not reply */
    }
    tx_045[0] = 0x01u;
    tx_045[2] = (uint8_t)(m->response_code >> 8);
    tx_045[3] = (uint8_t)(m->response_code & 0xFFu);
    tx_045[5] = 0x00u;  /* Married & verified */
    return true;
  }

  /* Unmarried or blank delivery state */
  tx_045[0] = codes_ok ? 0x01u : 0x02u;
  tx_045[2] = codes_ok ? (uint8_t)(m->response_code >> 8) : 0x00u;
  tx_045[3] = codes_ok ? (uint8_t)(m->response_code & 0xFFu) : 0x00u;
  tx_045[5] = m->married ? 0x01u : (codes_ok ? 0x02u : 0x03u);
  return true;
}

/* 6. P-Bus Virtual O-Bus (MOST25) Responder (0x251-0x25A -> 0x651-0x65A / 0x551-0x55A) */
static inline bool icm2_virtual_obus_diag(uint16_t rx_can_id,
                                          const uint8_t rx_data[8],
                                          uint16_t virtual_node_mask,
                                          uint16_t *out_can_id,
                                          uint8_t out_data[8]) {
  if (rx_can_id < 0x251u || rx_can_id > 0x25Au) {
    return false;
  }
  uint8_t slot = (uint8_t)(rx_can_id - 0x251u);  /* 0..9 */
  if ((virtual_node_mask & (1u << slot)) == 0u) {
    return false;  /* Node not configured on this vehicle */
  }
  if ((rx_data[0] & 0xF0u) != 0x00u) {
    return false;  /* Handle ISO-TP Single Frames (PCI 0x01..0x07) */
  }
  uint8_t sid = rx_data[1];
  memset(out_data, 0, 8);

  if (sid == 0xA9u) {
    *out_can_id = (uint16_t)(0x551u + slot);
    out_data[0] = 0x81u;
    out_data[4] = 0x7Eu;
    return true;
  }

  *out_can_id = (uint16_t)(0x651u + slot);
  switch (sid) {
    case 0x3Eu: out_data[0] = 0x01u; out_data[1] = 0x7Eu; return true;
    case 0x10u: out_data[0] = 0x01u; out_data[1] = 0x50u; return true;
    case 0x20u: out_data[0] = 0x01u; out_data[1] = 0x60u; return true;
    case 0x04u: out_data[0] = 0x01u; out_data[1] = 0x44u; return true;
    case 0x28u: out_data[0] = 0x01u; out_data[1] = 0x68u; return true;
    default:
      out_data[0] = 0x03u; out_data[1] = 0x7Fu; out_data[2] = sid; out_data[3] = 0x11u;
      return true;
  }
}

/* 7. I-Bus 0x211 (DLC = 4) Decoder: Turn-Signal Audible Click Trigger */
static inline bool icm2_decode_0x211_click(const uint8_t in[4],
                                           uint16_t *on_duration_ms) {
  if ((in[2] & 0xC0u) != 0u) {
    *on_duration_ms = (uint16_t)((in[3] >> 1) * 10u);
    return true;
  }
  return false;
}
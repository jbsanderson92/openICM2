# openICM2 — 2003–2006 Saab 9-3 (9440) Infotainment Control Module 2 Protocol & Specification

<p>
  <a href="https://www.paypal.com/donate/?business=KK8LANY5RT7ZC&no_recurring=0&item_name=to+support+more+3AM+projects&currency_code=USD"><img src="https://img.shields.io/badge/Donate-PayPal-00457C?style=for-the-badge&logo=paypal&logoColor=white" alt="Donate via PayPal" /></a>
  <a href="#table-of-contents"><img src="https://img.shields.io/badge/Docs-Table_of_Contents-1f6feb?style=for-the-badge" alt="Table of Contents" /></a>
  <a href="include/open_icm2.h"><img src="https://img.shields.io/badge/C99_Header-open__icm2.h-238636?style=for-the-badge" alt="C99 Reference Header" /></a>
  <a href="images/ng93_bus_architecture.jpg"><img src="https://img.shields.io/badge/Bus_Diagram-Click_to_Zoom-8957e5?style=for-the-badge" alt="Zoomable Bus Architecture Diagram" /></a>
  <a href="https://github.com/jbsanderson92/openLAN93ng"><img src="https://img.shields.io/badge/Suite-27_Open_Specs-30363d?style=for-the-badge" alt="openLAN93ng 27-Repo Suite" /></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/License-MIT-d29922?style=for-the-badge" alt="MIT License" /></a>
</p>

> ### A Quick Note From My Workbench
>
> Hey everyone — if you've ever chased a weird electrical gremlin on a 2003–2011 Saab 9-3, stared at a dead module wishing these networks weren't locked inside a black box, or wanted to build your own hardware for this platform, you already know why I started mapping all of this out. Every bitfield, memory table, pinout, and C99 header across these 27 `open*` repositories came out of hundreds of late nights and 3 AM sessions in the garage and at the bench—probing harnesses, logging CAN frames one switch press at a time, and buying spare modules from salvage yards so the Saab community never loses these cars to undocumented electronics.
>
> Everything here is 100% free and open-source—no paywalls, no gatekeeping, just the real numbers. If these specs saved your weekend, helped you rescue a car, or gave your own build a head start, please consider tossing a few bucks into the tip jar below. It goes straight toward coffee, spare bench modules, test leads, and keeping more 3 AM Saab projects coming. Seriously—thank you for reading, tinkering, and helping keep these cars on the road.
>
> [![Donate via PayPal](https://img.shields.io/badge/Donate-PayPal-00457C?style=for-the-badge&logo=paypal&logoColor=white)](https://www.paypal.com/donate/?business=KK8LANY5RT7ZC&no_recurring=0&item_name=to+support+more+3AM+projects&currency_code=USD)

---

Open-source, clean-room technical specification for the **Infotainment Control Module 2 (`ICM2`, P-Bus & I-Bus `0x247`)** on the **2003–2006 Saab 9-3 (`9440`)** (`SW Rev. 12782531 AA`, NEC `V850/SF1`). Defines all `33` TX & `92` RX dual-bus handles, `0x460` Night Panel / dimmer control, **`0x310` `b1[0]` `ESP` pulse ↔ `0x210` `b0[6:5]` handshake & `b4[6]` `ACC` Auto Heated Seat control**, **`0x535` `2.6 mL/tick` cumulative fuel integration**, Virtual O-Bus (`0x251..0x258`) emulation, cross-referenced [`openSID`](https://github.com/jbsanderson92/openSID) `115.2 kbps` `SID-HPD` framing, `36` verified `$1A` DIDs, `4` `$AE` actuators, and `34` `$3B` `THALIS` configurations.

> [!CAUTION]
> **Safety & Gateway Note:** This specification is provided "as is" without warranty of any kind; use at your own risk. `ICM2` sits simultaneously on `500 kbps` P-Bus, `33.333 kbps` SWCAN I-Bus, `22.5 MHz` MOST25 O-Bus, and the `115.2 kbps` `SID-HPD` warning display link. Any custom replacement must stay completely silent on both CAN buses within `8 seconds` of `0x060 == 00 00` so vehicle transceivers enter low-power sleep cleanly.

---

## Vehicle Network Architecture Diagram (Click to Blow Up / Zoom)

<p align="center">
  <a href="images/ng93_bus_architecture.jpg">
    <img src="images/ng93_bus_architecture.jpg" alt="Saab 9-3 (9440) Complete P-Bus, I-Bus, and O-Bus Vehicle Network Architecture Diagram" width="100%" />
  </a>
  <br />
  <sub><b>Saab 9-3 (9440) Master Vehicle Bus Architecture (<code>P-BUS</code> · <code>I-BUS</code> · <code>O-BUS</code>)</b> — <a href="images/ng93_bus_architecture.jpg"><b>Click the diagram (or click here) to open the full-resolution zoomable view</b></a></sub>
</p>

---

## Table of Contents

- [Vehicle Network Architecture Diagram (Click to Blow Up / Zoom)](#vehicle-network-architecture-diagram-click-to-blow-up--zoom)
- [1. System Architecture & Hardware Interface](#1-system-architecture--hardware-interface)
  - [1.1 Node Identity & Bus Summary](#11-node-identity--bus-summary)
  - [1.2 Bus Topology Diagrams (4D Sedan)](#12-bus-topology-diagrams-4d-sedan)
  - [1.3 ICM2 Connector Pinout (20-Pin LHD)](#13-icm2-connector-pinout-20-pin-lhd)
- [2. MCU Architecture & Memory Map (`12782531 AA`)](#2-mcu-architecture--memory-map-12782531-aa)
  - [Descriptor CAN ID Encoding](#descriptor-can-id-encoding)
- [3. CAN Protocol Specification (TX & RX Matrices)](#3-can-protocol-specification-tx--rx-matrices)
  - [3.1 Channel 0: P-Bus (`500 kbps`) — 23 TX Handles](#31-channel-0-p-bus-500-kbps--23-tx-handles)
  - [3.2 Channel 1: I-Bus (`33.333 kbps`) — 10 TX Handles](#32-channel-1-i-bus-33333-kbps--10-tx-handles)
  - [3.3 Channel 0: P-Bus (`500 kbps`) — 26 RX Handles](#33-channel-0-p-bus-500-kbps--26-rx-handles)
  - [3.4 Channel 1: I-Bus (`33.333 kbps`) — 66 RX Handles](#34-channel-1-i-bus-33333-kbps--66-rx-handles)
- [4. Bit-Level Frame & Signal Definitions](#4-bit-level-frame--signal-definitions)
  - [4.1 `0x460` — Illumination, Dimmer & Night Panel (I-Bus, `DLC = 5`)](#41-0x460--illumination-dimmer--night-panel-i-bus-dlc--5)
  - [4.2 `0x310` — ESP Button, Service Reset & Vehicle Customizations (I-Bus, `DLC = 8`)](#42-0x310--esp-button-service-reset--vehicle-customizations-i-bus-dlc--8)
  - [4.3 `0x670` — Master Clock & Date Write Command (I-Bus, `DLC = 8`)](#43-0x670--master-clock--date-write-command-i-bus-dlc--8)
  - [4.4 `0x627` — GMLAN Virtual Network Management (`VNMF`, I-Bus, `DLC = 8`)](#44-0x627--gmlan-virtual-network-management-vnmf-i-bus-dlc--8)
  - [4.5 Secondary & Event-Driven TX Frames](#45-secondary--event-driven-tx-frames)
- [5. Behavioral State Machine & Diagnostics](#5-behavioral-state-machine--diagnostics)
  - [5.1 Ignition, Power State & Bus Sleep Lifecycle](#51-ignition-power-state--bus-sleep-lifecycle)
  - [5.2 Interior Dimming, Clock Sync, Buttons & Audio Clicks](#52-interior-dimming-clock-sync-buttons--audio-clicks)
  - [5.3 Tech 2 GMLAN Diagnostics (`0x247` → `0x647` / `0x547`)](#53-tech-2-gmlan-diagnostics-0x247--0x647--0x547)
- [6. Open-Source ICM2 Replacement & Virtual O-Bus Emulation](#6-open-source-icm2-replacement--virtual-o-bus-emulation)
  - [6.1 Minimum Bus Contract to Keep the Car Happy](#61-minimum-bus-contract-to-keep-the-car-happy)
  - [6.2 Emulating a Healthy O-Bus (MOST25) With No Physical Optical Ring](#62-emulating-a-healthy-o-bus-most25-with-no-physical-optical-ring)
  - [6.3 Platform-Agnostic C99 Reference Implementation](#63-platform-agnostic-c99-reference-implementation)
- [7. SID-HPD (`115,200` bps UART) Protocol Specification](#7-sid-hpd-115200-bps-uart-protocol-specification)
  - [7.1 Physical Layer, Half-Duplex Framing & Checksum](#71-physical-layer-half-duplex-framing--checksum)
  - [7.2 Link, ACK/NAK & Retry State Machine](#72-link-acknak--retry-state-machine)
  - [7.3 ICM2 → SID Transmit Commands & Control Opcodes](#73-icm2--sid-transmit-commands--control-opcodes)
  - [7.4 SID → ICM2 Receive Responses (`0x38794`)](#74-sid--icm2-receive-responses-0x38794)
  - [7.5 Display Geometry & Built-In Font Metrics](#75-display-geometry--built-in-font-metrics)
  - [7.6 C99 SID-HPD Frame Packer & Checksum](#76-c99-sid-hpd-frame-packer--checksum)
- [8. Cross-Module Handshakes (`0x310` ESP & Climate, `0x535` Fuel, `openSID` & Verified GMLAN Tables)](#8-cross-module-handshakes-0x310-esp--climate-0x535-fuel-opensid--verified-gmlan-tables)
  - [8.1 Closed-Loop `ESP OFF` Pulse (`0x310` `b1[0]` ↔ `0x210` `b0[6:5]`) & `ACC` Auto Heated Seats (`0x310` `b4[6]`)](#81-closed-loop-esp-off-pulse-0x310-b10--0x210-b065--acc-auto-heated-seats-0x310-b46)
  - [8.2 `0x535` Cumulative Fuel Integration (`2.6 mL / tick`) & Trip Economy Math](#82-0x535-cumulative-fuel-integration-26-ml--tick--trip-economy-math)
  - [8.3 `openSID` & `openEHU` Companion Specifications + Reference Testbed Captures](#83-opensid--openehu-companion-specifications--reference-testbed-captures)
  - [8.4 Verified `$1A` Live-Data & Identification DIDs (`36` Entries — `0x247` I-Bus & P-Bus)](#84-verified-1a-live-data--identification-dids-36-entries--0x247-i-bus--p-bus)
  - [8.5 Verified `$AE` (`DeviceControl`) Actuators (`4` Entries)](#85-verified-ae-devicecontrol-actuators-4-entries)
  - [8.6 Verified `$3B` (`THALIS`) Infotainment & Optical Ring Configurations (`34` Entries)](#86-verified-3b-thalis-infotainment--optical-ring-configurations-34-entries)
- [9. Saab 9-3 (9440) Open-Source Ecosystem](#9-saab-9-3-9440-open-source-ecosystem)
- [10. Support, Legal Notice & Disclaimer](#10-support-legal-notice--disclaimer)

---

## 1. System Architecture & Hardware Interface

### 1.1 Node Identity & Bus Summary

The ICM2 Vehicle Interface Processor (VIP) is a 32-bit little-endian **NEC `V850/SF1`** microcontroller executing a 48-task cooperative RTOS driven by a **10 ms base tick**. It serves as the sole gateway between the vehicle's CAN networks, the dash-top High Position Display (`SID-HPD`), and the MOST25 optical infotainment ring (`O-Bus`).

| Parameter | Value |
| :--- | :--- |
| **Component Reference** | `736` (ICM) |
| **Supplier / Hardware** | Delphi (`DELPH0400`, `VIP_V850`) |
| **MCU** | NEC **`V850/SF1`** (32-bit Little-Endian, dual internal FCAN + UART1) |
| **Software Revision** | **`12782531 AA`** (`VIP405_ICM2-2.1.5.RC1`) |
| **Channel 0: P-Bus** | `500 kbps` High-Speed CAN (ISO 11898) — 26 RX IDs, `0x740` TX, MOST-to-OBD gateway (`0x251`–`0x25A`) |
| **Channel 1: I-Bus** | `33.333 kbps` Single-Wire CAN (GMLAN SWCAN + HVWU) — 66 RX IDs, 10 TX IDs |
| **SID-HPD Link** | `115,200 bps` (`8N1`) half-duplex differential UART over CAN transceiver physical layer |
| **O-Bus (MOST25)** | `22.5 MHz` plastic optical fiber ring master (`EHU` `353`, `CDF`/`CDCF` `355F`, `AMP1` `354F`, `AMP2` `354R`, `CDCR` `355R`, `DVD` `729`, `CU`/`PU` `468`, `DAB` `752`) |
| **VNMF Node ID** | `0x07` (`0x627` heartbeat on I-Bus) |
| **GMLAN Diagnostics** | Request **`0x247`** (P-Bus & I-Bus) → USDT **`0x647`**, UUDT **`0x547`**; Functional **`0x101`** |

### 1.2 Bus Topology Diagrams (4D Sedan)

#### I-Bus Topology (`33.333 kbps` SWCAN)
![I-Bus Diagram](images/IBusDiagram.png)

#### P-Bus Topology (`500 kbps` High-Speed CAN)
![P-Bus Diagram](images/PBusDiagram.png)

#### O-Bus Topology (`22.5 MHz` MOST25 Optical Ring)
![O-Bus Diagram](images/OBusDiagram.png)

> [!TIP]
> **Removing the Factory Optical Ring:** See [Section 6.2](#62-emulating-a-healthy-o-bus-most25-with-no-physical-optical-ring) for emulating a healthy O-Bus purely in software so EHU/AMP/CD optical hardware can be removed with zero DTCs.

### 1.3 ICM2 Connector Pinout (20-Pin LHD)

<img src="images/ICM2pinout.jpg" alt="ICM2 Pinout" width="600" />

#### Bus & Power Pins (Pins 1–10)

| Pin | Connected Module / Bus | Signal Type & Function |
| :---: | :--- | :--- |
| **1** | I-Bus | Single-wire CAN data (`33.333 kbps`) — Loop side A (to `J72` / `ISM` / `726 SLM` / `ACM` / `CIM`) |
| **2** | I-Bus | Single-wire CAN data (`33.333 kbps`) — Loop side B / pass-through (to ACC / BCM) |
| **3** | P-Bus (`CAN-L`) | High-speed CAN Low (`500 kbps`) — Loop 1 (to `J73` / YRS / ESP) |
| **4** | P-Bus (`CAN-H`) | High-speed CAN High (`500 kbps`) — Loop 1 (to `J74` / YRS / ESP) |
| **5** | P-Bus (`CAN-L`) | High-speed CAN Low (`500 kbps`) — Loop 2 / pass-through (to CIM Pin 6) |
| **6** | P-Bus (`CAN-H`) | High-speed CAN High (`500 kbps`) — Loop 2 / pass-through (to CIM Pin 5) |
| **7** | SID (`541`) Pin 10 | SID-HPD differential communication bus (`-`) |
| **8** | SID (`541`) Pin 9 | SID-HPD differential communication bus (`+`) |
| **9** | SID (`541`) | `+5V` Wake-Up signal supplied by ICM2 to SID |
| **10** | Battery (`+30`) | Constant `+12V` supply from dashboard fuse box (`22`) via Fuse 14 |

#### SIDC & Auxiliary Pins (Pins 11–20)

| Pin | Connected Module / Bus | Signal Type & Function |
| :---: | :--- | :--- |
| **11** | SIDC (`737`) Pin 1 | `INFO` knob quadrature rotary input A (`5V` pull-up; grounded by SIDC when turned) |
| **12** | SIDC (`737`) Pin 2 | `INFO` knob quadrature rotary input B (`5V` pull-up; grounded by SIDC when turned) |
| **13** | SIDC (`737`) Pin 3 | `+5V` regulated supply output from ICM2 to SIDC |
| **14** | SIDC (`737`) Pin 4 | Button press PWM input (`5V`, `960 Hz` square wave; `~50%` idle, `~70%` `CLR`/`SET`/push, `10%`–`90%` matrix) |
| **15** | SIDC (`737`) Pin 5 | Illumination rheostat PWM input (`5V`, `960 Hz` square wave) |
| **16** | SIDC (`737`) Pin 6 | System reference ground supplied by ICM2 to SIDC |
| **17** | SIDC (`737`) Pin 7 | `+5V` Wake-Up line between ICM2 and SIDC |
| **18** | Not Connected | Empty cavity in OEM harness |
| **19** | Not Connected | Empty cavity in OEM harness |
| **20** | Ground (`G43`) | Main chassis ground (right of knee bolster) |

> [!NOTE]
> **Voltage Scaling for 3.3V MCUs:** SIDC button and rheostat lines (`Pins 14–15`) swing `0V–5V` at `960 Hz`. Scale down to `3.3V` (e.g., `2.5 kΩ` / `5 kΩ` divider) before feeding 3.3V microcontroller GPIO inputs. When bench-testing or removing ICM2 in-car, bridge `Pin 1 ↔ Pin 2`, `Pin 3 ↔ Pin 5`, and `Pin 4 ↔ Pin 6` to preserve bus loop continuity.

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 2. MCU Architecture & Memory Map (`12782531 AA`)

NEC `V850/SF1` internal and external flash layout:

| Memory Block | Address Range | Size | Role & Key Structures |
| :--- | :--- | :--- | :--- |
| **Block 0 (Internal Code)** | `0x00004EF0`–`0x0003F64F` | `239,456 B` | `V850/SF1` RTOS kernel, FCAN0/FCAN1 drivers, SID-HPD UART1 stack (`0x38000`–`0x3B900`), `.data` init table (`0x3F164`–`0x3F418`) |
| **Block 1 (Boot Marker)** | `0x0003FFE0`–`0x0003FFFF` | `32 B` | Internal flash validation signature |
| **Block 2 (External Flash)** | `0x00110000`–`0x001B80C3` | `688,324 B` | FCAN descriptor tables (`0x116944`), multi-language UI strings, SID font metrics (`0x148706`, `0x148F06`), zlib `1.1.3` graphics (`0x157DE0`), application tasks (`0x160000`–`0x1B80C3`) |
| **Block 3 (Ext Marker)** | `0x001FFFE0`–`0x001FFFFF` | `32 B` | External flash validation signature |

### Descriptor CAN ID Encoding

The `V850/SF1` FCAN controller (`0xFF3FF800` base) stores 11-bit standard CAN IDs left-shifted by 2 bits in the upper 16-bit halfword of each 32-bit little-endian descriptor entry:

```text
CAN_ID = (word32 >> 18) & 0x7FF
```

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 3. CAN Protocol Specification (TX & RX Matrices)

### 3.1 Channel 0: P-Bus (`500 kbps`) — 23 TX Handles

Only **one** P-Bus TX handle (`0x740`) is a runtime application frame; the remaining 22 handles are GMLAN diagnostic responses for ICM2 and bridged O-Bus (MOST25) nodes.

| Handle | CAN ID | DLC | Period / Trigger | Min Delay | Purpose | Example Payload (Hex) |
| :--- | :--- | :---: | :--- | :---: | :--- | :--- |
| `0x00` | **`0x740`** | 6 | `3000 ms` + event | `100 ms` | Dual-bus menu/aux status broadcast (mirrored on I-Bus `H[0x17]`) | `00 00 00 00 00 00` |
| `0x01`–`0x0A` | `0x65A`–`0x651` | 8 | Event | — | O-Bus (MOST25) → P-Bus USDT diag replies (`0x651=EHU`, `0x652=CDF/CDCF`, `0x653=AMP1`, `0x654=AMP2`, `0x655=CDCR`, `0x656=DVD`, `0x657=CU/PU`, `0x658=DAB`, `0x659–0x65A=Reserved`) | `01 7E 00 00 00 00 00 00` |
| `0x0B` | **`0x647`** | 8 | Event | — | ICM2 P-Bus USDT diagnostic response (to `0x247`) | `01 7E 00 00 00 00 00 00` |
| `0x0C`–`0x15` | `0x55A`–`0x551` | 8 | Event | — | O-Bus (MOST25) → P-Bus UUDT DTC/DPID replies (`0x551=EHU`, `0x552=CDF/CDCF`, `0x553=AMP1`, `0x554=AMP2`, `0x555=CDCR`, `0x556=DVD`, `0x557=CU/PU`, `0x558=DAB`, `0x559–0x55A=Reserved`) | `81 00 00 00 7E 00 00 00` |
| `0x16` | **`0x547`** | 8 | Event | — | ICM2 P-Bus UUDT diagnostic response | `81 00 00 00 7E 00 00 00` |

### 3.2 Channel 1: I-Bus (`33.333 kbps`) — 10 TX Handles

| Handle | CAN ID | DLC | Period / Trigger | Min Delay | Purpose | Example Payload (Hex) |
| :--- | :--- | :---: | :--- | :---: | :--- | :--- |
| `0x17` | **`0x740`** | 6 | `3000 ms` + event | `100 ms` | Dual-bus menu/aux status broadcast (mirrors P-Bus `0x740`) | `00 00 00 00 00 00` |
| `0x18` | **`0x670`** | 8 | Event | `100 ms` | **Master Clock & Date Write Command** (ICM2 → BCM) | `20 00 1A C0 30 70 78 00` |
| `0x19` | **`0x647`** | 8 | Event | — | ICM2 I-Bus USDT diagnostic response (to `0x247`) | `01 7E 00 00 00 00 00 00` |
| `0x1A` | **`0x627`** | 8 | `3000 ms` (Awake) | — | **GMLAN Virtual Network Management (`VNMF`)** — Node `0x07` | `01 00 00 00 00 00 00 00` |
| `0x1B` | **`0x547`** | 8 | Event | — | ICM2 I-Bus UUDT diagnostic response | `81 00 00 00 7E 00 00 00` |
| `0x1C` | **`0x460`** | 5 | `1000 ms` + event | `100 ms` | **Illumination, Dimmer, Ambient Light & Night Panel** | `00 FF FF 03 FC` |
| `0x1D` | **`0x310`** | 8 | `3000 ms` + event | `100 ms` | **ESP Button, Service Reset & Vehicle Customizations** | `00 00 00 42 40 00 00 00` |
| `0x1E` | **`0x200`** | 5 | Event | `200 ms` | Auxiliary status/command (`b1[5:4]` 2-bit mode, `b2`–`b3` params) | `00 10 01 00 00` |
| `0x1F` | **`0x135`** | 1 | `100 ms` | `50 ms` | Fast variant switch status (`0x00` on standard sedans) | `00` |
| `0x20` | **`0x100`** | 0 | Event | — | **SWCAN High-Voltage Wake-Up (`HVWU`)** empty frame | *(empty, DLC 0)* |

### 3.3 Channel 0: P-Bus (`500 kbps`) — 26 RX Handles

| Idx | CAN ID | DLC | Timeout | Source | Decoded Role, Flags & Bitmasks | Example Payload (Hex) |
| :---: | :--- | :---: | :---: | :--- | :--- | :--- |
| `00` | `0x742` | 8 | Event | Ext / BCM | 8-byte extended data transport RX | `00 00 00 00 00 00 00 00` |
| `01` | `0x741` | 8 | Event | T8 / CIM | 8-byte powertrain/gateway data transport RX | `00 00 00 00 00 00 00 00` |
| `02` | `0x518` | 2 | `2500 ms` | TCM | Reads `b1` (transmission ATF/status byte) | `00 01` |
| `03` | `0x510` | 2 | `2500 ms` | T8 / CIM | Reads `b1` (slow powertrain telemetry byte) | `00 01` |
| `04` | `0x380` | 8 | `250 ms` | ESP | Reads `b7[4]` (`(b7 & 0x1F) >> 4`) chassis status | `00 00 00 00 00 00 00 10` |
| `05` | `0x320` | 6 | `250 ms` | TCM | `b5[7:2]` gear/mode status; `b3[0]` (`& 0x01`) = SID gearbox warning | `00 00 00 01 00 00` |
| `06` | `0x301` | 1 | `250 ms` | T8 | `b0[3]` (`& 0x08`) = SID powertrain warning flag | `08` |
| `07` | `0x300` | 2 | `250 ms` | T8 | `b1[7]` (`>> 7`) = driving/fuel-consumption telemetry input | `00 80` |
| `08` | `0x2F0` | 3 | `250 ms` | CIM | `b0[0]` & `b2[4]` = driving lockout; `b0[1]`, `b1[5]`, `b2[5]` = SID warnings | `02 20 20` |
| `09` | `0x290` | 8 | `250 ms` | ESP / YRS | 4 × 14-bit yaw/lateral/ESP values (`((hi & 0x3F) << 8) \| lo`, valid = `hi[7]`) | `80 00 80 00 80 00 80 00` |
| `10` | `0x280` | 8 | `50 ms` | ESP / ABS | 4 × 15-bit wheel speeds (`((hi & 0x7F) << 8) \| lo`, valid = `hi[7]`) | `80 00 80 00 80 00 80 00` |
| `11`–`20` | `0x25A`–`0x251` | 0* | — | Tester | Physical diag requests bridged to O-Bus MOST25 (`0x251=EHU`, `0x252=CDF/CDCF`, `0x253=AMP1`, `0x254=AMP2`, `0x255=CDCR`, `0x256=DVD`, `0x257=CU/PU`, `0x258=DAB`, `0x259–0x25A=Reserved`) | `01 3E 00 00 00 00 00 00` |
| `21` | `0x247` | 0* | — | Tester | ICM2 physical diagnostic request (P-Bus ISO-TP) | `01 3E 00 00 00 00 00 00` |
| `22` | `0x180` | 4 | `30 ms` | ESP / Chassis | 16-bit BE `(b2 << 8) \| b3`, valid = `b0[6]` | `40 00 03 E8` |
| `23` | `0x120` | 3 | `30 ms` | T8 / CIM | 12-bit `(b1 << 4) \| (b2 >> 4)`, valid = `b0[7]` | `80 00 00` |
| `24` | `0x110` | 4 | `30 ms` | T8 | 16-bit BE RPM `(b1 << 8) \| b2`, valid = `b0[7]`; `b3 > 0xCC` = driving lockout | `80 00 00 00` |
| `25` | `0x101` | 8 | — | Tester | Functional GMLAN diagnostic broadcast (`b0 = 0xFE` target address on P-Bus) | `FE 01 3E 00 00 00 00 00` |

### 3.4 Channel 1: I-Bus (`33.333 kbps`) — 66 RX Handles

| Idx | CAN ID | DLC | Timeout | Source | Decoded Role, Flags & Bitmasks | Example Payload (Hex) |
| :---: | :--- | :---: | :---: | :--- | :--- | :--- |
| `00`–`03` | `0x75B`, `0x74E`, `0x745`, `0x741` | 8 | — | SPA / ACC / CIM | Multi-frame / extended module status RX | `00 00 00 00 00 00 00 00` |
| `04`–`05` | **`0x700`**, **`0x690`** | 8 | — | CIM / BCM | **ASCII VIN:** `0x690` = chars 2–9, `0x700` = chars 10–17 | `53 33 46 48 34 39 59 30` |
| `06` | `0x680` | 8 | — | BCM | **Extended Clock/Calendar Sync:** `b0[7:5]` mode, `b2` Yr, `b3[7:4]` Mo, `b4[7:3]` Day, `b5[7:3]` Hr, `b6` Min, `b7[7:2]` Sec | `C1 08 1A C0 30 70 1E 04` |
| `07`–`25` | **`0x582`**–**`0x570`** | 1 | — | Body Nodes | **19 Node-Alive Monitors:** `b0 >> 5` (3-bit state; healthy = `1` → `0x20`) | `20` |
| `26` | `0x535` | 3 | `2500 ms` | BCM / MIU | Fuel level & warning: `b0[5]` (`0x20`) active; `b1`–`b2` fuel data | `20 80 00` |
| `27` | `0x532` | 3 | `2500 ms` | BCM | `b0[7:5]` mode (`1`/`3` active); `b0[4,3,2]` = SID body warnings | `20 00 00` |
| `28` | **`0x530`** | 7 | `2500 ms` | TPMS | **TPMS 4-Corner Status:** `b0` & `b1` corner nibbles (`2` = Low, `3` = Flat); `b6[7]` fault | `01 01 00 00 00 00 00` |
| `29` | **`0x520`** | 6 | `2500 ms` | BCM | **Master Clock:** `b0`=Yr(`+2000`), `b1[3:0]`=Mo, `b2[4:0]`=Day, `b3[4:0]`=Hr, `b4[5:0]`=Min, `b5[5:0]`=Sec, `b5[7]`=Invalid | `1A 0C 06 0E 1E 2D` |
| `30` | **`0x500`** | 3 | `7500 ms` | BCM / SPA | `b0[1]` = SPA / external audio mute & chime request; `b1`–`b2` params | `02 00 00` |
| `31` | **`0x490`** | 2 | `7500 ms` | BCM | **Door / Trunk / Hood Ajar:** `b0` & `b1` ajar/chime bits; FL/FR swapped by `0x210` `b5[7]` | `00 00` |
| `32` | `0x481` | 1 | `7500 ms` | Body | Body sensor / alarm status | `00` |
| `33` | **`0x480`** | 1 | `7500 ms` | DSM | `b0[0]` (`& 0x01`) = Driver seat memory / driver profile status | `00` |
| `34` | `0x470` | 1 | `7500 ms` | SRM | Sunroof / roof module status (`(b0 & 0x0F) >> 2`) | `00` |
| `35` | `0x450` | 5 | `2500 ms` | MIU | **Odometer / Trip Counter:** `b0[7]` (`0x80`) valid; `b1..b4` = 32-bit value | `80 00 02 49 F0` |
| `36` | `0x445` | 4 | `2500 ms` | BCM | **Ambient Outside Temp:** `b1` = scaled temperature (`raw / 2 - 40 °C`) | `00 64 00 00` |
| `37` | **`0x440`** | 3 | `7500 ms` | BCM | **Body & Lighting Warnings (13 bits):** `b0[6,0]`, `b1[7:5,4,3,1]`, `b2[7:0]` | `00 00 00` |
| `38` | `0x430` | 1 | `3000 ms` | Body | `b0[3]` (`& 0x08`) = powertrain-gated warning | `00` |
| `39` | `0x400` | 3 | `2500 ms` | ACC | Climate / A/C compressor & fan request (`b0[2:1]`) | `00 00 00` |
| `40` | `0x390` | 4 | `7500 ms` | MIU / CIM | `b0[1]` (`& 0x02`) = ignition-gated cluster warning; `b1`–`b3` status | `00 01 00 00` |
| `41` | **`0x380`** | 6 | `7500 ms` | REC | `b0[5]` (`0x20`) = **Brake switch**; `b2` & `b3[7]` = 8-ch rear bulb-out warnings | `20 00 00 00 00 00` |
| `42` | **`0x370`** | 3 | `7500 ms` | UEC | `b1[7]` (`0x80`) = **Parking/Headlights ON** (dimmer gate); front lamp/fog warnings | `00 80 00` |
| `43` | `0x350` | 3 | `7500 ms` | RRDM | Rear Right Door Module status (`b0[1:0]`); `b2[5]` = warning flag | `01 00 00` |
| `44` | `0x340` | 3 | `7500 ms` | RLDM | Rear Left Door Module status (`b0[1:0]`); `b2[5]` = warning flag | `01 00 00` |
| `45` | `0x330` | 2 | `7500 ms` | PDM | Passenger Door Module status (`b1[5:4]`); `b0[1]` = warning flag | `00 10` |
| `46` | `0x320` | 6 | `7500 ms` | DDM / CIM | Driver Door / Central Lock status (`b0[1:0]`); `b5[6]` = warning flag | `01 00 00 00 00 00` |
| `47` | `0x300` | 2 | `2500 ms` | BCM | Exterior light command (`b1`: `0x10` Low, `0x20` High); `b1[3]` = warning | `00 10` |
| `48` | **`0x290`** | 5 | `2500 ms` | CIM | **Column Stalks & Dimmer:** `b3` dimmer/rheostat; `b4[6]` (`0x40`) L, `b4[7]` (`0x80`) R | `00 00 00 80 40` |
| `49` | **`0x247`** | 0* | — | Tester | **ICM2 Physical Diagnostic Request (I-Bus ISO-TP)** | `01 3E 00 00 00 00 00 00` |
| `50` | `0x230` | 1 | `7500 ms` | CIM | Bridged gear display (`b0[6:4]`) & `b0[7]` transmission warning | `00` |
| `51` | `0x220` | 8 | `7500 ms` | CIM | Steering / comfort gateway status (`b0[4,3,1]`, `b7[4:0]`) | `10 00 00 00 00 00 00 00` |
| `52` | **`0x211`** | 4 | Event | BCM | **Turn-Signal Audio Click Trigger:** `b2` (`0xA8` L / `0x54` R / `0xFC` Haz), `b3 >> 1` ticks | `00 00 A8 43` |
| `53` | **`0x210`** | 8 | `7500 ms` | BCM / CIM | Body & ESP indicator (`b0[6:5]`), variant (`b4[6:3]`), **`b5[7]` = LHD/RHD** | `00 00 00 00 00 00 00 00` |
| `54` | `0x190` | 1 | `2500 ms` | Body | `b0[7]` & `b0[6]` warning flags | `00` |
| `55` | `0x183` | 3 | Event | SPA | **Parking Assistance (SPA):** `b0[7:6]==1` & `b0[5]` gates `b0[4:2]` SID alerts | `00 00 00` |
| `56` | `0x180` | 5 | `2500 ms` | CIM / SPA | Bridged drivetrain / turbo load & auxiliary status | `00 00 00 00 00` |
| `57` | `0x170` | 3 | `7500 ms` | CIM | Bridged coolant temp (`b1 = T_C + 40`), warnings (`b0[1:0]`), service ack (`b2 == 0xFF`) | `00 82 00` |
| `58` | `0x160` | 1 | `2500 ms` | CIM | Powertrain / A/C warning flags (`b0[4]`, `b0[0]`) | `00` |
| `59` | `0x140` | 5 | `2500 ms` | CIM | Ignition / crank / charging status | `01 00 00 00 00` |
| `60` | **`0x108`** | 6 | `2500 ms` | CIM | **Bridged Powertrain:** `b0[0]` running, `b1:b2` RPM, `b3:b4` km/h×10, `b5[0]` MIL | `01 03 52 00 00 00` |
| `61` | `0x101` | 0* | — | Tester | Functional GMLAN diagnostic broadcast (`b0 = 0xFE` target address on I-Bus) | `FE 01 3E 00 00 00 00 00` |
| `62` | **`0x091`** | 4 | `2500 ms` | CIM / ESP | `b1[7]` (`0x80`) = **Brake switch**; ABS/EBD/cruise warning flags | `00 80 00 00` |
| `63` | **`0x090`** | 1 | `2500 ms` | ISM | Ignition Switch Module status (`b0[7]` active, `b0[6]` fault after 1 s settle; distinct from `726 SLM` Shift Lever Module) | `80` |
| `64` | `0x070` | 2 | `2500 ms` | ACM (SDM) | Airbag / SRS warning flags (`b0[7]`, `b0[5]`) | `00 00` |
| `65` | **`0x060`** | 3 | `2500 ms` | CIM | **Master Ignition & Battery:** `b0:b1` (`0000` Off, `4000` Key-In, `0020` Acc, `0060` On, `00A0` Run); `b2` = battery V | `00 60 8A` |

*\*`DLC = 0` in RX descriptor tables denotes variable-length ISO 15765-2 (ISO-TP) frame acceptance.*

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 4. Bit-Level Frame & Signal Definitions

### 4.1 `0x460` — Illumination, Dimmer & Night Panel (I-Bus, `DLC = 5`)

Transmitted every **1000 ms** plus on-change (`100 ms` minimum inter-frame delay).

| Byte | Bits | Signal | Encoding & Behavior |
| :---: | :---: | :--- | :--- |
| **0** | `7` (`0x80`) | `AmbientInvalid` | `0` = dash phototransistor valid, `1` = sensor fault/invalid |
| **0** | `6` (`0x40`) | `NightPanelActive` | `0` = normal illumination, `1` = **Night Panel ON** |
| **0** | `5:0` | Reserved | `0` |
| **1** | `7:0` | `ClusterBrightness` | `0x00`–`0xFF` (`0`–`100%`) MIU backlighting; forced to `0x00` when `0x370` `b1[7] == 0` |
| **2** | `7:0` | `SwitchBrightness` | `0x00`–`0xFF` (`0`–`100%`) cabin switch backlighting; scaled down in Night Panel; `0x00` when lights OFF |
| **3** | `7:0` | `AmbientLightLevel` | `0x00`–`0xFF` filtered dash phototransistor reading |
| **4** | `7:0` | `DisplayBrightness` | `0x00`–`0xFF` LCD / SID-HPD brightness (also sent on SID UART opcode `0x80`) |

- **Full Brightness, Night Panel OFF:** `00 FF FF 03 FC`
- **Dimmed, Night Panel ON:** `40 40 20 03 40`

### 4.2 `0x310` — ESP Button, Service Reset & Vehicle Customizations (I-Bus, `DLC = 8`)

Transmitted every **3000 ms** plus immediately (`100 ms` min delay) on button edge or menu change. Factory idle payload: **`00 00 00 42 40 00 00 00`**.

| Byte | Bits | Signal | Encoding & Behavior |
| :---: | :---: | :--- | :--- |
| **0** | `7:6` | `AuxValidity` | `b0[7]` = `b5[5]` invalid; `b0[6]` = `b5[4]` invalid (`0` = valid) |
| **0** | `5:4` (`0x30`) | `UnitConfig` | `1` (`0x10`) Metric or `2` (`0x20`) Imperial/US display & climate units |
| **0** | `3:1` | `CustomOpt_0_1` | `b0[3]` (`0`/`1`), `b0[2:1]` (`0b00` or `0b11`) |
| **0** | `0` (`0x01`) | `ServiceResetReq` | `1` = request service reset; cleared once `0x108` online & `0x170` `b2 == 0xFF` |
| **1** | `5, 4, 2` | `CustomOpt_2_4` | Speed-warning / alarm / chime user options |
| **1** | `0` (`0x01`) | **`EspOffButton`** | Momentary dash **ESP/TCS OFF** switch (`1` = pressed, `0` = released) |
| **2** | `7:0` | Reserved | `0x00` |
| **3** | `7:6, 4:2, 1:0` | `CustomOpt_5_7` | Factory defaults: `b3[7:6]=1` (`0x40`), `b3[4:2]=0`, `b3[1:0]=2` (`0x02`) → `0x42` |
| **4** | `6, 5, 4:2` | `CustomOpt_8_10` | Rain sensor / climate / wipe options (factory default `0x40`) |
| **5** | `5, 4, 3:2` | `AuxControls` | `b5[5]` latched switch toggle; `b5[4]` aux flag; `b5[3:2]` 2-bit mode (holds VN `0x0B` 6 s) |
| **6** | `7:4` (`0xF0`) | `DoorLockMask` | Programmable central-locking preference mask (default `0x00`) |
| **7** | `7:4` (`0xF0`) | `AuxStatusFlags` | Two value/validity pairs: `b7[7:6]` and `b7[5:4]` |

### 4.3 `0x670` — Master Clock & Date Write Command (I-Bus, `DLC = 8`)

Event-driven (`100 ms` min delay) command sent to BCM whenever the user sets time/date (or when an external RTC corrects BCM after battery disconnect).

| Byte | Bits | Field | Encoding / Range |
| :---: | :---: | :--- | :--- |
| **0** | `7:5` | `CommandMode` | `(cmd & 0x07) << 5` (`1` → `0x20` = write clock/date) |
| **0–1** | `0[4:0], 1[7:0]` | `Params` | `0x00` for standard clock write |
| **2** | `7:0` | `Year` | `year - 2000` (e.g., `2026` → `0x1A`) |
| **3** | `7:4` | `Month` | `(month & 0x0F) << 4` (`1`–`12`, e.g., Dec = `0xC0`) |
| **4** | `7:3` | `Day` | `(day & 0x1F) << 3` (`1`–`31`) |
| **5** | `7:3` | `Hour` | `(hour & 0x1F) << 3` (`0`–`23`) |
| **6** | `7:2` | `Minute` | `(minute & 0x3F) << 2` (`0`–`59`) |
| **7** | `7:2, 1` | `Second` / `Invalid` | `((second & 0x3F) << 2) \| (invalid ? 0x02 : 0x00)` |

### 4.4 `0x627` — GMLAN Virtual Network Management (`VNMF`, I-Bus, `DLC = 8`)

Sent immediately on Virtual Network activation (`b0 = 0x01`), then every **3000 ms** (`b0 = 0x00`) while awake. Halted on key-OFF so I-Bus sleeps after **8000 ms**.

| Byte | Value | Meaning |
| :---: | :---: | :--- |
| **0** | `0x01` / `0x00` | `0x01` = Initial activation (`VNMF_Init`); `0x00` = Periodic keep-alive (`VNMF_Cont`) |
| **1–2** | Bitmask | Active Virtual Networks requested by Node `0x07` (`VN 0–7` in `b1`, `VN 8–11` in `b2`) |
| **3–7** | `00 00 00 00 00` | Reserved padding |

### 4.5 Secondary & Event-Driven TX Frames

- **`0x740` (P-Bus & I-Bus, `DLC = 6`, `3000 ms` + event):** Dual-bus infotainment/menu state (`00 00 00 00 00 00` idle).
- **`0x135` (I-Bus, `DLC = 1`, `100 ms`):** Active on `0x210` `b4[6:3] == 3` variants (`0x00` idle).
- **`0x200` (I-Bus, `DLC = 5`, Event):** Auxiliary body/horn/washer command (`b1[5:4]` mode, `b2`–`b3` params).
- **`0x100` (I-Bus, `DLC = 0`, Event):** Empty SWCAN High-Voltage Wake-Up (`HVWU`) pulse frame.

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 5. Behavioral State Machine & Diagnostics

### 5.1 Ignition, Power State & Bus Sleep Lifecycle
- **Wake:** When CIM `0x060` leaves `00 00`, ICM2 asserts HVWU (`0x100` if initiating wake), sends `0x627` (`01 ...`), wakes SID (`Pin 9 = +5V`), and maintains periodic `0x627`, `0x460`, `0x310`, and `0x740`.
- **Sleep:** When `0x060` returns to `00 00` and all Virtual Networks clear, ICM2 halts **all** periodic CAN TX and drops SID wake-up so I-Bus enters low-current sleep after **8000 ms**.

### 5.2 Interior Dimming, Clock Sync, Buttons & Audio Clicks
- **Dimmer Gate (`0x370` → `0x460`):** Forces `ClusterBrightness` (`b1`) and `SwitchBrightness` (`b2`) to `0x00` whenever exterior parking/headlights (`0x370` `b1[7]`) are OFF, while keeping `DisplayBrightness` (`b4`) on daytime ambient LUTs.
- **Master Clock (`0x520` ← BCM, `0x670` → BCM):** BCM owns `0x520` (`1 Hz`). ICM2 **never** transmits `0x520`; it sends `0x670` only to update BCM's RTC.
- **Turn-Signal Click Synthesis (`0x211`):** On `0x211` with `b2 & 0xC0 != 0` (`0xA8` Left, `0x54` Right, `0xFC` Hazards), ICM2 triggers **Click ON**, counts `(b3 >> 1) * 10 ms` (e.g., `0x43 >> 1 = 330 ms`), and triggers **Click OFF** over audio.
- **Warning Supervision:** Evaluates 92 warning conditions gated by ignition (`0x060`) and engine-running (`0x108` `b0[0]`), including 5 door/trunk/hood ajar states (`0x490`, FL/FR swapped by `0x210` `b5[7]`), TPMS (`0x530`), front/rear bulb-out (`0x370`/`0x380`/`0x440`), SPA (`0x183`), and 19 node-alive monitors (`0x570`–`0x582`, healthy = `0x20`).

### 5.3 Tech 2 GMLAN Diagnostics (`0x247` → `0x647` / `0x547`)
- **Transport:** ISO 15765-2 (`ISO-TP`), `5.04 s` (`504`-tick) session timeout without `0x3E` (`TesterPresent`).
- **Channel Diagnostic Access Policy:** Read/session services (`0x04`, `0x10`, `0x1A`, `0x20`, `0x28`, `0x3E`, `0xA5`, `0xA9`, `0xAA`) are accepted on **P-Bus, I-Bus, and O-Bus**. Privileged memory/configuration/IO services (`0x23`, `0x3B`, `0xA2`, `0xAE`) are **accepted on P-Bus and O-Bus only** (rejected on I-Bus).
- **UUDT DTC Stream (`0xA9` → `0x547`):** Responds to `03 A9 81 10` (`ECM` `0x7E0` and `CU` `0x257` use `$A9 81 12`; all other ECUs use `$A9 81 10`), streams matching DTCs as `81 <DTC_Hi> <DTC_Lo> <Symptom> <Status>`, and terminates with **`81 00 00 00 7E`** (0 DTCs if sent alone).

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 6. Open-Source ICM2 Replacement & Virtual O-Bus Emulation

### 6.1 Minimum Bus Contract to Keep the Car Happy

| Bus | CAN ID | Period / Trigger | Required Behavior |
| :--- | :--- | :--- | :--- |
| **I-Bus** | **`0x460`** (`DLC = 5`) | `1000 ms` + change | Broadcast dimmer/Night Panel; force `b1`/`b2 = 0x00` when `0x370` `b1[7] == 0` |
| **I-Bus** | **`0x310`** (`DLC = 8`) | `3000 ms` + change | Broadcast `00 00 00 42 40 00 00 00`; assert `b1[0]` for ESP OFF and `b0[0]` for service reset |
| **I-Bus** | **`0x627`** (`DLC = 8`) | `3000 ms` (Awake) | Send `01 00 ...` on wake, `00 00 ...` every 3 s while `0x060 != 00 00`; **halt on key-OFF** |
| **I-Bus** | **`0x670`** (`DLC = 8`) | Event | Send once to set BCM RTC when `0x520` `b5[7]` is set or user edits time |
| **I-Bus** | **`0x211`** (RX only) | Event | Synthesize audible turn-signal clicks locally (`(b3 >> 1) * 10 ms`) if O-Bus is removed |
| **P-Bus** | **`0x740`** + Diag | `3000 ms` / Event | Optional `0x740` + `0x247`/`0x251`–`0x25A` responder for Tech 2 zero-DTC scans |

### 6.2 Emulating a Healthy O-Bus (MOST25) With No Physical Optical Ring
**ICM2 is the sole gateway to the MOST25 optical ring**—no other CAN module touches optical fiber. To delete the physical O-Bus cleanly:
1. Report zero MOST ring-break DTCs on ICM2 (`0x247` `0xA9` → `0x547`: `81 00 00 00 7E`).
2. Intercept Tech 2 P-Bus diagnostic requests on **`0x251`–`0x25A`** for configured O-Bus slaves (`0x251=EHU`, `0x252=CDF/CDCF`, `0x253=AMP1`, `0x254=AMP2`, `0x255=CDCR`, `0x256=DVD`, `0x257=CU/PU`, `0x258=DAB`, `0x259–0x25A=Reserved`) and answer directly on **`0x651`–`0x65A`** (USDT `0x7E`/`0x50`/`0x60`/`0x44`) and **`0x551`–`0x55A`** (UUDT `81 00 00 00 7E`). Note that Tech 2 queries `CU/PU` (`0x257`) with `03 A9 81 12` and all other MOST slots with `03 A9 81 10`.
3. Synthesize `0x211` blinker clicks and `0x490`/`0x440`/`0x500` chimes locally.

### 6.3 Platform-Agnostic C99 Reference Implementation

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
    out[1] = cluster_lvl; /* Force 0x00 when 0x370 (b1 & 0x80) == 0 */
    out[2] = switch_lvl;  /* Force 0x00 when 0x370 (b1 & 0x80) == 0 */
    out[3] = ambient_lvl;
    out[4] = display_lvl;
}

/* 2. I-Bus 0x310 (DLC = 8): ESP Button, Service Reset & Factory Customizations */
static inline void icm2_pack_0x310(uint8_t out[8], bool esp_pressed,
                                   bool service_reset_req) {
    static const uint8_t defaults[8] = {
        0x00u, 0x00u, 0x00u, 0x42u, 0x40u, 0x00u, 0x00u, 0x00u
    };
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
static inline void icm2_pack_0x627(uint8_t out[8], bool is_init, uint16_t vn_mask) {
    memset(out, 0, 8);
    out[0] = is_init ? 0x01u : 0x00u;
    out[1] = (uint8_t)(vn_mask & 0xFFu);
    out[2] = (uint8_t)((vn_mask >> 8) & 0xFFu);
}

/* 5. P-Bus Virtual O-Bus Responder (0x251-0x25A -> 0x651-0x65A / 0x551-0x55A:
 *    EHU, CDF/CDCF, AMP1, AMP2, CDCR, DVD, CU/PU, DAB, Reserved #9-#10) */
static inline bool icm2_virtual_obus_diag(uint16_t rx_can_id,
                                          const uint8_t rx_data[8],
                                          uint16_t virtual_node_mask,
                                          uint16_t *out_can_id,
                                          uint8_t out_data[8]) {
    if (rx_can_id < 0x251u || rx_can_id > 0x25Au) return false;
    uint8_t slot = (uint8_t)(rx_can_id - 0x251u);
    if ((virtual_node_mask & (1u << slot)) == 0u) return false;
    if ((rx_data[0] & 0xF0u) != 0x00u) return false;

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
            out_data[0] = 0x03u; out_data[1] = 0x7Fu;
            out_data[2] = sid;   out_data[3] = 0x11u;
            return true;
    }
}

/* 6. I-Bus 0x211 (DLC = 4) Decoder: Turn-Signal Audible Click Trigger */
static inline bool icm2_decode_0x211_click(const uint8_t in[4],
                                           uint16_t *on_duration_ms) {
    if ((in[2] & 0xC0u) != 0u) {
        *on_duration_ms = (uint16_t)((in[3] >> 1) * 10u);
        return true;
    }
    return false;
}
```

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 7. SID-HPD (`115,200` bps UART) Protocol Specification

Documented from `V850/SF1` `UART1` (`0xFFFFF210`–`0xFFFFF21E` / `0xFFFFF244`–`0xFFFFF24E`) and the HPD protocol engine at `0x38000`–`0x3B900` (`12782531 AA`).

### 7.1 Physical Layer, Half-Duplex Framing & Checksum

- **Transceiver & Pins:** Differential CAN physical layer driven by `UART1` (`115,200 bps`, `8N1`, half-duplex single shared differential pair on ICM2 `Pin 7 (-)` and `Pin 8 (+)`) plus `+5V` hardware wake-up on `Pin 9`. Since RX is bridged to TX on the transceiver, ICM2 suppresses/discards local TX echo in `0x3980E`.
- **Packet Framing (`0x3934A` / `0x394CC`):**
  ```text
  [ DLC ] [ Payload[0] (Opcode) ] [ Payload[1 .. DLC-1] ] [ Checksum ]
  ```
  - `DLC`: Number of payload bytes (`1 .. 250`), excluding `DLC` itself and `Checksum`.
  - `Checksum`: Unsigned 8-bit sum of `DLC` plus all payload bytes:
    ```text
    Checksum = (DLC + sum(Payload[0 .. DLC-1])) & 0xFF
    ```
  - **Single-Byte Link Control Tokens:** `0x1C` (`ACK`) and `0x1B` (`NAK`) are exchanged on the link layer (`0x38ACA`–`0x38C30`, `0x397BA`) to acknowledge frame receipt or request retransmission.

### 7.2 Link, ACK/NAK & Retry State Machine

- **Wake & Link Initialization:** Assert `Pin 9 = +5V`, wait ~`50 ms` for SID boot, initialize link/contrast/brightness (`0x80`), and begin periodic supervision (`5000`-tick / `50 s` watchdog at `0x391BA`).
- **Stop-and-Wait Retry (`0x39052`–`0x39188`):** After transmitting a framed command, ICM2 waits `50 ms`–`100 ms` (`0x32`–`0x64` ticks) for `0x1C` (`ACK`). On timeout or `0x1B` (`NAK`), ICM2 retransmits up to 3 attempts before flagging link reset.

### 7.3 ICM2 → SID Transmit Commands & Control Opcodes

The HPD transmit scheduler (`0x39036`, 25 command slots) dispatches display, icon, brightness, and text updates over `0x38284` / `0x3836C` / `0x38394`:

| Opcode / Group | Payload Structure | Function & Address Reference |
| :--- | :--- | :--- |
| **`0x1C` / `0x1B`** | Control token (`DLC = 0` / raw) | Link-layer **ACK (`0x1C`)** and **NAK (`0x1B`)** (`0x38ACA`, `0x38ADC`, `0x397BA`) |
| **`0x15` / `0x16` / `0x17`** | `[Op] [Zone] [Mode/Flags...]` | Screen layout, active display zone & refresh trigger (`0x31C70`, `0x31D66`, `0x3A30C`) |
| **`0x18` / `0x1D`** | `[Op] [State]` | Display power / blanking / standby control (`0x3A764`, `0x3A7D2`) |
| **`0x20` / `0x40`** | `[Op] [X_Hi/Zone] [Y] [ASCII/Glyphs...]` | Write text / character run into `384×64` green dot-matrix region (`0x3A550`, `0x3A910`) |
| **`0x65` / `0x66` / `0x67`** | `[Op] [Win] [X] [Y] [W] [H] [Data...]` | Clear region, draw graphics/bargraph, or blit compressed icon/bitmap (`0x3A3B0`, `0x3A782`–`0x3A7C2`) |
| **`0x71` / `0x72`** | `[Op] [IconID] [Blink/State]` | Control `64×64` orange status/warning icon zone (`0x3A794`, `0x3A7A6`) |
| **`0x80`** | `[0x80] [Brightness]` | **Display Backlight / Contrast Level** (`0x00`–`0xFF`, scaled from `0x460` `b4` at `0x3A2F6`, `0x3AD3C`) |
| **`0x90` / `0x99`–`0x9F`** | `[Op] [Param...]` | Engineering / diagnostic / test-pattern & link status queries (`0x3A4BE`, `0x3B020`–`0x3B62E`) |

### 7.4 SID → ICM2 Receive Responses (`0x38794`)

Incoming SID packets validated by `0x39904` dispatch through the 8-way handler at `0x38794` (`0x3880A` jump table, updating status bitmasks at `0x211CE6`–`0x211CE7`):

| Slot | Response Type | Behavior in ICM2 (`0x38816`–`0x38894`) |
| :---: | :--- | :--- |
| **1–2** | `0x11` / `0x12` Link Ready & Init Ack | Clears link-init pending bits (`& 0xFD` / `& 0xFB`) and enables normal screen updates |
| **3–4** | Display / Buffer Status | Updates buffer-free / render-complete flags (`& 0xF7` / `& 0xEF`) |
| **5–6** | Hardware / Thermal Fault Status | Updates LCD driver / backlight supervision flags (`& 0xDF` / `& 0xBF`) |
| **7–8** | Firmware / Engineering Identification | Stores SID hardware/SW revision & diagnostic state (`& 0x7F` / `b5 & 0xFE`) |

### 7.5 Display Geometry & Built-In Font Metrics

- **Display Zones:** `384 × 64 px` green dot-matrix main text/graphics area + `64 × 64 px` amber/orange warning icon area.
- **Font Metric Tables:** Character width and kerning tables reside in Block 2 at **`0x148706`** and **`0x148F06`** (with cell heights `19 px`, `24 px`, `25 px`, and `64 px` defined at `0x1106EA`) so ICM2 computes pixel-exact centering and truncation before streaming strings over `115,200 bps` UART.

### 7.6 C99 SID-HPD Frame Packer & Checksum

```c
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define SID_HPD_ACK 0x1Cu
#define SID_HPD_NAK 0x1Bu

/* Packs [DLC][Opcode][Args...][Checksum] into out_buf (requires len + 3 bytes).
 * Returns total wire length (DLC + 2), where DLC = 1 + args_len. */
static inline size_t sid_hpd_pack_frame(uint8_t *out_buf, uint8_t opcode,
                                        const uint8_t *args, uint8_t args_len) {
    uint8_t dlc = (uint8_t)(1u + args_len);
    uint8_t sum = (uint8_t)(dlc + opcode);

    out_buf[0] = dlc;
    out_buf[1] = opcode;
    for (uint8_t i = 0; i < args_len; ++i) {
        out_buf[2u + i] = args[i];
        sum = (uint8_t)(sum + args[i]);
    }
    out_buf[2u + args_len] = sum;
    return (size_t)dlc + 2u;
}

/* Convenience helper: set SID-HPD brightness (opcode 0x80, 0x00..0xFF) */
static inline size_t sid_hpd_pack_brightness(uint8_t out_buf[4], uint8_t level) {
    return sid_hpd_pack_frame(out_buf, 0x80u, &level, 1u);
}
```

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 8. Cross-Module Handshakes (`0x310` ESP & Climate, `0x535` Fuel, `openSID` & Verified GMLAN Tables)

### 8.1 Closed-Loop `ESP OFF` Pulse (`0x310` `b1[0]` ↔ `0x210` `b0[6:5]`) & `ACC` Auto Heated Seats (`0x310` `b4[6]`)
- **`ESP` Toggle Handshake (see [`openTCS`](https://github.com/jbsanderson92/openTCS)):** Toggling `ESP` from the `ICM2` menu pulses `0x310` **Byte 1 bit 0 (`0x01`)** `= 1` for **`>= 250–350 ms`**, then clears `b1[0] = 0`. Authoritative ECU state is read back passively from `CIM` I-Bus **`0x210` Byte 0 bit 5 (`0x20` = `ESP OFF` latched → `SID_ICON_ESP_OFF = 108`)** and **bit 6 (`0x40` = `ESP` fault)**.
- **`ACC` Normal-Mode Climate & Auto Heated Seat Gate (see [`openACC`](https://github.com/jbsanderson92/openACC)):** `ACC` `12758248 CA` parses `0x310` (`DLC = 7`, `$23AF..$23B5`), where **Byte 4 bit 6 (`0x40`) = `0`** enables ACC's internal Automatic Heated Seat Engine (`39/46/56 °C` closed-loop + `0x070` `b0[5]` passenger occupancy gate) and **`1`** selects Manual/OFF at startup.

### 8.2 `0x535` Cumulative Fuel Integration (`2.6 mL / tick`) & Trip Economy Math
- **`0x535` (`DLC = 8`, I-Bus Fuel Broadcast):**
  - **`d[1..2]` (`uint16_t` Big-Endian):** Monotonic wrapping fuel consumption counter scaled at **`2.6 mL / tick`** (`delta_ml = ((uint16_t)(cur - prev)) * 2.6f`). Combining `delta_ml` with `0x108` (`0.1 km/h`) / `0x450` odometer distance yields exact OEM instantaneous & average `L/100 km` and `MPG` without polling P-Bus `0x7E0`!
  - **`d[3]` (`uint8_t`):** Smoothed fuel tank level percentage (`0..100 %`).

### 8.3 `openSID` & `openEHU` Companion Specifications + Reference Testbed Captures
- For the complete `115.2 kbps` `SID-HPD` `0x32` raw `64×8` monochrome tile streaming (`48` green + `8` orange tiles), `0x10` `makeText` subregions `0xD0..0xDB`, `0x80` `0x00..0x79` hardware fade ramp, `0x9F` self-test mode, and `IDs 65..169` amber icon catalog, see **[`openSID`](https://github.com/jbsanderson92/openSID)**.
- For `MY03–06` MOST (`0x251..0x258`) vs. `MY07–11` native I-Bus `EHU`/`UHP`/`SDAR`/`OnStar` diagnostics, see **[`openEHU`](https://github.com/jbsanderson92/openEHU)**.
- **Reference Hardware Architecture:** Multi-transceiver 3.3 V gateway testbed pairing a `TH8056` SWCAN transceiver (I-Bus + `DS1339` RTC backup for `0x670` clock restore) with dual differential transceivers (`SN65HVD230` for `500 kbps` P-Bus and `115.2 kbps` `SID-HPD`):

<img src="images/johnscar/sleep.png" alt="Reference ICM2 bus sleep verification" width="600" />


### 8.4 Verified `$1A` Live-Data & Identification DIDs (`36` Entries — `0x247` I-Bus & P-Bus)

| Service | DID / PID | Parameter Name | Byte.Bit | Width (b) | Sign | Scaling / Decode | Unit |
| :---: | :---: | :--- | :---: | :---: | :---: | :--- | :---: |
| `0x1A` | **`0x90`** | Vehicle Identification Number (VIN) | `0.0` | `136` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0x97`** | System Name / Engine Type | `0.0` | `128` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0xC1`** | Hardware Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xCB`** | End Model Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xC2`** | Software Module Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xCC`** | Base Model Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xDB`** | Calibration Alpha Code | `0.0` | `16` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0x99`** | Programming Date | `0.0` | `32` | `U` | `bcd_date` | — |
| `0x1A` | **`0x98`** | Repair Shop / Tester Serial | `0.0` | `80` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0x9A`** | Diagnostic Data / State | `0.0` | `16` | `U` | `hex` | — |
| `0x1A` | **`0xB0`** | ECU GMLAN Diagnostic Address | `0.0` | `8` | `U` | `hex` | — |
| `0x1A` | **`0x41`** | ICM Firmware Build Version ($41) | `0.0` | `168` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0x01`** | ICM Security Marriage State ($01) | `0.0` | `8` | `U` | `hex` | — |
| `0x1A` | **`0x05`** | ICM Display Type Variant ($05) | `0.0` | `8` | `U` | `hex` | — |
| `0x1A` | **`0x0B`** | ICM Audio Amplifier Config ($0B) | `0.0` | `8` | `U` | `hex` | — |
| `0x1A` | **`0x0D`** | ICM Clock & Units Setting ($0D) | `0.0` | `8` | `U` | `hex` | — |
| `0x1A` | **`0x13`** | ICM Night Panel / Dimmer Cal ($13) | `0.0` | `16` | `U` | `hex` | — |
| `0x1A` | **`0x1C`** | ICM SID Backlight Level ($1C) | `0.0` | `8` | `U` | `x` | % |
| `0x1A` | **`0x1D`** | ICM Screen Backlight Level ($1D) | `0.0` | `8` | `U` | `x` | % |
| `0x1A` | **`0x33`** | ICM Park Assist Audio Config ($33) | `0.0` | `8` | `U` | `hex` | — |
| `0x1A` | **`0x34`** | ICM Aux Parking Heater Config ($34) | `0.0` | `8` | `U` | `hex` | — |
| `0x1A` | **`0x3F`** | ICM MOST O-Bus Ring Node Count ($3F) | `0.0` | `8` | `U` | `x` | — |
| `0x1A` | **`0x77`** | ICM Hardware Revision ($77) | `0.0` | `16` | `U` | `hex` | — |
| `0x1A` | **`0x78`** | ICM Software Revision ($78) | `0.0` | `24` | `U` | `hex` | — |
| `0x1A` | **`0x08`** | ICM CD player in dash ($08) | `3.7` | `1` | `U` | `enum` | — |
| `0x1A` | **`0x08`** | ICM CD player in dash ($08) | `3.6` | `1` | `U` | `enum` | — |
| `0x1A` | **`0x08`** | ICM Telephone Type ($08) | `2.6` | `1` | `U` | `enum` | — |
| `0x1A` | **`0x08`** | ICM Navigation System ($08) | `4.6` | `1` | `U` | `enum` | — |
| `0x1A` | **`0x08`** | ICM Navigation System ($08) | `5.2` | `1` | `U` | `enum` | — |
| `0x1A` | **`0x0C`** | ICM Engine denomination ($0C) | `0.0` | `8` | `U` | `enum` | — |
| `0x1A` | **`0x22`** | ICM Engine denomination ($22) | `0.0` | `4` | `U` | `enum` | — |
| `0x1A` | **`0x30`** | ICM Engine denomination ($30) | `7.0` | `8` | `U` | `enum` | — |
| `0x1A` | **`0x08`** | ICM Voice Control ($08) | `4.2` | `1` | `U` | `enum` | — |
| `0x1A` | **`0x08`** | ICM Voice Control ($08) | `4.0` | `1` | `U` | `enum` | — |
| `0x1A` | **`0x08`** | ICM Radio ($08) | `5.1` | `1` | `U` | `enum` | — |
| `0x1A` | **`0x08`** | ICM Radio ($08) | `5.0` | `1` | `U` | `enum` | — |

### 8.5 Verified `$AE` (`DeviceControl`) Actuators (`4` Entries)

| CPID | Actuator / Control Function | `param_len` | Activate Bytes | Release Bytes | Session | `$27` Gate | `0x3E` Keep-Alive |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| **`0x1C`** | ICM SID Upper Display Backlight (50%) | `1` | `0x32` | `0x00` | `0x10:0x02` | No | `2000 ms` |
| **`0x1D`** | ICM Center Screen Backlight (50%) | `1` | `0x32` | `0x00` | `0x10:0x02` | No | `2000 ms` |
| **`0x1E`** | ICM & SIDC Button Illumination (50%) | `1` | `0x32` | `0x00` | `0x10:0x02` | No | `2000 ms` |
| **`0xD0`** | ICM SID Display Pixel Self-Test | `1` | `0x01` | `0x00` | `0x10:0x02` | No | `2000 ms` |

### 8.6 Verified `$3B` (`THALIS`) Infotainment & Optical Ring Configurations (`34` Entries)

| DID | Len (B) | Byte | Mask (`Shift`) | Configuration Parameter | Encoded Option Values | Session | `$27` Gate |
| :---: | :---: | :---: | :---: | :--- | :--- | :---: | :---: |
| **`0x08`** | `6` | `3` | `0x80` (`>>7`) | ICM CD player in dash | `0x00` = CDCF / CDF, `0x80` = No CD | `0x10:0x02` | No |
| **`0x08`** | `6` | `3` | `0x40` (`>>6`) | ICM CD player in dash | `0x00` = CDF / CDCF, `0x40` = No CD | `0x10:0x02` | No |
| **`0x08`** | `6` | `2` | `0x40` (`>>6`) | ICM Telephone Type | `0x00` = AMPS, `0x40` = Without phone / GSM | `0x10:0x02` | No |
| **`0x08`** | `6` | `4` | `0x40` (`>>6`) | ICM Navigation System | `0x00` = Without / With, `0x40` = Prepared for GPS Navigation | `0x10:0x02` | No |
| **`0x08`** | `6` | `5` | `0x04` (`>>2`) | ICM Navigation System | `0x00` = Without / With, `0x04` = Prepared for GPS Navigation | `0x10:0x02` | No |
| **`0x0C`** | `1` | `0` | `0xFF` (`>>0`) | ICM Engine denomination | `0x00` = Z19DT, 1.9TiD (8v 120hp) / B207E, 1.8t, `0x01` = Z19DTH, 1.9TiD (16v 150hp) / B207L, 2.0t, `0x02` = B207R, 2.0T (AERO), `0x03` = B207S, 2.0t (CV US) - 210hp, `0x04` = D223L, 2.2TiD, `0x05` = Z18XE, 1.8i (+2 more) | `0x10:0x02` | No |
| **`0x22`** | `1` | `0` | `0x0F` (`>>0`) | ICM Engine denomination | `0x00` = D223L, 2.2TiD / B207E, 1.8t, `0x01` = B207L, 2.0t, `0x02` = B207R, 2.0T (AERO), `0x03` = B207S, 2.0t (CV US) - 210hp, `0x04` = Z18XE, 1.8i, `0x05` = Z19DT, 1.9TiD (8v 120hp) (+3 more) | `0x10:0x02` | No |
| **`0x30`** | `17` | `7` | `0xFF` (`>>0`) | ICM Engine denomination | `0x00` = B207E, 1.8t / Z18XE, 1.8i, `0x01` = B207L, 2.0t, `0x02` = B207R, 2.0T (AERO), `0x03` = B207S, 2.0t (CV US) - 210hp, `0x04` = D223L, 2.2TiD, `0x05` = Z19DT, 1.9TiD (8v 120hp) (+3 more) | `0x10:0x02` | No |
| **`0x08`** | `6` | `4` | `0x04` (`>>2`) | ICM Voice Control | `0x00` = Without / Advanced, `0x04` = > | `0x10:0x02` | No |
| **`0x08`** | `6` | `4` | `0x01` (`>>0`) | ICM Voice Control | `0x00` = Without / >, `0x01` = Advanced | `0x10:0x02` | No |
| **`0x08`** | `6` | `5` | `0x02` (`>>1`) | ICM Radio | `0x00` = Japan / EU, `0x02` = Asia Pacific / US | `0x10:0x02` | No |
| **`0x08`** | `6` | `5` | `0x01` (`>>0`) | ICM Radio | `0x00` = Japan / EU, `0x01` = Asia Pacific / US | `0x10:0x02` | No |
| **`0x08`** | `6` | `5` | `0x80` (`>>7`) | ICM Tilt Sensor | `0x00` = Without, `0x80` = With | `0x10:0x02` | No |
| **`0x08`** | `6` | `2` | `0x10` (`>>4`) | ICM Market | `0x00` = EU / US, `0x10` = GB / CA | `0x10:0x02` | No |
| **`0x08`** | `6` | `4` | `0x80` (`>>7`) | ICM Market | `0x00` = GB / US, `0x80` = ME | `0x10:0x02` | No |
| **`0x08`** | `6` | `4` | `0x08` (`>>3`) | ICM Market | `0x00` = EU / US, `0x08` = GB / CA | `0x10:0x02` | No |
| **`0x08`** | `6` | `4` | `0x01` (`>>0`) | ICM Market | `0x00` = EU / US, `0x01` = GB / CA | `0x10:0x02` | No |
| **`0x21`** | `2` | `0` | `0x02` (`>>1`) | ICM Market | `0x00` = EU / ME, `0x02` = GB | `0x10:0x02` | No |
| **`0x08`** | `6` | `1` | `0x40` (`>>6`) | ICM Radio Type | `0x00` = Prepared, `0x40` = IHU - Infotainment Head Unit / EHU - Entertainment Head | `0x10:0x02` | No |
| **`0x08`** | `6` | `1` | `0x04` (`>>2`) | ICM Radio Type | `0x00` = Prepared / IHU - Infotainment Head Unit, `0x04` = EHU - Entertainment Head | `0x10:0x02` | No |
| **`0x08`** | `6` | `4` | `0x20` (`>>5`) | ICM Radio Type | `0x00` = Prepared / EHU - Entertainment Head, `0x20` = IHU - Infotainment Head Unit | `0x10:0x02` | No |
| **`0x08`** | `6` | `1` | `0x80` (`>>7`) | ICM Telephone | `0x00` = Prepared without Microphone, `0x80` = Prepared with Microphone | `0x10:0x02` | No |
| **`0x08`** | `6` | `1` | `0x40` (`>>6`) | ICM Telephone | `0x00` = Prepared without Microphone, `0x40` = Prepared with Microphone / OnStar | `0x10:0x02` | No |
| **`0x08`** | `6` | `1` | `0x20` (`>>5`) | ICM Telephone | `0x00` = Prepared without Microphone, `0x20` = OnStar | `0x10:0x02` | No |
| **`0x08`** | `6` | `1` | `0x04` (`>>2`) | ICM Telephone | `0x00` = Prepared without Microphone, `0x04` = Prepared with Microphone | `0x10:0x02` | No |
| **`0x08`** | `6` | `2` | `0x80` (`>>7`) | ICM Telephone | `0x00` = Prepared without Microphone, `0x80` = OnStar | `0x10:0x02` | No |
| **`0x08`** | `6` | `2` | `0x40` (`>>6`) | ICM Telephone | `0x00` = Prepared without Microphone, `0x40` = Prepared with Microphone / OnStar | `0x10:0x02` | No |
| **`0x08`** | `6` | `2` | `0x20` (`>>5`) | ICM Telephone | `0x00` = Prepared without Microphone, `0x20` = OnStar | `0x10:0x02` | No |
| **`0x08`** | `6` | `4` | `0x20` (`>>5`) | ICM Telephone | `0x00` = Prepared without Microphone, `0x20` = Prepared with Microphone | `0x10:0x02` | No |
| **`0x08`** | `6` | `4` | `0x01` (`>>0`) | ICM Telephone | `0x00` = Prepared without Microphone, `0x01` = OnStar | `0x10:0x02` | No |
| **`0x08`** | `6` | `0` | `0xFF` (`>>0`) | ICM Telephone | `0x00` = OnStar, `0x30` = Prepared without Microphone, `0x31` = Prepared with Microphone | `0x10:0x02` | No |
| **`0x08`** | `6` | `0` | `0xFF` (`>>0`) | ICM Country setting | `0x00` = South Africa / United States of America / Korea / Japan, `0x01` = China / Canada / Taiwan, `0x02` = Cyprus / Mexico / Singapore, `0x03` = Greece / Thailand, `0x04` = Israel / Malysia, `0x05` = Turkey (+40 more) | `0x10:0x02` | No |
| **`0x0A`** | `9` | `0` | `0x0F` (`>>0`) | ICM Country setting | `0x00` = South Africa / Irland / United States of America, `0x01` = China / Malta, `0x02` = Korea / England, `0x03` = Taiwan, `0x04` = Cyprus, `0x05` = Greece (+10 more) | `0x10:0x02` | No |
| **`0x0A`** | `9` | `2` | `0x0F` (`>>0`) | ICM Country setting | `0x00` = South Africa / United States of America, `0x01` = China / Mexico, `0x02` = Korea / Japan, `0x03` = Taiwan / Canada, `0x04` = Cyprus, `0x05` = Greece (+10 more) | `0x10:0x02` | No |

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 9. Saab 9-3 (9440) Open-Source Ecosystem

This specification is part of the **openLAN93ng** clean-room vehicle network documentation suite (27 public repositories):

| Repository | Target Module / Specification | Bus(es) | Focus |
| :--- | :--- | :---: | :--- |
| **[`openLAN93ng`](https://github.com/jbsanderson92/openLAN93ng)** | Master Vehicle Network & Diagnostic Guide | P + I + O + HPD | Topology, Tech 2 / CANdi architecture, GMLAN timing, `$27` flow & full CAN signal matrix |
| **[`openICM2`](https://github.com/jbsanderson92/openICM2)** | Infotainment Control Module 2 (`12782531 AA`) | P + I + O + HPD | *(This repository)* Dual-bus gateway, `0x310` customization, `0x535` fuel & Virtual O-Bus coexistence |
| **[`openSID`](https://github.com/jbsanderson92/openSID)** | Saab Information Display (`SID` / `SID-HPD`) | I-Bus + HPD | Pre-MOST `0x241` I-Bus SID & `115.2 kbps` differential UART `SID-HPD` display protocol |
| **[`openCIM`](https://github.com/jbsanderson92/openCIM)** | Column Integration Module (`12842079 AA`) | P + I | P/I gateway, `M16C` 3-bank CRC, `93LC66A` NVM architecture, SAS `0x130` & stalks |
| **[`openECU`](https://github.com/jbsanderson92/openECU)** | Trionic 8 Engine Control Module (`55569581`) | P-Bus | Dual-`MC68332` T8 telemetry, `0x301` boost, `$23` SRAM / Mode `$01` polling & `$AE` CPIDs |
| **[`openTCM`](https://github.com/jbsanderson92/openTCM)** | Aisin `AW55-50SN` / `AF40` TCM (`55560822 AA`) | P-Bus | `SH7055` 512 KB map, `0x070000` shift/TCC calibration spec, `0x020B60` checksum & Module-03 flash |
| **[`openTCS`](https://github.com/jbsanderson92/openTCS)** | ABS / TCS / ESP Stability Module (`0x243`) | P-Bus | `0x280` wheel speeds, `0x380`/`0x091` brake/ESP telemetry & `0x210`/`0x310` ESP-OFF handshake |
| **[`openEHPS`](https://github.com/jbsanderson92/openEHPS)** | Electro-Hydraulic Power Steering (`0x244`) | P-Bus | Vehicle-speed & steering-angle pump current/RPM regulation & 15 `$1A` DIDs |
| **[`openAHL`](https://github.com/jbsanderson92/openAHL)** | Automatic Headlamp Leveling / AFL (`0x249`) | P-Bus | Bi-Xenon axle height & steering swivel telemetry, `CPID 0x01` (`0x0102` release) & `$3B` coding |
| **[`openRDCM`](https://github.com/jbsanderson92/openRDCM)** | Haldex XWD Rear Diff & `SCM` (`0x24F` / `0x7E3`) | P-Bus | XWD clutch / eLSD hydraulic pressure telemetry, 17+17 `$1A` DIDs & `$3B` coding |
| **[`openBCM`](https://github.com/jbsanderson92/openBCM)** | Body Control Module (`12779988 AA`) | I + P | Exterior lamps `0x300`, blink master `0x211`, RTC `0x520`, active-low `0xFF` `$AE` release & 20 `$3B` |
| **[`openMIU`](https://github.com/jbsanderson92/openMIU)** | Main Instrument Unit (`12763132 AA`) | I-Bus | Cluster gauges, odometer `0x450`, `0x535` `2.6 mL/tick` fuel integration, 8 `$AE` & 67 `$3B` |
| **[`openUEC`](https://github.com/jbsanderson92/openEUC)** | Underhood Electrical Center (`12783250 BE`) | I-Bus | Front lamps `0x370`, 4-stage `78K0` output pipeline, 20 `$AE` (`$AE F0` reset) & 13 `$3B` |
| **[`openREC`](https://github.com/jbsanderson92/openREC)** | Rear Electrical Center (`12772126 AE`) | I-Bus | Rear lamps/brake `0x380`, `PROFET` PWM banks, 22 `$AE` (`$AE F0` reset) & 4 `$3B` |
| **[`openACC`](https://github.com/jbsanderson92/openACC)** | Automatic Climate Control (`12758248 CA`) | I-Bus | `0x310` `DLC=7` getters, auto heated-seat engine (`0x070` SRS), `0x400`/`0x545` & 63-entry `$AE` table |
| **[`openDDM`](https://github.com/jbsanderson92/openDDM)** | Driver Door Module (`12772005 BA`) | I-Bus | Master window/mirror/lock arbitration `0x320`, 30 `$1A` DIDs, 15 `$AE` CPIDs & SPS map |
| **[`openPDM`](https://github.com/jbsanderson92/openPDM)** | Passenger Door Module (`12772004 BA`) | I-Bus | Passenger window/curb-mirror/lock status `0x330`, 30 `$1A` DIDs, 15 `$AE` CPIDs & SPS map |
| **[`openRDM`](https://github.com/jbsanderson92/openRDM)** | Rear Left & Right Door Modules (`0x24A` / `0x24B`) | I-Bus | `RLDM` (`0x340`) & `RRDM` (`0x350`) anti-pinch window/lock nodes, 31/30 DIDs & 6 `$AE` CPIDs |
| **[`openDSM`](https://github.com/jbsanderson92/openDSM)** | Driver & Passenger Seat Modules (`0x244` / `0x25A`) | I-Bus | Memory/power seat hall positioning, `AC3=0x20` 2-byte `$34` SPS quirk & 10 `$AE` motor CPIDs |
| **[`openSPA`](https://github.com/jbsanderson92/openSPA)** | Saab Parking Assistance (`12782474 AA`) | I-Bus | HCS12 `rd34_size=0`/`td36_sub=0x00` GBF stream, `0x500`/`0x183` distance/chime & `$AE` actuators |
| **[`openACM`](https://github.com/jbsanderson92/openACM)** | Airbag / Sensing & Diagnostic Module (`0x257`) | I-Bus | `0x070` SRS telltale & `b0[5]` passenger occupancy, 36 squib/sensor DIDs & 52 `$3B` `THALIS` configs |
| **[`openSRM`](https://github.com/jbsanderson92/openSRM)** | Sunroof Module (`12755983 EA`, `0x24D`) | I-Bus | `0x470` roof position/comfort-close broadcast, 28 `$1A` DIDs, 5 `$AE` CPIDs & HCS12 SPS map |
| **[`openSTC`](https://github.com/jbsanderson92/openSTC)** | Convertible Soft-Top Controller (`0x24E`) | I-Bus | Hydraulic pump/tonneau/bow latch state machine, 20 `$1A` DIDs, 2 `$AE` CPIDs & 7 `$3B` configs |
| **[`openTPMM`](https://github.com/jbsanderson92/openTPMM)** | Tire Pressure Monitoring Module (`0x25F`) | I-Bus | `0x530` 4-corner RF sensor ID/pressure/temp/battery telemetry, 24 `$1A` DIDs & 9 `$3B` placard configs |
| **[`openSLM`](https://github.com/jbsanderson92/openSLM)** | Shift Lock / Selector Lever Module (`0x25C`) | I-Bus | `0x230` PRNDM & Sentronic `M`/`+`/`-` gate broadcast, key/shift-lock solenoids & 2 `$AE` CPIDs |
| **[`openEHU`](https://github.com/jbsanderson92/openEHU)** | Entertainment Head Unit & Telematics (`0x258`+) | I-Bus + O-Bus | MY07+ `EHU` (`0x258`), `UHP` (`0x259`), `SDAR` (`0x253`), `OnStar` (`0x24D`/`0x25D`) & MOST coexistence |
| **[`openAHM`](https://github.com/jbsanderson92/openAHM)** | Additional / Parking Heater Module (`0x25E`) | I-Bus | Fuel-fired combustion fan/glow-pin/metering-pump/coolant-pump telemetry, ACC wake & 15 `$1A` DIDs |

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 10. Support, Legal Notice & Disclaimer

If you find this specification useful and want to fuel more 3AM clean-room builds, consider donating via PayPal:

[![Donate via PayPal](https://img.shields.io/badge/Donate-PayPal-00457C?style=for-the-badge&logo=paypal&logoColor=white)](https://www.paypal.com/donate/?business=KK8LANY5RT7ZC&no_recurring=0&item_name=to+support+more+3AM+projects&currency_code=USD)

### Legal Notice & Trademark Disclaimer
- **License:** Released under the **[MIT License](LICENSE)** — free to use, study, modify, and redistribute with attribution.
- **Independent Clean-Room Interoperability Specification:** Created solely for vehicle diagnostics, repair, education, bench testing, and aftermarket hardware interoperability (consistent with lawful interoperability analysis principles such as 17 U.S.C. § 1201(f) and right-to-repair).
- **No OEM Assets Distributed:** No OEM firmware images, calibration archives, copyrighted code, or proprietary diagnostic software tools are hosted, distributed, or linked in this repository.
- **Security Exclusion:** Anti-theft, vehicle security, key-authentication, seed-to-key algorithms, and immobilizer access-control secrets are intentionally excluded from this documentation.
- **Trademarks:** `Saab`, `General Motors`, `GMLAN`, `Tech 2`, `TIS2000`, `GlobalTIS`, `Trionic`, `Aisin`, `Haldex`, `Valeo`, `Delphi`, `Bosch`, `Lear`, `Continental`, `Hella`, `Webasto`, `Eberspächer`, `Freescale`/`NXP`, `Renesas`, `NEC`, `Motorola`, and all referenced part numbers are trademarks or property of their respective owners and are used nominatively solely for compatibility identification. This project is independent and not affiliated with or endorsed by any manufacturer.
- **Warranty & Safety Disclaimer:** Provided strictly **"AS IS"** without warranty of any kind, express or implied. Users are solely responsible for verifying vehicle wiring, bus termination, fusing, safety interlocks, emissions compliance, lighting/restraint/brake regulations, and off-road or bench validation before operation. Always verify wiring, bus termination, and sleep quiescent current before installing custom hardware in a vehicle.

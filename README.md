# openICM2

## Support

If you find this project useful and want to fuel more 3AM builds, consider [buying me a coffee / donating via PayPal](https://www.paypal.com/donate/?business=KK8LANY5RT7ZC&no_recurring=0&item_name=to+support+more+3AM+projects&currency_code=USD).











# 2003–2006 Saab 9-3 (9440) ICM2 Master I-Bus & P-Bus Protocol Specification

Open-source technical reference for the Saab 9-3 NG **Infotainment Control Module 2 (ICM2)**, reverse-engineered from factory GlobalTIS firmware (`vip_icm2.gbf`, SW Part Number `12782531 AA`, build `VIP405_ICM2-2.1.5.RC1`) and cross-verified against live vehicle bus captures.

---

## 1. Hardware, Firmware & Bus Architecture

### 1.1 Processor & Memory Map (NEC V850/SF1)

The ICM2 Vehicle Interface Processor (VIP) is a 32-bit little-endian **NEC V850/SF1** microcontroller executing a 48-task cooperative RTOS (`FUN_ram_0000c5fc`) driven by a **10 ms base tick** (`0x00117128`).

| Region | Address Range | Size | Purpose |
|---|---|---|---|
| **Bootloader Flash** | `0x00000000`–`0x00004EEF` | 20,208 B | Factory bootloader (not included in application `.gbf`) |
| **Internal Flash (Block 0)** | `0x00004EF0`–`0x0003F650` | 239,456 B | Core RTOS, CAN driver, NM, dimmer, diagnostics (`0x00004EF0` jump table) |
| **Internal Flash Footer (Block 1)** | `0x0003FFE0`–`0x0003FFFF` | 32 B | Build ID `VIP405_ICM2-2.1.5.RC1` + checksum |
| **External Flash (Block 2)** | `0x00110000`–`0x001B80C4` | 688,324 B | CAN config tables, UI/menu logic, warning engine, string tables |
| **External Flash Footer (Block 3)** | `0x001FFFE0`–`0x001FFFFF` | 32 B | Build ID `VIP405_ICM2-2.1.5.RC1` + checksum |
| **External RAM (ERAM)** | `0x00200000`–`0x0023FFFF` | 256 KB | Runtime CAN timers, NM state (`0x00213080`–`0x002132BF`), MOST buffers |
| **Internal RAM (IRAM)** | `0xFFFFB000`–`0xFFFFEFFF` | 16 KB | Stack (`sp=0xFFFFBB3C`), NVM mirror (`0xFFFFCCxx`–`0xFFFFD0xx`), CAN payload buffers (`0xFFFFECE4`–`0xFFFFEED8`), RAM flash driver (`flshSF1.gbf`) |
| **Peripheral I/O** | `0xFFFFF000`–`0xFFFFFFFF` | 4 KB | V850/SF1 on-chip CAN, UART, GPIO button matrix, rotary encoders, ADC |

**GBF Container Format:** After gunzipping the GlobalTIS BLOB, the `.gbf` file starts with a 12-byte big-endian header (`checksum_u16`, `type_u16`, `node_u8`, `partno_u32`, `alpha_2s`, `nblocks_u8`) followed by $N \times 8$-byte `(start_addr_be32, length_be32)` descriptors. Each payload block is padded with `0xFF` to a **240-byte (`0xF0`)** GMLAN TransferData chunk boundary.

### 1.2 Communication Interfaces

The ICM2 bridges four physical links:

| Interface | Physical Layer | Baud Rate | Role |
|---|---|---|---|
| **Channel 0: P-Bus** | 2-wire High-Speed CAN (ISO 11898) | 500 kbps | Powertrain/chassis telemetry RX (26 IDs), dual-bus `0x740` TX, and MOST-to-OBD diagnostic gateway |
| **Channel 1: I-Bus** | Single-Wire CAN (GMLAN SWCAN + HVWU) | 33.333 kbps | Primary body/interior bus: 67 RX IDs, 11 TX IDs (dimmer, buttons, customizations, clock-set, NM, security) |
| **SID-HPD** | UART over CAN physical layer | 115,200 bps | Dedicated link to dash-top SID (`384x64` px green LCD + `64x64` px orange icon zone; checksum = MSB of all non-DLC bytes) |
| **O-Bus (MOST25)** | Plastic optical fiber ring | 22.5 MHz | Infotainment ring master controlling EHU, AMP1/AMP2, CD/CDC, DVD, CU/PU, and audible chimes/clicks |

### 1.3 Firmware CAN Table Map

The V850/SF1 CAN controller stores 11-bit standard CAN IDs shifted left by 2 bits in the upper 16-bit halfword of each 32-bit little-endian entry:

$$\text{CAN\_ID} = (\text{word}_{32} \gg 18) \mathbin{\&} \text{0x7FF}$$

| Table | Flash Address | Entries | Notes |
|---|---|---|---|
| **TX CAN IDs** | `0x001167C4` | 34 (`23` P-Bus + `11` I-Bus) | `H[0x00..0x16]` = P-Bus, `H[0x17..0x21]` = I-Bus |
| **TX DLCs** | `0x0011684C` | 34 bytes | `0`–`8` bytes per handle |
| **TX Data Buffer Pointers** | `0x00116870` | 34 (`uint32_t` LE) | IRAM `0xFFFFEE84`–`0xFFFFEED8` (plus `0x00213098` for `0x627`) |
| **TX Cycle Timers** | `0x00116454` / `0x001164E8` | 23 / 11 (`uint16_t` LE) | Reload ticks at 10 ms/tick (`0` = event-driven only) |
| **TX Minimum Delays** | `0x00117128` / `0x00117174` | 23 / 11 bytes | Debounce floor in 10 ms ticks (`10` = 100 ms, `5` = 50 ms) |
| **RX CAN IDs** | `0x00116A20` | 93 (`26` P-Bus + `67` I-Bus) | Sorted descending within each channel |
| **RX DLCs** | `0x00116B94` | 93 bytes | Expected frame length per RX handle |
| **RX Data Buffer Pointers** | `0x00116BF4` | 93 (`uint32_t` LE) | IRAM `0xFFFFECE4`–`0xFFFFEE7C` |
| **RX Handler Callbacks** | `0x00116E28` | 93 (`uint32_t` LE) | Indication handlers (`0x00023ED2`–`0x0002620C`) |
| **RX Timeout Reloads** | `0x00117140` / `0x00117180` | 26 (`u8`) / 67 (`u16`) | Timeout ticks for Channel 0 (`case 5`) and Channel 1 (`case 9`) |

---

## 2. Complete ICM2 Transmit (`TX`) Matrix (All 34 Handles)

### 2.1 Channel 0: P-Bus (`500 kbps`) — 23 TX Handles

Only **one** P-Bus TX handle (`0x740`) is an application message; the remaining 22 handles are strictly GMLAN diagnostic responses.

| Handle | CAN ID | DLC | Period | Min Delay | Buffer | Purpose |
|---|---|---|---|---|---|---|
| `0x00` | **`0x740`** | 6 | 3000 ms | 100 ms | `0xFFFFEED8` | Dual-bus menu/aux status broadcast (mirrored on I-Bus `H[0x17]`) |
| `0x01`–`0x0A` | `0x65A`–`0x651` | 8 | Event | — | `0xFFFFEED0` | MOST-to-P-Bus USDT diagnostic responses (to `0x25A`–`0x251`) |
| `0x0B` | `0x647` | 8 | Event | — | `0xFFFFEED0` | ICM2 P-Bus USDT diagnostic response (to `0x247`) |
| `0x0C`–`0x15` | `0x55A`–`0x551` | 8 | Event | — | `0xFFFFEEC8` | MOST-to-P-Bus UUDT diagnostic responses (DTC/DPID streaming) |
| `0x16` | `0x547` | 8 | Event | — | `0xFFFFEEC8` | ICM2 P-Bus UUDT diagnostic response |

### 2.2 Channel 1: I-Bus (`33.333 kbps` SWCAN) — 11 TX Handles

| Handle | CAN ID | DLC | Period | Min Delay | Buffer | Purpose |
|---|---|---|---|---|---|---|
| `0x17` | **`0x740`** | 6 | 3000 ms | 100 ms | `0xFFFFEEC0` | Dual-bus menu/aux status broadcast (mirrors P-Bus `0x740`) |
| `0x18` | **`0x670`** | 8 | Event | 100 ms | `0xFFFFEEB8` | **Master Clock & Date Write Command** (ICM2 to BCM) |
| `0x19` | `0x647` | 8 | Event | — | `0xFFFFEEB0` | ICM2 I-Bus USDT diagnostic response (to `0x247`) |
| `0x1A` | **`0x627`** | 8 | 3000 ms (NM) | — | `0x00213098` | **GMLAN Virtual Network Management (`VNMF`)** — Node `0x07` |
| `0x1B` | `0x547` | 8 | Event | — | `0xFFFFEEA8` | ICM2 I-Bus UUDT diagnostic response |
| `0x1C` | **`0x460`** | 5 | 1000 ms + event | 100 ms | `0xFFFFEEA0` | **Illumination, Dimmer, Ambient Light & Night Panel** |
| `0x1D` | **`0x310`** | 8 | 3000 ms + event | 100 ms | `0xFFFFEE98` | **ESP Button, Service Reset & Vehicle Customizations** |
| `0x1E` | **`0x200`** | 5 | Event | 200 ms | `0xFFFFEE90` | Auxiliary status/command frame |
| `0x1F` | **`0x135`** | 1 | 100 ms | 50 ms | `0xFFFFEE8C` | Fast variant switch status (`0x00` on standard sedans) |
| `0x20` | **`0x100`** | 0 | Event | — | `NULL` | **SWCAN High-Voltage Wake-Up (`HVWU`)** empty frame |
| `0x21` | **`0x045`** | 8 | Event | 50 ms | `0xFFFFEE84` | **Infotainment Security / Marriage Response** to CIM `0x040` |

---

## 3. Complete ICM2 Receive (`RX`) Matrix (All 93 Handles)

### 3.1 Channel 0: P-Bus (`500 kbps`) — 26 RX Handles

| Idx | CAN ID | DLC | IRAM Buffer | Timeout | Handler | Decoded Role / Usage |
|---|---|---|---|---|---|---|
| `00` | `0x742` | 8 | `0xFFFFEE7C` | Event | `0x023ED2` | 8-byte data/transport RX (`0x0244AA`) |
| `01` | `0x741` | 8 | `0xFFFFEE74` | Event | `0x023F28` | 8-byte data/transport RX (`0x02450A`) |
| `02` | `0x518` | 2 | `0xFFFFEE70` | 2500 ms | `0x023F7E` | Reads `b1` (`0x024572`) |
| `03` | `0x510` | 2 | `0xFFFFEE6C` | 2500 ms | `0x023FC4` | Reads `b1` (`0x0245A4`) |
| `04` | `0x380` | 8 | `0xFFFFEE64` | 250 ms | `0x02400A` | Reads `b7[4]` (`(b7 & 0x1F) >> 4`, `0x0245D6`) |
| `05` | `0x320` | 6 | `0xFFFFEE5C` | 250 ms | `0x024050` | Reads `b5[7:2]` (`0x02460A`); `b3[0]` = SID warning (`case 0x25`) |
| `06` | `0x301` | 1 | `0xFFFFEE58` | 250 ms | `0x0240C2` | `b0[3]` = SID warning (`case 0x0A`) |
| `07` | `0x300` | 2 | `0xFFFFEE54` | 250 ms | `0x024118` | `b1[7]` = driving-state input (`case 0x28`, `0x024630`) |
| `08` | `0x2F0` | 3 | `0xFFFFEE50` | 250 ms | `0x02415E` | `b0[0]` & `b2[4]` = driving lockout; `b0[1]`, `b1[5]`, `b2[5]` = SID warnings (`cases 0x2E`–`0x30`) |
| `09` | `0x290` | 8 | `0xFFFFEE48` | 250 ms | `0x0241D0` | 4 × 14-bit ESP/chassis values (`((hi & 0x3F) << 8) \| lo`, valid = `hi[7]`) |
| `10` | `0x280` | 8 | `0xFFFFEE40` | 50 ms | `0x024242` | 4 × 15-bit wheel speeds (`((hi & 0x7F) << 8) \| lo`, valid = `hi[7]`) |
| `11`–`20` | `0x25A`–`0x251` | 0 | `NULL` | — | `0x022DB2` | Physical diagnostic requests bridged to MOST nodes (`case 0x11`) |
| `21` | `0x247` | 0 | `NULL` | — | `0x022DB2` | ICM2 physical diagnostic request (P-Bus) |
| `22` | `0x180` | 4 | `0xFFFFEE3C` | 30 ms | `0x0242A4` | 16-bit BE `(b2 << 8) \| b3`, valid = `b0[6]` (`0x02487E`) |
| `23` | `0x120` | 3 | `0xFFFFEE38` | 30 ms | `0x0242EA` | 12-bit `(b1 << 4) \| (b2 >> 4)`, valid = `b0[7]` (`0x0248C0`) |
| `24` | `0x110` | 4 | `0xFFFFEE34` | 30 ms | `0x024330` | 16-bit BE `(b1 << 8) \| b2`, valid = `b0[7]`; `b3 > 204` = driving lockout (`case 0x28`) |
| `25` | `0x101` | 8 | `NULL` | — | `0x023CB4` | Functional diagnostic broadcast (P-Bus) |

### 3.2 Channel 1: I-Bus (`33.333 kbps` SWCAN) — 67 RX Handles

| Idx | CAN ID | DLC | IRAM Buffer | Timeout | Handler | Decoded Role / Usage |
|---|---|---|---|---|---|---|
| `00`–`03` | `0x75B`, `0x74E`, `0x745`, `0x741` | 8 | `0xFFFFEE2C`–`0xFFFFEE14` | — | `0x024A24`–`0x024B26` | Multi-frame / extended data RX |
| `04`–`05` | **`0x700`**, **`0x690`** | 8 | `0xFFFFEE0C`, `0xFFFFEE04` | — | `0x024B6C`, `0x024BB2` | **ASCII VIN:** `0x690` = chars 2–9, `0x700` = chars 10–17 |
| `06` | `0x680` | 8 | `0xFFFFEDFC` | — | `0x024BF8` | Extended vehicle/configuration frame |
| `07`–`25` | **`0x582`**–**`0x570`** | 1 | `0xFFFFEDF8`–`0xFFFFEDB0` | — | `0x024C76`–`0x025282` | **19 Node-Alive Monitors (`case 0x57`):** Healthy = `(byte >> 5) == 1` (`0x20`) |
| `26` | `0x535` | 3 | `0xFFFFEDAC` | 2500 ms | `0x0252D8` | Fuel level / warning inputs |
| `27` | `0x532` | 3 | `0xFFFFEDA8` | 2500 ms | `0x02532E` | `b0[4]` & `b0[3]` = SID warnings (`cases 0x3F`, `0x40`) |
| `28` | **`0x530`** | 7 | `0xFFFFEDA0` | 2500 ms | `0x0253A8` | **TPMS 4-Corner Status (`cases 0x37`–`0x3E`):** 4 × 3-bit corner statuses in `b0`/`b1` (`2` = Low, `3` = Flat) |
| `29` | **`0x520`** | 6 | `0xFFFFED98` | 2500 ms | `0x025412` | **BCM Master Clock:** `b0`=Yr(`+2000`), `b1`=Mo, `b2`=Day, `b3`=Hr, `b4`=Min, `b5[6:0]`=Sec, `b5[7]`=Invalid |
| `30` | **`0x500`** | 3 | `0xFFFFED94` | 7500 ms | `0x025458` | `b0[1]` = SPA / external audio mute request (`case 0x20`) |
| `31` | **`0x490`** | 2 | `0xFFFFED90` | 7500 ms | `0x0254CA` | **5 Door / Trunk / Hood Ajar Bits (`case 0x1E`):** FL/FR mirrored by `0x210` LHD/RHD bit |
| `32` | `0x481` | 1 | `0xFFFFED8C` | 7500 ms | `0x02552E` | Security / anti-theft status |
| `33` | **`0x480`** | 1 | `0xFFFFED88` | 7500 ms | `0x025574` | `b0[0]` = Immobilizer / key-not-accepted warning (`case 0x51`) |
| `34` | `0x470` | 1 | `0xFFFFED84` | 7500 ms | `0x0255E6` | Body status (`0x00` idle in live log) |
| `35` | `0x450` | 5 | `0xFFFFED7C` | 2500 ms | `0x02562C` | Odometer / trip data (consumed by `case 0x2a` service interval) |
| `36` | `0x445` | 4 | `0xFFFFED78` | 2500 ms | `0x025682` | Ambient outside temperature |
| `37` | **`0x440`** | 3 | `0xFFFFED74` | 7500 ms | `0x0256D8` | 13 body/alarm/lighting warning bits across `b0`–`b2` (`cases 0x10`–`0x19`, `0x1B`, `0x1D`, `0x52`) |
| `38` | `0x430` | 1 | `0xFFFFED70` | 3000 ms | `0x025762` | `b0[3]` = powertrain-gated warning (`case 9`) |
| `39` | `0x400` | 3 | `0xFFFFED6C` | 2500 ms | `0x0257B8` | Climate / ACC status |
| `40` | `0x390` | 4 | `0xFFFFED68` | 7500 ms | `0x02580E` | `b0[1]` = ignition-gated warning (`case 0x28`) |
| `41` | **`0x380`** | 6 | `0xFFFFED60` | 7500 ms | `0x025880` | `b0[5]` (`0x20`) = **Brake switch active**; `b1`–`b3` = bulb/body warnings (`cases 0, 3, 4, 0x27, 0x49, 0x4B, 0x4D`–`0x4F`) |
| `42` | **`0x370`** | 3 | `0xFFFFED5C` | 7500 ms | `0x025910` | `b1[7]` (`0x80`) = **Parking/Headlights ON** (dimmer gate); `b0[3]`, `b1[2:0]`, `b2[7:5]` = reverse/fog/bulb-out warnings |
| `43` | `0x350` | 3 | `0xFFFFED58` | 7500 ms | `0x02599A` | `b2[5]` = warning flag (`default` branch in `FUN_ram_001b2044`) |
| `44` | `0x340` | 3 | `0xFFFFED54` | 7500 ms | `0x025A0C` | `b2[5]` = warning flag |
| `45` | `0x330` | 2 | `0xFFFFED50` | 7500 ms | `0x025A62` | `b0[1]` = warning flag |
| `46` | `0x320` | 6 | `0xFFFFED48` | 7500 ms | `0x025AD4` | BCM lock/door status; `b5[6]` = warning flag |
| `47` | `0x300` | 2 | `0xFFFFED44` | 2500 ms | `0x025B2A` | Light switch state (`00 10` / `00 20` / `00 00`); `b1[3]` = warning (`case 0x2C`) |
| `48` | **`0x290`** | 5 | `0xFFFFED3C` | 2500 ms | `0x025B80` | **Turn-Signal Stalk:** `b4 & 0x40` = Left, `b4 & 0x80` = Right; feeds `case 0x28` |
| `49` | **`0x247`** | 0 | `NULL` | — | `0x02367A` | **ICM2 Physical Diagnostic Request (I-Bus)** — Tech 2 / SPS entry point |
| `50` | `0x230` | 1 | `0xFFFFED38` | 7500 ms | `0x025BD6` | `b0[7]` = warning (`case 0x21`); `b0[6:4]` = gear/shift display (`case 0x20`) |
| `51` | `0x220` | 8 | `0xFFFFED30` | 7500 ms | `0x025C48` | Steering-wheel angle & status; `b0[1]`, `b0[3]` (`cases 0x20`, `0x53`) |
| `52` | **`0x211`** | 4 | `0xFFFFED2C` | — | `0x025CB6` | **Turn-Signal Audio Click Trigger (`case 0x0D`):** `b2 & 0xC0` (`0xA8` L / `0x54` R), `b3 >> 1` = ON duration in 10 ms ticks |
| `53` | **`0x210`** | 8 | `0xFFFFED24` | 7500 ms | `0x025D20` | **`b5[7]` = LHD/RHD flag**; **`b4[6:3] == 3`** = variant button mode (`case 0x26`); `b0`/`b1`/`b5`/`b7` = SID warnings |
| `54` | `0x190` | 1 | `0xFFFFED20` | 2500 ms | `0x025DA8` | `b0[7]` & `b0[6]` = warning (`case 7`) |
| `55` | `0x183` | 3 | `0xFFFFED1C` | — | `0x025DFE` | `b0[7:6] == 1` & `b0[5]` gates `b0[4:2]` warnings (`cases 0x34`–`0x36`) |
| `56` | `0x180` | 5 | `0xFFFFED14` | 2500 ms | `0x025E70` | Transmission / drivetrain status |
| `57` | `0x170` | 3 | `0xFFFFED10` | 7500 ms | `0x025EE2` | Coolant temp & service flags (`b0[0]`, `b0[1]`, `b0[2]`, `b0[3]`, `b2 == 0xFF` service ack) |
| `58` | `0x160` | 1 | `0xFFFFED0C` | 2500 ms | `0x025F54` | `b0[0]` & `b0[4]` = warning (`case 0x0C`) |
| `59` | `0x140` | 5 | `0xFFFFED04` | 2500 ms | `0x025FAA` | Ignition / crank status |
| `60` | **`0x108`** | 6 | `0xFFFFECFC` | 2500 ms | `0x025FF0` | **Powertrain Gate:** `b0[0]` = engine/powertrain active; `b0[2:1]` (`1`/`2`) gates oil/coolant alerts |
| `61` | `0x101` | 0 | `NULL` | — | `0x023D62` | Functional diagnostic broadcast (I-Bus) |
| `62` | **`0x091`** | 4 | `0xFFFFECF8` | 2500 ms | `0x026062` | `b1[7]` (`0x80`) = **Brake switch active**; `b0[3:2]` (`1`/`2`) & `b1[4,1,0]` & `b3[7:5,1]` = warnings |
| `63` | **`0x090`** | 1 | `0xFFFFECF4` | 2500 ms | `0x0260E2` | ISM status; `b0[6]` = warning after 100-tick ignition settle (`case 0x44`) |
| `64` | `0x070` | 2 | `0xFFFFECF0` | 2500 ms | `0x026144` | `b0[7]` & `b0[5]` = warning (`case 0x2D`) |
| `65` | **`0x060`** | 3 | `0xFFFFECEC` | 2500 ms | `0x02619A` | **Master Ignition & Battery:** `b0:b1` = `0000` Off, `4000` Key-In, `0020` Lock/Acc, `0060` On, `00A0` Run; `b2` = battery voltage |
| `66` | **`0x040`** | 8 | `0xFFFFECE4` | — | `0x02620C` | **CIM Security / Marriage Challenge** (answered on `0x045`) |

---

## 4. Bit-Level Specification of ICM2 Application TX Frames

### 4.1 `0x460` — Illumination, Dimmer & Night Panel (I-Bus, `DLC=5`)

* **Schedule:** Every **1000 ms** (`100` ticks) plus immediate transmission (`FUN_ram_00022b1e(0x1c)`, min delay `100 ms`) whenever a field changes.
* **Firmware Sources:** `case 0x15` (`FUN_ram_0000c5fc`), `FUN_ram_00039ec6`, `FUN_ram_00026718`, `FUN_ram_00026754`.

| Byte | Bits | Signal | Encoding & Firmware Behavior |
|---|---|---|---|
| **0** | `7` (`0x80`) | `AmbientInvalid` | `0` = valid (`b3` ambient sensor healthy), `1` = sensor fault/invalid |
| **0** | `6` (`0x40`) | `NightPanelActive` | `0` = normal illumination, `1` = **Night Panel ON** (also mirrored to MOST `0x0020FDFC`) |
| **0** | `5:0` | Reserved | `0` |
| **1** | `7:0` | `ClusterBrightness` | `0x00`–`0xFF` (`0`–`100%`) instrument cluster backlighting (`0x00211C1E`). Forced to `0x00` when exterior lights (`0x370` `b1[7]`) are OFF |
| **2** | `7:0` | `SwitchBrightness` | `0x00`–`0xFF` (`0`–`100%`) interior switch backlighting (`0x00211C1F`). Tracks `b1` at night; in Night Panel scales via $\min\!\left(255,\; \lfloor (b_1 \cdot K_{\text{scale}}) / 255 \rfloor + K_{\text{offset}}\right)$; `0x00` when lights OFF. Mirrored to MOST as $\lfloor (b_2 \cdot 100)/255 \rfloor$ |
| **3** | `7:0` | `AmbientLightLevel` | `0x00`–`0xFF` filtered dash phototransistor reading (`0x00211BF0`) |
| **4** | `7:0` | `DisplayBrightness` | `0x00`–`0xFF` LCD / SID-HPD brightness (`0x00211C1D`). Computed as $\max(\text{LUT}(\text{rheostat}), \text{LUT}(\text{ambient}))$ at night or $\text{LUT}(\text{ambient})$ in daytime. On-change TX uses a hysteresis threshold (`0xFFFFD056`) except when dropping to `0x00`. Forwarded to SID-HPD (`FUN_ram_00039694`) and MOST |

* **Example (Full Brightness, Night Panel OFF):** `00 FF FF 03 FC`
* **Example (Dimmed, Night Panel ON):** `40 40 20 03 40`

### 4.2 `0x310` — ESP Button, Service Reset & Vehicle Customizations (I-Bus, `DLC=8`)

* **Schedule:** Every **3000 ms** (`300` ticks) plus immediate transmission (`FUN_ram_00022b1e(0x1d)`, min delay `100 ms`) on button edge or menu change.
* **Firmware Sources:** `case 0x26`, `case 0x2a`, `0x000267D6`, `0x000268DC`, `0x0003D24E`, `0x001A1CE4`, `0x001A2CDA`.

| Byte | Bits | Signal | Encoding & Firmware Behavior |
|---|---|---|---|
| **0** | `7` (`0x80`) | `AuxToggleInvalid` | Validity flag for `b5[5]` (`0` = valid) |
| **0** | `6` (`0x40`) | `AuxFlagInvalid` | Validity flag for `b5[4]` (`0` = valid) |
| **0** | `5:4` (`0x30`) | `UnitConfig` | NVM `0xFFFFCCD1[5:4]`: `1` (`0x10`) or `2` (`0x20`) — display/climate unit system |
| **0** | `3` (`0x08`) | `CustomOpt_0` | NVM `0xFFFFCCD1[0]`: `0` / `1` |
| **0** | `2:1` (`0x06`) | `CustomOpt_1` | NVM `0xFFFFCCD2[4]`: `0b00` or `0b11` |
| **0** | `0` (`0x01`) | `ServiceResetReq` | Set to `1` by `case 0x2a` to request service reset; cleared to `0` once acknowledged (`0x108` online & `0x170` `b2 == 0xFF`) |
| **1** | `5` (`0x20`) | `CustomOpt_2` | Speed-warning / alarm option (`0x001A5088`) |
| **1** | `4` (`0x10`) | `CustomOpt_3` | NVM `0xFFFFCCD7[4]`: `0` / `1` (default `0`) |
| **1** | `2` (`0x04`) | `CustomOpt_4` | NVM `0xFFFFCCD3[4]`: `0` / `1` |
| **1** | `0` (`0x01`) | **`EspOffButton`** | Live momentary state of dash **ESP/TCS OFF** switch (`hw btn 0x1E`): `1` = pressed, `0` = released |
| **2** | `7:0` | Reserved | `0x00` |
| **3** | `7:6` (`0xC0`) | `CustomOpt_5` | NVM `0xFFFFCCD4[5:4]`: `0` or `1` (factory default `1` -> `0x40`) |
| **3** | `4:2` (`0x1C`) | `CustomOpt_6` | NVM `0xFFFFCCD5[2:0]`: `0`, `1`, or `4` (default `0`) |
| **3** | `1:0` (`0x03`) | `CustomOpt_7` | NVM `0xFFFFCCD5[5:4]`: `1` or `2` (factory default `2` -> `0x02`) |
| **4** | `6` (`0x40`) | `CustomOpt_8` | NVM `0xFFFFCCD6[4]`: `0` or `1` (factory default `1` -> `0x40`) |
| **4** | `5` (`0x20`) | `CustomOpt_9` | NVM `0xFFFFCCD6[0]`: `0` or `1` (default `0`) |
| **4** | `4:2` (`0x1C`) | `CustomOpt_10` | NVM `0xFFFFCCD8[6:4]`: `2`, `3`, or `4` |
| **5** | `5` (`0x20`) | `AuxBtnToggle` | Latched toggle driven by `hw btn 0x1F` (`case 0x26`, when `0x210` `b4[6:3] != 3` and ignition ON); auto-clears when ignition turns OFF |
| **5** | `4` (`0x10`) | `AuxFlag` | Paired with `b0[6]` validity bit (`0x02679A`) |
| **5** | `3:2` (`0x0C`) | `AuxMode2Bit` | 2-bit mode request (`0`–`3`, `0x0003D24E`), holds VN `0x0B` awake for 6 s on change |
| **6** | `7:4` (`0xF0`) | `DoorLockMask` | 3-bit XOR customization mask (LUT `0x157788`/`0x157790`, default `0x00`) |
| **7** | `7:4` (`0xF0`) | `AuxStatusFlags` | Two value/validity pairs: `b7[7]/b7[6]` and `b7[5]/b7[4]` |

* **Factory-Default Idle Payload (`0xC2A00B8` reset defaults):** `00 00 00 42 40 00 00 00`

### 4.3 `0x670` — Master Clock & Date Write Command (I-Bus, `DLC=8`)

* **Schedule:** Event-driven (`FUN_ram_00022b1e(0x18)`, min delay `100 ms`).
* **Firmware Sources:** `FUN_ram_001a79bc`, `FUN_ram_000266d8`.

| Byte | Bits | Field | Encoding / Range |
|---|---|---|---|
| **0** | `7:5` | `CommandMode` | `(cmd & 0x07) << 5` (e.g., `1` = set clock/date) |
| **0** | `4:0` | `ParamLo` | `0`–`31` (`0x00` for standard set) |
| **1** | `7:3` | `ParamB1` | 5-bit parameter (`0x00` for standard set) |
| **2** | `7:0` | **`Year`** | Years since 2000 (e.g., `2026` -> `0x1A`) |
| **3** | `7:4` | **`Month`** | `(month & 0x0F) << 4` (`1`–`12`, e.g., December = `0xC0`) |
| **4** | `7:3` | **`Day`** | `(day & 0x1F) << 3` (`1`–`31`) |
| **5** | `7:3` | **`Hour`** | `(hour & 0x1F) << 3` (`0`–`23`) |
| **6** | `7:2` | **`Minute`** | `(minute & 0x3F) << 2` (`0`–`59`) |
| **7** | `7:2` | **`Second`** | `(second & 0x3F) << 2` (`0`–`59`) |
| **7** | `1` (`0x02`) | `InvalidFlag` | `0` = valid, `1` = invalid |

### 4.4 `0x627` — GMLAN Virtual Network Management (`VNMF`, I-Bus, `DLC=8`)

* **Schedule:** Sent immediately on VN activation (`b0 = 0x01`), then every **3000 ms** (`b0 = 0x00`) while active. Halted when entering sleep so the bus times out after **8000 ms** (`800` ticks).
* **Firmware Sources:** `FUN_ram_00020d4e`, `FUN_ram_00020c48`, `FUN_ram_000210b4`, `case 10`.

| Byte | Value | Meaning |
|---|---|---|
| **0** | `0x01` / `0x00` | `0x01` = Initial activation (`VNMF_Init`); `0x00` = Periodic keep-alive (`VNMF_Cont`) |
| **1** | Bitmask (VN `0`–`7`) | Active Virtual Networks requested by ICM2 (Node `0x07`) |
| **2** | Bitmask (VN `8`–`11`) | Upper Virtual Network bits |
| **3:7** | `0x00 00 00 00 00` | Zero-padded |

### 4.5 Secondary & Event-Driven TX Frames

* **`0x740` (P-Bus & I-Bus, `DLC=6`, 3000 ms + event):** Dual-bus menu/aux frame (`0x0019B95E`, `0x0019BCEA`). Idle payload is `00 00 00 00 00 00`.
* **`0x135` (I-Bus, `DLC=1`, 100 ms):** Active only on `0x210` `b4[6:3] == 3` variants (`b0[6]` = `hw btn 0x1F`, `b0[5]` = `hw btn 0x20`). Idle payload is `0x00`.
* **`0x200` (I-Bus, `DLC=5`, Event):** `b1[5:4]` carries a 2-bit status (`0x0003D430`); `b2`–`b3` written via `0x00026968`.
* **`0x100` (I-Bus, `DLC=0`, Event):** Empty SWCAN High-Voltage Wake-Up (`HVWU`) frame used to wake a sleeping I-Bus.
* **`0x045` (I-Bus, `DLC=8`, Event):** Infotainment security/marriage response to CIM `0x040` (written via `0x026998`–`0x026A02`).

---

## 5. ICM2 Behavioral Matrix: Input Handling & Bus Responses

This section documents how a real ICM2 processes incoming I-Bus and P-Bus frames and what responses it produces on CAN, SID-HPD, and MOST.

### 5.1 Ignition, Power State & Bus Sleep Lifecycle

1. **Input (`0x060`, `0x100`, `0x62x`):**
   * CIM broadcasts `0x060` (`b0:b1`: `00 00` Off $\rightarrow$ `40 00` Key-In $\rightarrow$ `00 20` Lock/Acc $\rightarrow$ `00 60` On $\rightarrow$ `00 A0` Run/Crank).
   * `case 0x21` maps `0x060` into internal power state `DAT_ram_ffffe100` (`0` = Off, `1` = Acc, `2` = On, `3` = Crank) and updates MOST power/audio timers (`DAT_ram_ffffe0fe`, `DAT_ram_ffffe102`).
2. **Response:**
   * When waking I-Bus from sleep, ICM2 asserts HVWU and sends empty **`0x100`**, followed by **`0x627`** (`01 <vn_lo> <vn_hi> 00 00 00 00 00`), then switches to `00 ...` every **3000 ms**.
   * When `0x060` returns to `00 00` and all active Virtual Networks clear, ICM2 stops transmitting `0x627`, `0x460`, `0x310`, and `0x135`. After **8000 ms** of bus inactivity (`_DAT_ram_0021308c = 800`), `case 10` transitions Channel 1 to sleep (`FUN_ram_00020924(1)`).

### 5.2 Interior Dimming, Ambient Light & Night Panel

1. **Input (`0x370` + local sensors/buttons):**
   * ICM2 monitors I-Bus **`0x370` `b1[7]` (`0x80`)** to know whether parking/headlights are ON.
   * `case 0x15` reads the dash ambient light sensor (`0x00211BF0`), rheostat (`0x00211BEF`), and Night Panel toggle (`0x00211BF1` / `0x00211C22`).
2. **Response:**
   * **Lights OFF (`0x370` `b1[7] == 0`):** Forces `ClusterBrightness` (`b1`) and `SwitchBrightness` (`b2`) to `0x00`, while keeping `DisplayBrightness` (`b4`) driven by the daytime ambient lookup table.
   * **Lights ON (`0x370` `b1[7] == 1`):** Computes all three brightness levels (applying Night Panel scaling when active) and transmits **`0x460`** every **1000 ms** plus immediately on any change exceeding hysteresis.
   * **Downstream Targets:** MIU and interior switch modules read `0x460` directly; ICM2 also sends `b4` to SID-HPD (`FUN_ram_00039694`) and mirrors Night Panel / switch / LCD percentages over MOST (`FUN_ram_00017570`).

### 5.3 Master Clock Display & Time Setting

1. **Input (`0x520` from BCM):**
   * **BCM** is the sole authoritative broadcaster of **`0x520`** (`1 Hz` clock ticks). When BCM loses battery power, it starts at `2000-01-01 00:00:01` with **`b5[7]` (`0x80`) set** to signal an unset clock.
   * ICM2 receives `0x520` (`RX_0x520_clock` sets 6 byte-valid flags `0x3F`), displays the time, and feeds the calendar date into the Service Interval state machine (`case 0x2a`).
2. **Response (`0x670` to BCM):**
   * ICM2 **never** transmits `0x520`. When the user changes the clock/date, ICM2 calls `FUN_ram_001a79bc` to transmit a single **`0x670`** frame containing the packed new date/time. BCM updates its internal RTC, clears `b5[7]`, and broadcasts the updated time on `0x520`.

### 5.4 Dash Buttons, ESP/TCS OFF, & Vehicle Customizations

1. **Input (Local button matrix + `0x210` + `0x108`/`0x170`):**
   * `case 0x14` debounces the 4×7 front button matrix (`0xFFFFF014`/`0xFFFFF016`), 9-step steering-wheel resistor ladder (`0xFFFFE0D0`), and 3 rotary encoders (`0xFFFFF000`).
   * `case 0x26` checks `0x210` `b4[6:3]` to determine variant switch behavior.
2. **Response (`0x310` & `0x135`):**
   * Pressing the **ESP OFF** button (`hw btn 0x1E`) immediately updates **`0x310` `b1[0]`** and triggers `FUN_ram_00022b1e(0x1d)`.
   * Changing any customization option in the ICM2 menu (units, door locking, rain sensor, park assist, alarm, etc.) writes NVM (`0xFFFFCCD0`–`0xFFFFCCD8`), updates the corresponding bitfields in **`0x310`**, and transmits immediately.
   * Requesting a service reset sets **`0x310` `b0[0] = 1`** until `0x108` is active and `0x170` `b2 == 0xFF` acknowledges completion, at which point ICM2 clears `b0[0]` and retransmits `0x310`.
   * On `0x210` `b4[6:3] == 3` variants, switches `0x1F`/`0x20` are emitted on **`0x135`** (`b0[6]`/`b0[5]`) at 100 ms instead of toggling `0x310` `b5[5]`.

### 5.5 Turn-Signal Click & Audible Chime Handling

1. **Input (`0x211` & `0x500`):**
   * When the driver activates a turn signal (stalk `0x290` `b4 & 0x40` Left / `0x80` Right), CIM/BCM drives the flashers and transmits **`0x211`** (`b2 = 0xA8` Left, `0x54` Right, `0x00` Off; `b3` = blink half-period).
   * `0x500` `b0[1]` requests audio mute for Park Assist (SPA) or external chimes.
2. **Response (MOST Audio):**
   * `case 0x0D` triggers **Click ON** (`FUN_ram_0016cfac(5, 10)`) whenever `0x211` `b2 & 0xC0` is non-zero, loads `DAT_ram_00214312 = b3 >> 1` (e.g., `0x43 >> 1 = 33` ticks = `330 ms`), and fires **Click OFF** (`FUN_ram_0016cfac(6, 10)`) when the countdown hits zero.
   * No CAN frame is sent back in response to `0x211`; the output is purely audio over MOST (or synthesized locally if MOST is removed).

### 5.6 SID Warning Evaluation, Door Display & Node-Alive Supervision

1. **Input (P-Bus `0x2F0`/`0x301`/`0x320` + I-Bus body/chassis/powertrain IDs):**
   * `FUN_ram_001b2044` implements a 92-case (`0x00`–`0x5B`) warning evaluator gated by ignition/bus-valid masks (`0x0021313C`, `0x00213226`) and engine running (`0x108` `b0[0]`).
   * **`0x490` (Doors/Trunk/Hood):** Five ajar flags are unpacked into `DAT_ram_00211c24`; **`0x210` `b5[7]`** (LHD/RHD) swaps front-left and front-right door indicators.
   * **`0x530` (TPMS):** Evaluates 4 × 3-bit corner statuses (`2` = Low Pressure, `3` = Flat/Fault).
   * **`0x570`–`0x582` (19 Node-Alive Frames):** `case 0x57` verifies that every reporting node sends `(byte >> 5) == 1` (`0x20`). Any non-`0x20` status raises a system fault warning.
   * **`0x110`/`0x2F0`/`0x300`/`0x290`:** `case 0x28` evaluates speed, load (`0x110` `b3 > 0xCC`), and stalk activity to gate UI distraction lockouts.
2. **Response:**
   * Displays text/icon alerts on the local ICM2 LCD and over **SID-HPD**, and requests warning chimes over MOST.

### 5.7 CAN-to-MOST Diagnostic Gateway

1. **Input (`0x251`–`0x25A` & `0x101` on P-Bus):**
   * When a scan tool (Tech 2) sends physical GMLAN diagnostic requests to MOST nodes (`0x251`–`0x25A`) or functional broadcasts (`0x101`) on P-Bus, `case 0x11` extracts the payload.
2. **Response (`0x651`–`0x65A` & `0x551`–`0x55A` on P-Bus + MOST):**
   * Repackages the request into MOST `FBlock 0x06`, `FuncID 0x053` and sends it onto the optical ring.
   * If the segmented request exceeds 50 bytes (`0x32`), ICM2 automatically emits a UDS **Response Pending** frame (`7F <SID> 78`) on `0x600 | inst` to keep the diagnostic session alive while MOST transfers complete.
   * Replies returning from MOST are routed back to P-Bus on `0x651`–`0x65A` (USDT) or `0x551`–`0x55A` (UUDT).

### 5.8 Infotainment Security & Marriage Handshake (`0x040` $\rightarrow$ `0x045`)

1. **Input (`0x040`, `0x690`, `0x700` on I-Bus):**
   * During key insertion/unlock (`0x060` transition with `0x621` `01 00 80 ...`), CIM broadcasts an 8-byte security/marriage challenge on **`0x040`** (e.g., `00 4B 86 0A 1E 8B 00 00` followed by `00 40 86 0A 42 80 00 00`), and broadcasts the vehicle's ASCII VIN on **`0x690`** and **`0x700`**.
2. **Response (`0x045` on I-Bus):**
   * Paired body/infotainment modules immediately reply on their assigned slots (`0x041`, `0x043`, `0x044` sending `01 <mask> 7A 55 00 00 00 00` in live captures).
   * ICM2 responds on **`0x045`** (`H[0x21]`, `DLC=8`, buffer `0xFFFFEE84`, writers `0x026998`–`0x026A02`) after validating its stored marriage state in NVM.

---

## 6. Open-Source ICM2 Replacement: Keeping the Car Happy & Marriage / Unmarriage Guide

This section defines everything a clean-room open-source ICM2 implementation must do on **I-Bus** and **P-Bus** to operate seamlessly as a drop-in replacement without triggering bus faults, dashboard errors, or battery drain.

### 6.1 Minimum Bus Contract to Keep the Vehicle Happy

#### I-Bus (`33.333 kbps` SWCAN — Primary Requirements)

| Priority | CAN ID | Period / Trigger | Required Behavior |
|---|---|---|---|
| **Must Implement** | **`0x460`** (`DLC=5`) | 1000 ms + on-change (min 100 ms) | Broadcast cluster (`b1`), switch (`b2`), ambient (`b3`), LCD (`b4`), and Night Panel (`b0[6]`). Gate `b1`/`b2` to `0x00` when `0x370` `b1[7] == 0` so cluster and interior buttons dim/illuminate naturally with the headlight switch. |
| **Must Implement** | **`0x310`** (`DLC=8`) | 3000 ms + on-change (min 100 ms) | Broadcast factory defaults (`00 00 00 42 40 00 00 00`) or stored user customizations. Assert `b1[0] = 1` while ESP OFF is pressed and `b0[0] = 1` during a service-interval reset request. |
| **Must Implement** | **`0x627`** (`DLC=8`) | 3000 ms while active | Send `01 00 00 00 00 00 00 00` on wake, then `00 00 00 00 00 00 00 00` every 3 s while `0x060 != 00 00`. **Must stop transmitting when ignition is OFF** so the bus sleeps after 8 s (prevents parasitic battery draw). |
| **Recommended** | **`0x670`** (`DLC=8`) | Event (on clock set or unset BCM) | Monitor `0x520`. If `b5[7]` (`0x80`) is set or the user adjusts time, transmit one `0x670` frame to set BCM's RTC. **Never transmit `0x520` directly** (causes arbitration/data collisions with BCM). |
| **Recommended** | **`0x211`** (RX only) | Event | Listen to `0x211` `b2 & 0xC0` and `b3 >> 1`. If the factory MOST audio chain is removed, synthesize the turn-signal click ON/OFF locally using `b3 >> 1` ticks so blinkers remain audible. |
| **Optional** | **`0x740`** (`DLC=6`) | 3000 ms | Idle `00 00 00 00 00 00`. |
| **Optional** | **`0x135`** (`DLC=1`) | 100 ms | Send `0x00` (only actively consumed on `0x210` `b4[6:3] == 3` variants). |
| **Optional** | **`0x100`** (`DLC=0`) | Event (HVWU) | Transmit using SWCAN High-Voltage Wake-Up mode only when the replacement node needs to wake a sleeping bus on its own. |

#### P-Bus (`500 kbps` High-Speed CAN — Powertrain Safety)

* **Engine & Drivetrain Safety:** No powertrain ECU (ECM/Trionic 8, TCM, ABS/ESP) depends on ICM2 transmit frames to start or drive the vehicle.
* **Recommended Mode:** Keep P-Bus **listen-only** (passive RX for wheel speeds `0x280`, ESP `0x290`, load `0x110`, and warnings `0x2F0`/`0x301`/`0x320`) unless implementing `0x740` or full Tech 2 P-Bus diagnostic responses (`0x647`/`0x547`).

#### Removing vs. Retaining the MOST Optical Ring

* **Removing MOST:** Unplugging the factory ICM2 breaks the optical ring, disabling EHU, AMP1/AMP2, CD/CDC, and factory speaker chimes. An open-source replacement without MOST must provide its own audio amplifier/head unit and synthesize turn-signal ticks (from `0x211`) and warning chimes (from `0x490`, `0x440`, `0x090`, etc.) locally.
* **No Missing-ICM Drivetrain Lockout:** With ICM2 removed, CIM/BCM may store non-critical infotainment communication DTCs (e.g., lost communication with ICM), which do not illuminate the Check Engine Light or affect drivability. Implementing `0x627`, `0x460`, `0x310`, `0x045`, and `0x647`/`0x547` eliminates even those diagnostic codes.

### 6.2 Marrying (`Add`) & Unmarrying (`Remove`) Protocol Architecture

On the 2003–2006 Saab 9-3, **ICM2 marriage** is a two-part system involving **runtime bus verification** (`0x040` $\leftrightarrow$ `0x045`) and **Tech 2 GMLAN diagnostic provisioning** (`0x247` $\leftrightarrow$ `0x647`/`0x547`).

#### Part A: Runtime Verification (`0x040` $\rightarrow$ `0x045`)

1. On key insertion and wake-up, CIM broadcasts the vehicle VIN (`0x690` + `0x700`) and transmits an 8-byte challenge/status frame on **`0x040`**.
2. ICM2 verifies the challenge against its married security/VIN state stored in non-volatile memory (`0xFFFFCCxx`–`0xFFFFD0xx`) and responds on **`0x045`** (`H[0x21]`, `DLC=8`, buffer `0xFFFFEE84`).
3. If the stored VIN/security state does not match CIM (an unmarried or donor ICM2), ICM2 suppresses normal infotainment operation and logs a security/theft-deterrent mismatch DTC.

#### Part B: Tech 2 `Add` (Marry) & `Remove` (Unmarry) Workflow

Every GlobalTIS SPS post-programming instruction for ICM2 requires running **Tech 2 $\rightarrow$ All $\rightarrow$ Add/Remove $\rightarrow$ ICM $\rightarrow$ Add** (or **Remove** before moving a unit to another car). On the CAN bus, this procedure runs over standard **GMLAN (ISO 15765-2 / GMW3110)** diagnostics using physical request **`0x247`**, USDT response **`0x647`**, and UUDT response **`0x547`** (on both P-Bus and I-Bus):

1. **Session & Tester Present:** Tech 2 enters extended/programming diagnostic mode (`0x10`), suppresses normal traffic if needed (`0x28`), and maintains the session with `0x3E` (functional `0x101` or physical `0x247`).
2. **Security Access (`0x27`):** Tech 2 requests a security seed (`0x27 01` or `0x27 03`), computes the Saab/GM key algorithm, and unlocks ICM2 (`0x27 02 <key>`).
3. **Marry (`Add`) Sequence:**
   * Tech 2 reads/verifies CIM's VIN and vehicle security code, then writes the vehicle VIN, variant/market configuration, and theft-deterrent marriage parameters into ICM2 via GMLAN **WriteDataByIdentifier (`0x3B`)** and/or **DeviceControl (`0xAE`)** commands.
   * ICM2 persists these fields to non-volatile memory via its EEPROM manager (`case 0x29`, `FUN_ram_0003c14a`) and begins answering CIM's `0x040` challenges validly on **`0x045`**.
   * Tech 2 simultaneously registers ICM as present/married in CIM's module configuration list.
4. **Unmarry (`Remove` / Divorce) Sequence:**
   * Tech 2 authenticates via `0x27`, issues the divorce/reset identifier write or control routine to ICM2 (`0x247`), and removes ICM from CIM's authorized module list.
   * ICM2 clears its married VIN/security flags in NVM so it can be installed in another vehicle without triggering theft-lock.

#### Open-Source Completion Roadmap (Remaining Functions to Decompile)

All operational runtime TX/RX frames (`0x460`, `0x310`, `0x670`, `0x627`, `0x740`, `0x135`, `0x200`, `0x211`, `0x060`, `0x370`, `0x490`, `0x520`, `0x530`, `0x570`–`0x582`) are documented above. To publish a **100% Tech 2-compatible open-source ICM2** supporting native `Add` (Marry), `Remove` (Unmarry), and DTC reporting, decompile these three remaining firmware entry points in `icm2_flat_aligned_0x00000000.bin`:

| Target | Firmware Address(es) | What Extracting It Unlocks |
|---|---|---|
| **`0x045` Challenge/Response Builder** | `0x00026998`–`0x00026A02` (and callers reading `0xFFFFECE4`) | Exact byte/algorithm mapping from CIM `0x040` to ICM2 `0x045` |
| **GMLAN `0x247` UDS Service Dispatcher** | `0x0002367A`, `0x000283BA`, `0x00028A1C` (`case 0x10`) | Complete list of supported GMLAN SIDs (`0x1A` ReadDID, `0x27` Seed/Key algorithm, `0x3B` WriteDID, `0xAE` DeviceControl, `0xA9` ReadDTC) |
| **NVM Marriage & Customization Map** | `0x0003C14A` (`case 0x29`, blocks `0xFFFFCCxx`–`0xFFFFD0xx`) | Exact EEPROM block IDs storing VIN, marriage status, and default `0x310` customization bits |

### 6.3 Platform-Agnostic C99 Reference Frame Packers

Standard C99 (`<stdint.h>`, `<stdbool.h>`, `<string.h>`) reference encoders matching the exact bitfields verified in `vip_icm2.gbf`:

```c
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

/* I-Bus 0x460 (DLC = 5): Illumination, Dimmer, Ambient & Night Panel */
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

/* I-Bus 0x310 (DLC = 8): ESP Button, Service Reset & Factory Customizations */
static inline void icm2_pack_0x310(uint8_t out[8], bool esp_pressed,
                                   bool service_reset_req) {
  static const uint8_t defaults[8] = {
      0x00u, 0x00u, 0x00u, 0x42u, 0x40u, 0x00u, 0x00u, 0x00u};
  memcpy(out, defaults, 8);
  if (service_reset_req) out[0] |= 0x01u;
  if (esp_pressed)       out[1] |= 0x01u;
}

/* I-Bus 0x670 (DLC = 8): Master Clock & Date Write Command (to BCM) */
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

/* I-Bus 0x627 (DLC = 8): GMLAN VNMF Keep-Alive (Halt when sleeping) */
static inline void icm2_pack_0x627(uint8_t out[8], bool is_init,
                                   uint16_t vn_mask) {
  memset(out, 0, 8);
  out[0] = is_init ? 0x01u : 0x00u;
  out[1] = (uint8_t)(vn_mask & 0xFFu);
  out[2] = (uint8_t)((vn_mask >> 8) & 0xFFu);
}

/* I-Bus 0x211 (DLC = 4) Decoder: Turn-Signal Audible Click Trigger */
static inline bool icm2_decode_0x211_click(const uint8_t in[4],
                                           uint16_t *on_duration_ms) {
  if ((in[2] & 0xC0u) != 0u) {
    *on_duration_ms = (uint16_t)((in[3] >> 1) * 10u);
    return true;
  }
  return false;
}
```
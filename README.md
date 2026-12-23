# Fake Fingerprint Sensor — AS608 / R30x UART Emulator

<img width="1846" height="1033" alt="Screenshot (929)" src="https://github.com/user-attachments/assets/5c7f43bc-e2f7-4922-b885-a9f848f5980d" />






--

Fake Fingerprint Sensor — AS608 / R30x UART Emulator

--

A **software emulator** of the binary UART protocol used by [`Adafruit_Fingerprint.h`](https://github.com/adafruit/Adafruit-Fingerprint-Sensor-Library) (AS608 / R30x-style optical fingerprint modules), with implementations for **ESP32**, **classic Arduino (Uno/Nano/Mega)**, and a **Wokwi custom chip** (`wokwi-custom-chip/`), plus master test sketches and Tinkercad workarounds.

> Flip switches to simulate a finger touching the sensor (`BIT0`–`BIT2` for identity `0..7`, plus `FINGER_PRESENT`), and a master board running `Adafruit_Fingerprint` can enroll, search, match, store, delete, and transfer templates.

## Repository Layout

- `esp32-fake-sensor/` — ESP32 emulator sketch + [`BOARD_NOTES.md`](esp32-fake-sensor/BOARD_NOTES.md)
- `arduino-fake-sensor/` — AVR/Arduino-ported emulator (RAM-trimmed for 2 KB boards; `SoftwareSerial` or `Serial1`)
- `wokwi-custom-chip/` — Single-board Wokwi custom chip (`chip.c`, `chip.json`, `README.md`)
- `esp32-master/` & `arduino-master/` — Interactive master test sketches
- `tinkercad/` — Tinkercad inline-library workaround + [`README.md`](tinkercad/README.md)
- `uart-tests/` — Hardware UART bring-up/sanity utilities + [`MEGA_PINS.md`](uart-tests/MEGA_PINS.md)

## Features

- Drop-in AS608/R30x packet framing (`0xEF01` header, address, type, length, checksum)
- Enrollment (`GetImage` -> `Image2Tz` -> `RegModel` -> `Store`), 1:1 `Match`, and 1:N `Search` / `HiSpeedSearch`
- Chunked `UPCHAR` / `DOWNCHAR` template transfers (128-byte chunks; 256B RAM / 512B Flash export)
- Optional password checks (`SetPassword` / `VerifyPassword`)
- Database management (`Delete`, `Empty`, `TemplateCount`, `ReadSysParam`) and `GetEcho` (`0x40`)

## Hardware & Wiring (ESP32 Default)

| Signal | GPIO | Notes |
|---|---:|---|
| Sensor RX | 16 | <- Master TX |
| Sensor TX | 17 | -> Master RX |
| Finger BIT0 (LSB) | 32 | Switch, active LOW (`INPUT_PULLUP`) |
| Finger BIT1 | 33 | Switch, active LOW (`INPUT_PULLUP`) |
| Finger BIT2 (MSB) | 25 | Switch, active LOW (`INPUT_PULLUP`) |
| Finger Present | 26 | Switch, active LOW (`INPUT_PULLUP`) |

Always share **GND** between boards, and use level shifting / dividers between 5V and 3.3V UART pins.

```mermaid
flowchart LR
    subgraph Master["Master Board (Adafruit_Fingerprint sketch)"]
        M_TX[TX]
        M_RX[RX]
    end

    subgraph Fake["Fake Sensor (this project)"]
        F_RX["RX — GPIO16"]
        F_TX["TX — GPIO17"]
        B0["BIT0 — GPIO32"]
        B1["BIT1 — GPIO33"]
        B2["BIT2 — GPIO25"]
        FP["FINGER_PRESENT — GPIO26"]
    end

    M_TX -->|UART 57600 baud| F_RX
    F_TX -->|UART 57600 baud| M_RX
    SW1((Switch)) --- B0
    SW2((Switch)) --- B1
    SW3((Switch)) --- B2
    SW4((Switch)) --- FP
```

## Configuration

Key constants live near the top of each emulator target:

| Constant | Default | Scope / Notes |
|---|---:|---|
| `SENSOR_BAUD` | `57600` | All targets |
| `DEBUG` | `true` / `1` | All targets (disable on AVR `SoftwareSerial` if timing drops bytes) |
| `ENFORCE_PASSWORD` | `false` / `0` | All targets |
| `MAX_TEMPLATES` | `200` | All targets |
| `DEVICE_ADDRESS` | `0xFFFFFFFF` | All targets |
| `CHUNK_SIZE` | `128` | All targets |
| `MAX_PACKET_LENGTH` | `256` | `esp32-fake-sensor.ino` only |
| `DOWNLOAD_TOTAL_TIMEOUT_MS` | `5000` | All targets |
| `DOWNLOAD_PACKET_TIMEOUT_MS` | `2000` | All targets |

## Supported Commands

| Command | Opcode | Notes |
|---|---:|---|
| `GetImage` | `0x01` | Captures current switch code if finger present |
| `Image2Tz` | `0x02` | Loads capture into buffer 1 or 2 |
| `Match` | `0x03` | 1:1 compare of buffers 1 and 2 |
| `Search` | `0x04` | 1:N database search |
| `RegModel` | `0x05` | Merges buffers 1 & 2 into model |
| `Store` | `0x06` | Stores model to template ID |
| `LoadChar` | `0x07` | Loads stored template into buffer |
| `UpChar` | `0x08` | Exports 256B RAM or 512B Flash template |
| `DownChar` | `0x09` | Imports 256B fake template (`[code, 0x00 * 255]`) |
| `Delete` | `0x0C` | Deletes a range of template IDs |
| `Empty` | `0x0D` | Clears database and buffers |
| `ReadSysParam` | `0x0F` | Returns system parameters |
| `SetPassword` | `0x12` | Updates expected 32-bit password |
| `VerifyPassword` | `0x13` | Authenticates password |
| `HiSpeedSearch` | `0x1B` | Alias for `Search` |
| `TemplateCount` | `0x1D` | Returns occupied slot count |
| `AuraLedConfig` | `0x35` | ACKs LED control packets |
| `GetEcho` | `0x40` | Custom diagnostic echo command |

## Known Quirks & Parity Notes

- **Password enforcement guard:** `esp32-fake-sensor.ino` does **not** exempt `CMD_SETPASSWORD` when `ENFORCE_PASSWORD` is enabled, whereas `arduino-fake-sensor.ino` and `wokwi-custom-chip/chip.c` do.
- **Store slot restriction:** `handleStore()` currently accepts `slot == 1` only.
- **Simulated templates:** `DownChar` expects the deterministic `[code, 0x00 * 255]` format (`code <= 0x07`), not real biometric templates.
- **Search / Echo:** `HiSpeedSearch` is an alias of `Search`, and `GetEcho` (`0x40`) is non-standard.

## Third-Party Notices & License

- Third-party attributions and BSD-licensed Tinkercad files are documented in [`THIRD PARTY NOTICES.md`](THIRD%20PARTY%20NOTICES.md).
- Repository license: MIT — see [`LICENSE.md`](LICENSE.md).

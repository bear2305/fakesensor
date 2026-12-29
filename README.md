# Fake Fingerprint Sensor: AS608 / R30x UART Emulator

Test fingerprint sensor code without the sensor. Switches simulate a finger, and your master board talks to the emulator over UART using the AS608 / R30x packet protocol used by the [Adafruit Fingerprint Sensor Library](https://github.com/adafruit/Adafruit-Fingerprint-Sensor-Library).

Versions are included for **ESP32**, **Arduino (Uno / Nano / Mega)** and a **Wokwi custom chip**.

<img width="1846" height="1033" alt="Screenshot of the fake fingerprint sensor project" src="https://github.com/user-attachments/assets/5c7f43bc-e2f7-4922-b885-a9f848f5980d" />

## Why this project exists

Online simulators have no fingerprint sensor. This project fills that gap: **the fake sensor stands in for the real module**, so you can run your own fingerprint project.

**Use your own master code** (the code that controls the fingerprint sensor). The master sketches here are only for testing that the fake sensor works.

## Which code do I use?

| Your sensor board or simulator | Fake sensor code | Optional test master |
|---|---|---|
| Arduino Uno / Nano / Mega | [`arduino-fake-sensor.ino`](arduino-fake-sensor/arduino-fake-sensor.ino) | [`arduino-master.ino`](arduino-master/arduino-master.ino) |
| ESP32 boards | [`esp32-fake-sensor.ino`](esp32-fake-sensor/esp32-fake-sensor.ino) | [`esp32-master.ino`](esp32-master/esp32-master.ino) |
| Wokwi | [`chip.c`](wokwi-custom-chip/chip.c) and [`chip.json`](wokwi-custom-chip/chip.json) | Either master above |
| Tinkercad (Arduino) | [`arduino-fake-sensor.ino`](arduino-fake-sensor/arduino-fake-sensor.ino) at 2400 baud | [`tinkercad-master.ino`](tinkercad/tinkercad-master/tinkercad-master.ino) |

## Online simulators

| Simulator | How to use this project |
|---|---|
| [Wokwi](https://wokwi.com/) | Needs the [custom chip](wokwi-custom-chip/README.md): one master board plus the chip |
| [Velxio](https://velxio.dev/) | Two boards: one runs the fake sensor, one runs your master code |
| [Tinkercad](https://www.tinkercad.com/) | Two Arduino boards at 2400 baud, see [Tinkercad notes](tinkercad/README.md) |

## Circuit diagrams

Always share **GND** between boards, and use level shifting / dividers between 5V and 3.3V UART pins.

```mermaid
flowchart LR
    subgraph Master["Your Master Board (Adafruit_Fingerprint sketch)"]
        M_TX[TX]
        M_RX[RX]
    end

    subgraph Fake["Fake Sensor (this project)"]
        F_RX["RX "]
        F_TX["TX "]
        B0["BIT0 "]
        B1["BIT1 "]
        B2["BIT2 "]
        FP["FINGER_PRESENT "]
    end

    M_TX -->|UART 57600 baud| F_RX
    F_TX -->|UART 57600 baud| M_RX
    SW1((Switch)) --- B0
    SW2((Switch)) --- B1
    SW3((Switch)) --- B2
    SW4((Switch)) --- FP
```

## Quick start (two boards)

1. Install **Adafruit Fingerprint Sensor Library** from the Arduino Library Manager.
2. Flash `esp32-fake-sensor/` or `arduino-fake-sensor/` to the sensor board.
3. Flash your own fingerprint code to the master board (or a test master from the table above).
4. Wire the boards and switches as shown below.
5. With a test master, open its Serial Monitor at **115200** baud.
6. Choose `3` to enroll, enter an ID from 0 to 162, then use the switches as prompted.

For a single board in Wokwi, use the [custom chip](wokwi-custom-chip/README.md) instead.

## Wiring

Always connect **GND** between boards. When mixing 5V and 3.3V boards, use a level shifter or voltage divider on the 5V TX line.

### ESP32

| Master | Sensor |
|---|---|
| GPIO17 (TX) | GPIO16 (RX) |
| GPIO16 (RX) | GPIO17 (TX) |

### Arduino Uno / Nano

| Master | Sensor |
|---|---|
| D11 (TX) | D10 (RX) |
| D10 (RX) | D11 (TX) |

For a Mega or Leonardo sensor, you can set `USE_SOFTWARE_SERIAL` to `false` to use `Serial1` (on the Mega: RX1 = 19, TX1 = 18).

### Switches

Connect each switch between its pin and GND (active LOW).

| Switch | ESP32 | Arduino |
|---|---:|---:|
| BIT0 (LSB) | 32 | D2 |
| BIT1 | 33 | D3 |
| BIT2 (MSB) | 25 | D4 |
| Finger present | 26 | D5 |

For other ESP32 boards, see [`BOARD_NOTES.md`](esp32-fake-sensor/BOARD_NOTES.md).

## How the switches work (simulated fingers)

Think of the three BIT switches as a way to choose **which finger** you are using. Each ON/OFF combination is a different fake finger, giving 8 fingers in total.

**ON** means the switch connects its pin to GND. **OFF** means it is open.

| Finger number | BIT2 | BIT1 | BIT0 | Binary |
|---:|:---:|:---:|:---:|:---:|
| 0 | OFF | OFF | OFF | 000 |
| 1 | OFF | OFF | ON | 001 |
| 2 | OFF | ON | OFF | 010 |
| 3 | OFF | ON | ON | 011 |
| 4 | ON | OFF | OFF | 100 |
| 5 | ON | OFF | ON | 101 |
| 6 | ON | ON | OFF | 110 |
| 7 | ON | ON | ON | 111 |

The fourth switch, **Finger present**, is the touch: ON means a finger is on the sensor, OFF means no finger. In Wokwi, BIT0, BIT1 and BIT2 are `switch1`, `switch2` and `switch3`.

**Example:** to register finger 5, set BIT2 ON, BIT1 OFF and BIT0 ON. Start enrollment, then turn **Finger present** ON. When asked, turn it OFF, then ON again with the same BIT switches. To search for that finger later, set the same combination, turn **Finger present** ON and run a search.

The finger number (0 to 7) is not the storage ID. You choose the ID when you enroll, for example finger 5 saved as ID 12.

## Using it on real boards

The fake sensor also works on **physical boards**, not only in online simulators.

> ⚠️ **Warning: check the logic levels of both boards before connecting them.** A 5V signal on a 3.3V pin can permanently damage the board.

Uno, classic Nano and Mega boards use **5V**. ESP32 boards, including the Arduino Nano ESP32, use **3.3V**.

| Connection | What to do |
|---|---|
| 5V to 5V, or 3.3V to 3.3V | Connect directly |
| 5V TX to 3.3V RX | **Required:** voltage divider or level shifter |
| 3.3V TX to 5V RX | Usually works directly with these Arduino boards; use a level shifter if data is unreliable |

This applies in both directions, whichever board is the fake sensor.

**Solution 1: voltage divider** (on the line from the 5V TX to the 3.3V RX)

```mermaid
flowchart LR
    TX["5V board TX"] --- R1["1 kΩ resistor"] --- N(("junction"))
    N --- RX["3.3V board RX"]
    N --- R2["2 kΩ resistor"] --- G["GND"]
```

This lowers 5V to about 3.3V.

**Solution 2: logic level shifter module.** Connect its high side to 5V, its low side to 3.3V, both to GND, and pass TX and RX through it.

## Features

- Enrollment, search, delete, empty and template count
- 1:1 match and template upload / download (need custom packet code on the master, see [Limitations](#limitations))
- Optional password check
- LED control commands are acknowledged

## Supported commands

| Command | Opcode | Notes |
|---|---:|---|
| `GetImage` | `0x01` | Reads the switches if a finger is present |
| `Image2Tz` | `0x02` | Loads the capture into buffer 1 or 2 |
| `Match` | `0x03` | Compares buffers 1 and 2 |
| `Search` | `0x04` | Searches the database |
| `RegModel` | `0x05` | Creates a model if both buffers match |
| `Store` | `0x06` | Stores the model (slot 1 only) |
| `LoadChar` | `0x07` | Loads a stored template into a buffer |
| `UpChar` | `0x08` | Exports a 256 or 512 byte fake template |
| `DownChar` | `0x09` | Imports a 256 byte fake template |
| `Delete` | `0x0C` | Deletes a range of IDs |
| `Empty` | `0x0D` | Clears the database and buffers |
| `ReadSysParam` | `0x0F` | Returns system parameters |
| `SetPassword` | `0x12` | Sets the password |
| `VerifyPassword` | `0x13` | Checks the password |
| `HiSpeedSearch` | `0x1B` | Same as `Search` |
| `TemplateCount` | `0x1D` | Returns the number of stored templates |
| `AuraLedConfig` | `0x35` | Acknowledged only |
| `GetEcho` | `0x40` | Custom diagnostic command |

## Configuration

Constants are near the top of each emulator source file.

| Constant | Default | Notes |
|---|---:|---|
| `SENSOR_BAUD` | `57600` | Must match the master |
| `DEBUG` | on | Turn off if `SoftwareSerial` shows checksum errors |
| `ENFORCE_PASSWORD` | off | Require password verification |
| `SWITCHES_ACTIVE_LOW` | on | Switch polarity |
| `MAX_TEMPLATES` | `200` | Database size |
| `DEVICE_ADDRESS` | `0xFFFFFFFF` | Sensor address |
| `CHUNK_SIZE` | `128` | Data packet size |
| `MAX_PACKET_LENGTH` | `256` | ESP32 only |
| `MAX_PAYLOAD` | `128` | Arduino and Wokwi |
| `DOWNLOAD_TOTAL_TIMEOUT_MS` | `5000` | `DownChar` time limit |
| `DOWNLOAD_PACKET_TIMEOUT_MS` | `2000` | Limit between packets |

## Limitations

- **Templates are simulated.** A 256 byte template is `[code, 0x00 × 255]`, with `code` from 0 to 7. The 512 byte version is that template twice.
- **Nothing is saved.** The database is lost when the sensor resets.
- **Search range.** `fingerFastSearch()` only covers IDs 0 to 162, although the emulator stores up to 200.
- **Library support.** The Adafruit library does not provide 1:1 match or complete template transfer, and its packet buffer is too small for 128 byte data chunks.
- **512 byte export.** This uses a custom request: `[0x02, idHigh, idLow]`.
- **Password difference.** With `ENFORCE_PASSWORD` on, the ESP32 version blocks `SetPassword` until verified. The Arduino and Wokwi versions do not.

## Tinkercad

Use the [Tinkercad master sketch](tinkercad/README.md), which includes the library inline and runs at **2400 baud**. Set `SENSOR_BAUD` to `2400` on the sensor board too.

## Repository layout

| Path | Contents |
|---|---|
| `esp32-fake-sensor/` | ESP32 emulator and board notes |
| `arduino-fake-sensor/` | Arduino emulator |
| `wokwi-custom-chip/` | Wokwi custom chip |
| `esp32-master/`, `arduino-master/` | Interactive test sketches |
| `tinkercad/` | Tinkercad workaround |
| [`uart-tests/`](uart-tests/README.md) | UART wiring and baud rate checks |
| [`TODO.md`](TODO.md) | Roadmap |

## License

MIT, see [`LICENSE.md`](LICENSE.md). The Adafruit-derived Tinkercad files remain under Adafruit's BSD license, see [`THIRD PARTY NOTICES.md`](THIRD%20PARTY%20NOTICES.md).

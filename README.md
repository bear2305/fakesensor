# Fake Fingerprint Sensor: AS608 / R30x UART Emulator

Test fingerprint sensor code without the sensor. Switches simulate a finger, and your master board talks to the emulator over UART using the AS608 / R30x packet protocol used by the [Adafruit Fingerprint Sensor Library](https://github.com/adafruit/Adafruit-Fingerprint-Sensor-Library).

Versions are included for **ESP32**, **Arduino (Uno / Nano / Mega)** and a **Wokwi custom chip**.

<img width="1846" height="1033" alt="Screenshot of the fake fingerprint sensor project" src="https://github.com/user-attachments/assets/5c7f43bc-e2f7-4922-b885-a9f848f5980d" />

## Why this project exists

Online simulators have no fingerprint sensor. This project fills that gap: **the fake sensor stands in for the real module**, so you can run your own fingerprint project.

**Use your own master code** (the code that controls the fingerprint sensor). The master sketches here are only for testing that the fake sensor works.



## Works on real boards too

This project is **not only for online simulators**. You can also flash it to a physical ESP32 or Arduino board and use it in place of a real fingerprint module.

> [!WARNING]
> **Check the logic levels of both boards before wiring them.** Arduino Uno, Nano and Mega use **5V** signals. ESP32 uses **3.3V**, and its pins are not 5V tolerant, so a direct 5V signal can permanently damage it.

### Logic levels and the solution

| Sending board (TX) | Receiving board (RX) | What to do |
|---|---|---|
| 3.3V | 3.3V | Connect directly |
| 5V | 5V | Connect directly |
| 5V | 3.3V | **Use a voltage divider or level shifter** |
| 3.3V | 5V | A direct connection usually works with Uno / Nano / Mega. Use a level shifter if data is unreliable |

**Solution:** use a logic level shifter module, or build a voltage divider with a 1 kΩ and a 2 kΩ resistor:

```
5V board TX ---[ 1 kΩ ]---+--- 3.3V board RX
                          |
                       [ 2 kΩ ]
                          |
                         GND (shared by both boards)
```

This lowers the 5V signal to about 3.3V. The divider goes on the line **from the 5V board's TX to the 3.3V board's RX**, whichever of the two is the master.

On an ESP32, connect the switches only to **GND**, never to 5V.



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

The three BIT switches select a finger identity from 0 to 7. For other ESP32 boards, see [`BOARD_NOTES.md`](esp32-fake-sensor/BOARD_NOTES.md).





### How the switches work (no electronics knowledge needed)

A real sensor reads your finger. The fake sensor reads switches instead:

- The **Finger present** switch is like touching the sensor. ON means a finger is there, OFF means it is not.
- The three **BIT** switches choose **which finger** it is. Each ON/OFF combination is a different pretend finger.

| BIT2 | BIT1 | BIT0 | Pretend finger |
|:---:|:---:|:---:|:---:|
| OFF | OFF | OFF | Finger 0 |
| OFF | OFF | ON | Finger 1 |
| OFF | ON | OFF | Finger 2 |
| OFF | ON | ON | Finger 3 |
| ON | OFF | OFF | Finger 4 |
| ON | OFF | ON | Finger 5 |
| ON | ON | OFF | Finger 6 |
| ON | ON | ON | Finger 7 |

**ON** means the switch is closed, connecting the pin to GND (with the default `SWITCHES_ACTIVE_LOW` setting).

**Example:** to enroll Finger 5, set BIT2 ON, BIT1 OFF and BIT0 ON, then use the Finger present switch when prompted. Later, the same combination is recognised as the same finger. A combination you never enrolled is not found.

The finger number is not the same as the **ID**. The ID is the storage slot you pick during enrollment, so Finger 5 can be saved as ID 12.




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

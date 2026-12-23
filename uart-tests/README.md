# UART Bring-Up & Sanity Tests

Small hardware utilities for verifying UART wiring, pin mappings, and baud-rate stability before running the fake fingerprint sensor sketches. They are **not** part of the AS608/R30x protocol emulator.

## Sketches

| Folder | Serial Type | Pins (RX, TX) | Baud | Notes |
|---|---|---|---|---|
| `esp32-uart-check/` | `HardwareSerial` (`Serial1`) | 16, 17 | 9600 | Split into `tx/tx.ino` and `rx/rx.ino` |
| `mega-hardware-serial/` | `HardwareSerial` (`Serial2`) | 17, 16 | 9600 | USB-to-UART bridge |
| `mega-softwareserial/` | `SoftwareSerial` | 10, 11 | 9600 | USB-to-UART bridge |
| `nano-esp32-txrx/` | `HardwareSerial` (`Serial1`) | 21, 38 | 9600 | Split into `tx/tx.ino` and `rx/rx.ino` |
| `nano-low-baud-test/` | `SoftwareSerial` | 10, 11 | 2400 (`Serial` @ 4800) | Low-baud link check |
| `pico-txrx/` | `HardwareSerial` (`Serial1`) | GP17, GP16 | 115200 | Split into `tx/tx.ino` and `rx/rx.ino` |
| `softwareserial-hex-test/` | `SoftwareSerial` | 10, 11 | 9600 | Split into `tx/tx.ino` and `rx/rx.ino` |
| `softwareserial-transmitter/` | `SoftwareSerial` | 10, 11 | 9600 | Split into `tx/tx.ino` and `rx/rx.ino` |

## Wiring & Gotchas

- **Common GND:** Always tie GND between both boards.
- **Logic levels:** 5V AVR boards (Uno/Nano/Mega) need a voltage divider or level shifter on TX when talking to 3.3V boards (ESP32, Pico).
- **AVR UART notes:** See [MEGA_PINS.md](MEGA_PINS.md) for fixed hardware UART pins, `SoftwareSerial` RX pin restrictions, and why to avoid pins 0/1 during USB debugging.

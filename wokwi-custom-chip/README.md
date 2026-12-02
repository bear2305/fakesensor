# Wokwi custom chip: fake fingerprint sensor

A [Wokwi custom chip](https://docs.wokwi.com/chips-api/getting-started) that
behaves like an AS608/R30x fingerprint sensor. Use it when your Wokwi project
has **one** microcontroller (Wokwi can't run a second board as the sensor).
Your master sketch uses the normal `Adafruit_Fingerprint` library.

## Files

| File | Purpose |
|---|---|
| `chip.c` | Full sensor logic (protocol parser, commands, templates) |
| `chip.json` | Pin definitions for the Wokwi diagram |

Add both files to your Wokwi project (they must sit next to each other).

## Pins

| Chip pin | Connect to |
|---|---|
| `VCC` | 3V3 (ESP32) or 5V (Uno) |
| `GND` | GND |
| `Rx` | Master's **TX** pin |
| `Tx` | Master's **RX** pin |
| `switch1` | Finger identity BIT0 (LSB) |
| `switch2` | Finger identity BIT1 |
| `switch3` | Finger identity BIT2 (MSB) |
| `present_finger_switch` | Finger present |

Switches are **active LOW** with internal pull-ups, so wire each switch
between its pin and GND. If your diagram wires them to VCC instead, set
`SWITCHES_ACTIVE_LOW` to `0` in `chip.c`.

## Master setup

- Use a hardware UART (for example `Serial2` on an ESP32, GPIO16/17).
- Call `finger.begin(57600)`; the chip runs at 57600 baud.
- See [`../esp32-master`](../esp32-master/) for a ready-made example.

## How it differs from the Arduino sketch

| Arduino sketch | Wokwi chip |
|---|---|
| `setup()` | `chip_init()` |
| `loop()` reading the UART | `on_uart_rx()` called once per received byte |
| DOWNCHAR timeout check in `loop()` | Repeating 100 ms timer |
| `SensorSerial.write()` | Bytes go into a 2048-byte TX queue, sent with `uart_write()` |
| `millis()` | `get_sim_nanos() / 1000000` |
| `Serial.print` | `printf`, wrapped by the `DBG()` macro (`#define DEBUG 0` disables it) |

## Notes

- **TX queue:** Wokwi's `uart_write()` is asynchronous and handles one write at
  a time. A UPCHAR reply sends several packets back to back, so they are queued.
- **One instance only:** state lives in global variables, so two copies of the
  chip in one diagram would share state.
- **Logic levels:** the chip never reads `VCC`. Wire it to the same rail as
  your master so levels match.
- **Real hardware:** R307 modules run on about 3.6–6 V with 3.3 V logic on Tx;
  AS608 modules use 3.3 V. A 5 V Uno Tx needs a divider or level shifter.

## Debugging

Debug output appears in the Wokwi serial monitor. Build errors usually come
from API differences between Wokwi versions (for example `uart_config_t` field
names); open an issue with the error text.

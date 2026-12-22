# Board Notes: Fake Fingerprint Sensor

Pins are listed as **(RX, TX)** from the fake sensor's side. Wire sensor RX to master TX, sensor TX to master RX, and share GND.

## Tested at Velxio

| # | Board | (RX, TX) | Notes |
|---|---|---|---|
| 1 | ESP32 DevKit V1 | (16, 17) | Labelled RX2, TX2 |
| 2 | ESP32 DevKit C V4 | (16, 17) | |
| 3 | Wemos Lolin32 Lite | (16, 17) | |
| 4 | ESP32-S3 DevKit | (16, 17) | |
| 5 | ESP32-C3 DevKit | (0, 1) | Also GPIO3 and GPIO10; GPIO4–7 if not using external JTAG |
| 6 | ESP32-C3 SuperMini | (0, 1) | Also GPIO3–7 and GPIO10 |
| 7 | ESP32-C6 | (0, 1) | Also GPIO2, 3, 10, 11, 22, 23; check the board's silkscreen |
| 8 | M5 Cardputer ADV (ESP32-S3) | (3, 4) | Or other free pins |
| 9 | Arduino Nano ESP32 (ESP32-S3) | (D2, D3) | GPIO5, GPIO6 |

## Arduino Nano ESP32 wiring

| Signal | Pin | GPIO |
|---|---|---|
| Sensor RX | D2 | 5 |
| Sensor TX | D3 | 6 |
| Finger BIT0 | D4 | 7 |
| Finger BIT1 | D5 | 8 |
| Finger BIT2 | D6 | 9 |
| Finger present | D7 | 10 |

- GPIO numbers (5, 6, 7, 8, 9, 10) worked at Velxio.
- On real hardware, prefer the D names (D2–D7): with the default "By Arduino pin" numbering, a bare 5 means D5, not GPIO5.
- USB Serial Monitor runs at 115200 and the sensor UART at 57600.

## Switches (all boards)

Switches are active LOW: connect each between its pin and GND. The sketch's default switch pins (32, 33, 25, 26) suit the classic ESP32 boards (1–3). Change them on other boards.

## Untested

| Board | Suggested (RX, TX) | Notes |
|---|---|---|
| ESP32-CAM | (13, 14) | Shared with the SD card; avoid GPIO16 (PSRAM) |
| XIAO ESP32-S3 | (44, 43) | D7, D6 |
| XIAO ESP32-C3 | (20, 21) | D7, D6 |
| XIAO ESP32-C6 | (17, 16) | D7, D6 |

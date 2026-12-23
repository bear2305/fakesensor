# Roadmap / TODO

1. **Raw Image Transfer Commands (`UpImage` / `DownImage`)**
   - Commands: `0x0A` (`UpImage`) and `0x0B` (`DownImage`).
   - Current state: Absent; the emulator only models 3-bit synthetic switch codes, 256-byte character templates (`UPCHAR`/`DOWNCHAR`), and 512-byte mock Flash templates.

2. **Dynamic Baud Rate Configuration (`SetBaudRate`)**
   - Command: `0x0E` (`SetBaudRate`).
   - Current state: Hardcoded via `SENSOR_BAUD` (default `57600`); runtime UART changes are not applied.

3. **Dynamic Device Address Changing (`SetChipAddr`)**
   - Command: `0x15` (`SetChipAddr`).
   - Current state: `DEVICE_ADDRESS` is locked to `0xFFFFFFFF`.

4. **Hardware Random Number Generator (`ReadRandomCode`)**
   - Command: `0x14` (`ReadRandomCode`).
   - Current state: Not implemented; returns an unhandled-command error.

5. **Flash Notepad / User Data Storage (`WriteNotepad` / `ReadNotepad`)**
   - Commands: `0x18` (`WriteNotepad`) and `0x19` (`ReadNotepad`).
   - Current state: Not implemented; storage only covers `templateCode[]` slots.

6. **Master Test Sketch Improvements**
   - Expand `arduino-master/` and `esp32-master/` with more test flows (e.g., template upload/download checks and error-path tests).

7. **Additional Board Support**
   - Add documented master/emulator support for Raspberry Pi / Pico targets.

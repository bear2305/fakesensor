# Tinkercad Notes

Tinkercad Circuits has a few constraints compared to local Arduino / Wokwi setups:

- **No external library imports:** `Adafruit_Fingerprint.h` cannot be imported directly as a library.
- **Inline library bundling:** Use [`tinkercad-master/tinkercad-master.ino`](tinkercad-master/tinkercad-master.ino), which embeds the required `Adafruit_Fingerprint` definitions/implementation inline above the sketch (see [`Adafruit_Fingerprint_patched.h`](Adafruit_Fingerprint_patched.h) and [`THIRD PARTY NOTICES.md`](../THIRD%20PARTY%20NOTICES.md) for attribution).
- **Low baud rates:** Serial jitter at higher speeds can corrupt packets in Tinkercad; keep UART baud at **2400 or lower** (the sketch defaults to `finger.begin(2400)`).
- **Headers:** Avoid relying on extra local headers that Tinkercad's single-sketch editor does not bundle.

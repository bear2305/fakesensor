# Third-party notices

## Adafruit Fingerprint Sensor Library

`tinkercad/Adafruit_Fingerprint_patched.h` and `tinkercad/tinkercad-master/tinkercad-master.ino`
contain code derived from the
[Adafruit Fingerprint Sensor Library](https://github.com/adafruit/Adafruit-Fingerprint-Sensor-Library),
modified to work around Tinkercad restrictions (no `Arduino.h`, low baud rates).

> Written by Limor Fried/Ladyada for Adafruit Industries.
>
> BSD license, all text above must be included in any redistribution.

Adafruit's original copyright and license notice is kept in those files and
must stay there. These files are **not** covered by this repository's MIT
license; they remain under Adafruit's BSD license. Please also see the full
license text in the upstream repository.

Adafruit asks users to support open-source hardware by purchasing products
from [Adafruit](https://www.adafruit.com/).

## Wokwi and Velxio

This project does not include code from [Wokwi](https://wokwi.com/) or
[Velxio](https://github.com/davidmonterocrespo24/velxio). It only targets
their simulation environments. `chip.c` uses Wokwi's public chip API
(`wokwi-api.h`).

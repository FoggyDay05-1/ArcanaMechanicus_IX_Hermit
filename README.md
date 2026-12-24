# IX-Hermit

<p align="center">
  Work in Progress
</p>

# Hermit hardware

Hermit is a Kame32 remake on an ESP32-S3 (EdgeHax S3 Pro, N16R8) with MG90S servos and two 18650 cells in series.

| Part | ESP32-S3 pins |
|---|---|
| Servos 0 to 7 | 4, 5, 6, 7, 15, 16, 17, 18 |
| INMP441 microphone | WS 48, SCK 47, SD 21 (power from 3.3 V, L/R to GND) |
| Lantern LED | 2, through an NPN transistor |
| Battery reading | 1, through a 10k / 4.7k divider |

While the `gamepad` or `web_control` program runs, `/status` on the robot's web page returns the battery voltage and the sound level.

# License 
This robot is licensed under a [Creative Commons Attribution-ShareAlike 4.0 International License](http://creativecommons.org/licenses/by-sa/4.0/). Orignal Design named Kame32 made by Javier Isabel

<p align="center">
  <img src="https://mirrors.creativecommons.org/presskit/buttons/88x31/png/by-sa.png" width="200">
</p>


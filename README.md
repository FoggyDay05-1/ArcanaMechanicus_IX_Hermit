<h1 align="center">IX-Hermit</h1>
<p align="center"><b>A small walking robot with four legs, eight servos and a lantern on its back</b></p>
<p align="center">
  <img src="https://img.shields.io/badge/ESP32-PlatformIO-orange" alt="ESP32, PlatformIO">
  <img src="https://img.shields.io/badge/Firmware-C%2B%2B-blue" alt="C++">
  <img src="https://img.shields.io/badge/PCB-KiCad-green" alt="KiCad">
  <img src="https://img.shields.io/badge/CAD-FreeCAD-lightgrey" alt="FreeCAD">
</p>

<p align="center"><img src="doc/ix-hermit.png" alt="Render of IX-Hermit with a glowing lantern on its back"></p>

IX-Hermit builds on [Kame32](https://github.com/JavierIH/kame32), an open-source quadruped by Javier Isabel. The plan is to add an OLED face and bigger batteries.

> **Work in progress.** The design files and firmware here are still the original Kame32 ones. The IX-Hermit changes are not in the repo yet.

## The base robot

<p align="center"><img src="doc/kame32.jpg" width="560" alt="An assembled yellow and black Kame32 robot"></p>
<p align="center"><em>The original Kame32. Photo from Javier Isabel's project.</em></p>

- Eight SG90 or MG90S servos, two per leg
- ESP32 on a custom board, driven from a phone or laptop browser over Wi-Fi
- Walks, turns, jumps, does push-ups, dances and moonwalks

![Eight of the printed parts: body box, cover, brackets, legs, link and foot](doc/printed-parts.png)

<p align="center"><em>The main printed parts, in their MG90S versions</em></p>

| Folder | Contents |
|---|---|
| [`3d/`](3d) | FreeCAD source and STL files to print |
| [`code/`](code) | PlatformIO firmware |
| [`pcb/`](pcb) | KiCad project and Gerber files |

## Flash the firmware

Install [PlatformIO](https://platformio.org/), connect the ESP32, then run from `code/`:

```bash
pio run -e calibration -t upload   # first: calibrate the servos
pio run -e gamepad -t upload       # then: drive with the web gamepad
```

The robot opens its own Wi-Fi network. Its name and password are in `code/src/config.h`. Change the default password before you use it.

## Roadmap

- [ ] OLED face
- [ ] Bigger batteries and a body that fits them

## Credits and licence

The original Kame32 design is by [Javier Isabel](https://github.com/JavierIH). As in the original project, the robot is licensed under [CC BY-SA 4.0](http://creativecommons.org/licenses/by-sa/4.0/), and the repository includes the [GPL-3.0](LICENSE) licence file.

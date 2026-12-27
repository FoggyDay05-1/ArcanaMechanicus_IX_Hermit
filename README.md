# IX-Hermit

A walking quadruped robot based on [Kame32](https://github.com/JavierIH/kame32) by Javier Isabel. IX-Hermit plans to add an OLED face and bigger batteries.

<p align="center">
  <img src="doc/ix-hermit.png" alt="Render of IX-Hermit with a glowing lantern on its back">
</p>

> **Work in progress.** The design files and firmware here are still the original Kame32 ones. The IX-Hermit changes are not in the repo yet.

## The base robot

- Four legs driven by eight SG90 or MG90S servos
- ESP32 controller, with a KiCad board in `pcb/`
- Wi-Fi control from a phone or laptop browser
- Moves such as walk, turn, jump, push-up, dance and moonwalk

| Folder | Contents |
|---|---|
| `3d/` | FreeCAD source and STL files to print |
| `code/` | PlatformIO firmware |
| `pcb/` | KiCad project and Gerber files |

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
- [ ] Lantern shell

## Credits and licence

The original Kame32 design is by [Javier Isabel](https://github.com/JavierIH). As in the original project, the robot is licensed under [CC BY-SA 4.0](http://creativecommons.org/licenses/by-sa/4.0/), and the repository includes the [GPL-3.0](LICENSE) licence file.

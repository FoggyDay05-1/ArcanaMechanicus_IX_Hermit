<h1 align="center">IX-Hermit</h1>
<p align="center"><b>A small walking robot that listens. Voice recognition on the ESP32-S3 itself, with no cloud</b></p>
<p align="center">
  <img src="https://img.shields.io/badge/ESP32--S3-Edge%20AI-orange" alt="ESP32-S3, edge AI">
  <img src="https://img.shields.io/badge/TinyML-voice%20recognition-red" alt="TinyML voice recognition">
  <img src="https://img.shields.io/badge/Mic-INMP441-blue" alt="INMP441 microphone">
  <img src="https://img.shields.io/badge/CAD-3D%20printed-lightgrey" alt="3D printed">
</p>

![IX-Hermit in the dark, lit by the lantern hanging from its front](doc/hermit-lit.jpg)

## The idea

Most voice assistants send your speech to a server. IX-Hermit is meant to do everything on board: a tiny neural network on the ESP32-S3 picks out spoken commands from an INMP441 microphone, and the robot acts on them.

```mermaid
flowchart LR
    A["Your voice"] --> B["INMP441<br/>digital mic"]
    B -- I2S --> C
    subgraph S3["ESP32-S3, all on the robot"]
        C["Audio features"] --> D["TinyML model"] --> E["Command"]
    end
    E --> F["Eight leg servos"]
    E --> G["Lantern"]
```

| Part | Job |
|---|---|
| **ESP32-S3** | Runs the speech model. Its vector instructions speed up small neural networks |
| **INMP441** | Digital microphone that sends audio straight to the ESP32-S3 over I2S |
| **Eight servos** | Two per leg |
| **Lantern** | Light it by voice |

> **Work in progress.** The code and design files in this repo are still the original Kame32 ones. The voice firmware and new hardware files will be added here.

## The hardware

![Exploded view with the ESP32-S3 on top, then the servo board, electronics deck, battery cells, power converters and lantern](doc/hermit-exploded.jpg)

<p align="center"><em>What sits on the robot's back. The microphone is not in this model yet.</em></p>

![IX-Hermit with the lantern off](doc/hermit.jpg)

## Built on Kame32

The legs and walking gaits come from [Kame32](https://github.com/JavierIH/kame32), an open-source quadruped by Javier Isabel. It can already walk, turn, jump, dance and moonwalk under Wi-Fi control.

<p align="center"><img src="doc/kame32.jpg" width="420" alt="An assembled yellow and black Kame32 robot"></p>
<p align="center"><em>The original Kame32. Photo from Javier Isabel's project.</em></p>

| Folder | Contents |
|---|---|
| [`3d/`](3d) | FreeCAD source and STL files to print |
| [`code/`](code) | PlatformIO firmware |
| [`pcb/`](pcb) | KiCad project and Gerber files |

<details>
<summary><b>See the printed parts</b></summary>

![Eight of the printed parts: body box, cover, brackets, legs, link and foot](doc/printed-parts.png)

</details>

## Flash the base firmware

Install [PlatformIO](https://platformio.org/), connect the ESP32, then run from `code/`:

```bash
pio run -e calibration -t upload   # first: calibrate the servos
pio run -e gamepad -t upload       # then: drive with the web gamepad
```

The robot opens its own Wi-Fi network. Its name and password are in `code/src/config.h`. Change the default password before you use it.

## Roadmap

- [ ] INMP441 audio capture on the ESP32-S3
- [ ] Train and shrink the voice command model
- [ ] Link commands to gaits and the lantern
- [ ] New top deck, batteries and lantern
- [ ] OLED face

## Credits and licence

The original Kame32 design is by [Javier Isabel](https://github.com/JavierIH). As in the original project, the robot is licensed under [CC BY-SA 4.0](http://creativecommons.org/licenses/by-sa/4.0/), and the repository includes the [GPL-3.0](LICENSE) licence file.

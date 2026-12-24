# Sumo Robot

**Author:** Muhammad Bilal (FA23-BCE-061)

A two-wheel differential-drive sumo robot — designed first in AutoCAD and EasyEDA during the CPE 214 Computer-Aided Engineering Design labs, then physically built with an Arduino UNO, an L298N motor driver and two GA25-370 geared DC motors inside a wooden/MDF box body with a front blade.

![Finished sumo robot](images/finished-sumo-robot.jpg)

*The finished robot: MDF box body, blue drive wheel in its arch cut-out, and the black front blade on the right.*

## The sumo idea

In robot sumo, two robots fight inside a ring and the winner pushes the opponent out. That single goal shapes every design choice:

- **Pushing force over top speed** — geared motors trade RPM for torque at the wheels.
- **Traction** — wide, grippy rubber tyres so motor torque becomes push instead of wheelspin.
- **Low, compact body** — a low centre of mass and a wide stance make the robot hard to tip or lift.
- **Front blade / wedge** — the low black blade at the front slides under an opponent and turns forward drive into lifting/pushing force, while protecting the wheels and electronics behind it.
- **Protected electronics** — the UNO, driver and wiring live inside the box body, under a hinged lid, instead of exposed on top.

## Demo

[![Demo video preview](media/demo-preview.jpg)](media/demo.mp4)

▶️ **[Watch the demo video](media/demo.mp4)** — the robot driving and turning on a tiled floor (red LEDs visible), showing differential-drive movement: both wheels forward to drive, wheels in opposite directions to spin on the spot.

## Inside the robot

![Inside the robot](images/inside-the-robot.jpg)

*Hinged lid open: L298N driver board (red, top left), Arduino UNO underneath, geared motors and wiring packed low in the body, front blade on the right.*

## Components

| Component | Role in this robot |
|---|---|
| **Arduino UNO** | The brain. Reads inputs and decides motor direction/speed, outputting logic signals and PWM to the driver. It cannot power motors directly — its pins supply only small logic currents. |
| **L298N dual H-bridge module** | The muscle interface. Two H-bridges switch battery power to the two motors. Direction pins set each motor forward/reverse; enable pins take PWM from the UNO to control speed. |
| **2× GA25-370 geared DC motors, 6 V, 280 RPM** | Drive. The gearbox reduces the raw motor speed to 280 RPM at the output shaft and multiplies torque — exactly the trade a pushing robot wants. One motor per wheel gives differential drive. |
| **2× drive wheels with rubber tyres** | Convert torque into push. Wide treaded tyres maximise grip; blue rims match the CAD design. |
| **Motor brackets + couplers** | Mount the round gearmotors rigidly to the chassis and connect shafts to wheels. |
| **Wooden/MDF box body + front blade** | Chassis, armour and wedge in one: carries motors and electronics, keeps mass low, blade does the pushing. |
| **Battery power** | Motors are 6 V rated and are fed through the L298N's motor supply, separate from the UNO's logic supply, with a common ground. (Exact pack is not documented in the build photos.) |

Full explanations: **[docs/components.md](docs/components.md)**

| | |
|---|---|
| ![GA25-370 geared motor](images/ga25-370-geared-motor.jpg) | ![Arduino UNO](images/arduino-uno.jpg) |
| *GA25-370, 6 V, 280 RPM geared motor* | *Arduino UNO controller* |
| ![L298N motor driver](images/l298n-motor-driver.jpg) | ![Drive wheels](images/drive-wheels.jpg) |
| *L298N dual H-bridge driver* | *Drive wheels with treaded tyres* |

## Build gallery

| | |
|---|---|
| ![Motors and brackets](images/motors-and-brackets.jpg) | ![Wheel and motor assembly](images/wheel-and-motor-assembly.jpg) |
| *Motors, brackets and driver before assembly* | *Wheel, coupler, bracket and motor assembled* |
| ![Chassis with motors, top view](images/chassis-motors-top.jpg) | ![Finished robot](images/finished-sumo-robot.jpg) |
| *Both drive units mounted on the base* | *Finished MDF body with wheel arches and blade* |

## How it drives — differential drive

There is no steering servo. The robot steers by running its two wheels at different speeds:

| Left wheel | Right wheel | Result |
|---|---|---|
| Forward | Forward | Drive forward / push |
| Reverse | Reverse | Back away |
| Forward | Reverse | Spin clockwise on the spot |
| Reverse | Forward | Spin anticlockwise on the spot |
| Slow | Fast | Turn while moving |

The UNO sets direction with four logic pins (IN1–IN4 on the L298N) and speed with PWM on the two enable pins (ENA/ENB). Details and a typical wiring table: **[docs/build-and-control.md](docs/build-and-control.md)**

## From CAD design to physical build

This robot started as a design exercise and the CAD work is a repository of its own: **[Computer-Aided-Engineering-Design-Labs](https://github.com/muhammadbilal1010/Computer-Aided-Engineering-Design-Labs)** — tyre (Lab 03), DC motor (Lab 04), 150 × 150 mm chassis (Lab 05), complete 2-D robot (Lab 06), H-bridge PCB (Lab 07), robot motherboard (Lab 10), IR sensor array (Lab 11) and final 3-D integration (Lab 12).

| | |
|---|---|
| ![CAD complete 2-D robot](images/cad-complete-2d-robot.png) | ![CAD 3-D integration](images/cad-3d-integration.jpg) |
| *AutoCAD complete robot: chassis, motors, tyres* | *3-D integration view — note the same box body, blue wheels and front blade as the build* |
| ![CAD chassis design](images/cad-chassis-design.png) | ![CAD motherboard PCB](images/cad-motherboard-pcb-3d.jpg) |
| *150 × 150 mm chassis drawing* | *EasyEDA robot motherboard design (see note below)* |

### Design vs. build — honestly

- **CAD design (motherboard, Lab 10):** Arduino **Nano**, HC-05 Bluetooth, L298N, IR/colour sensors and buzzer on one 210 × 140 mm PCB, plus an 8-channel TCRT5000L IR array (Lab 11) — a sensor/Bluetooth-controlled concept.
- **Physical build (this repo):** Arduino **UNO** + L298N module + GA25-370 motors in the MDF body, as shown in the photos and demo video. The photos do not show the custom motherboard, HC-05 or IR array fitted, so this README does not claim them for the built robot.

## Code

No original sketch was supplied with the build photos, so [`code/SumoRobotExample/`](code/SumoRobotExample/SumoRobotExample.ino) contains a clearly-labelled **example** differential-drive sketch (forward, reverse, spin, stop with PWM speed control) showing how the UNO + L298N combination is driven. It is reconstructed/example code, not the original firmware — the original can replace it.

## Repository structure

```text
Sumo-Robot/
├── README.md
├── docs/
│   ├── components.md          # UNO, L298N, motors, wheels, body explained
│   └── build-and-control.md   # assembly, wiring, differential-drive control
├── code/SumoRobotExample/     # example sketch (labelled, not original)
├── images/                    # build photos + CAD design images
└── media/                     # demo video + preview frame
```

## Related repositories

- [Computer-Aided-Engineering-Design-Labs](https://github.com/muhammadbilal1010/Computer-Aided-Engineering-Design-Labs) — the AutoCAD/EasyEDA design series behind this robot
- [Line-Following-Robot](https://github.com/muhammadbilal1010/Line-Following-Robot) — Arduino Nano, IR array and PID control

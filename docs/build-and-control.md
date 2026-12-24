# Build and Control

## Assembly sequence (from the build photos)

1. **Drive units first** — each GA25-370 motor is clamped in its bracket, shaft coupler fitted, wheel attached. Building the two drive units as modules keeps alignment simple.

   ![Wheel and motor assembly](../images/wheel-and-motor-assembly.jpg)

2. **Mount on the base** — both units fixed to the chassis plate, wheels in the arch positions, motors facing inward so the body stays compact.

   ![Chassis with motors, top view](../images/chassis-motors-top.jpg)

3. **Electronics inside** — Arduino UNO and L298N module mounted low in the MDF body, motor wires to OUT1–OUT4, logic wires to IN1–IN4/ENA/ENB, battery leads to the driver's motor supply. Short, tidy wiring matters: loose wires near wheels or the blade get torn in a match.

   ![Inside the robot](../images/inside-the-robot.jpg)

4. **Body and blade** — MDF sides/top with wheel arches and hinged lid fitted, black front blade bolted low at the front.

   ![Finished sumo robot](../images/finished-sumo-robot.jpg)

## Typical wiring

Exact pin choices from the original build were not documented, so this is the standard arrangement the example sketch uses — labelled typical, not claimed as the original wiring:

| Arduino UNO | L298N | Function |
|---|---|---|
| D8 | IN1 | Left direction A |
| D9 | IN2 | Left direction B |
| D10 (PWM) | ENA | Left speed |
| D11 (PWM) | ENB | Right speed |
| D12 | IN3 | Right direction A |
| D13 | IN4 | Right direction B |
| GND | GND | Common ground |
| — | OUT1/OUT2 | Left motor |
| — | OUT3/OUT4 | Right motor |
| — | Motor supply + / GND | Battery (matched to 6 V motors) |

## Control strategy — differential drive

With one motor per wheel, every manoeuvre is a combination of the two wheel speeds:

- **Charge/push:** both wheels full forward. In sumo this is the main attack — get the blade under the opponent and keep driving.
- **Spin:** wheels in opposite directions turn the robot on the spot to face the opponent again.
- **Arc turn:** one wheel slower than the other curves the robot while moving.
- **Retreat:** both reverse to break contact or avoid the ring edge.

Speed is set by PWM duty cycle on ENA/ENB. Ramping PWM up instead of jumping straight to full power reduces wheelspin at launch — grip, not motor power, is usually the limit.

### Sensors and remote control — design vs. build

The CAD design phase went further than the photographed build:

- **Designed (EasyEDA, Lab 10/11):** a robot motherboard with Arduino Nano, HC-05 Bluetooth (phone/remote control), L298N, IR and colour sensors, buzzer — plus an 8-channel TCRT5000L IR array. In a full autonomous sumo robot, downward IR sensors detect the ring's edge line and forward sensors detect the opponent, so the robot can search, charge and avoid driving itself out.
- **Built (photos/video):** Arduino UNO + L298N module + geared motors driving under control on a tiled floor. The custom motherboard, HC-05 and IR array are not visible in the build photos, so they are documented here as design work, not claimed as fitted.

See the design series: [Computer-Aided-Engineering-Design-Labs](https://github.com/muhammadbilal1010/Computer-Aided-Engineering-Design-Labs).

## Demo

[![Demo video preview](../media/demo-preview.jpg)](../media/demo.mp4)

▶️ [Watch the demo video](../media/demo.mp4) — driving, turning and spinning on tiles, red LEDs lit.

## Practical notes

- **Stall current:** pushing against an opponent or a wall stalls the motors; current peaks then. Battery, wiring and the L298N must handle it without the UNO browning out and resetting.
- **Driver voltage drop:** the L298N drops ~2 V, so a 6 V pack gives the motors roughly 4 V under load — slower and weaker than the 280 RPM rating suggests. A higher pack voltage or a modern MOSFET driver (e.g. TB6612) recovers that performance.
- **Weight placement:** mass low and over the drive wheels increases traction; mass high up makes the robot easier to tip.
- **Blade height:** the blade edge must run as close to the ground as possible without dragging — any gap is room for an opponent's blade to get under yours.

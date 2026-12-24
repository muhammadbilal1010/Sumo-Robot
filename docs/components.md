# Components Explained

## Arduino UNO — the brain

![Arduino UNO](../images/arduino-uno.jpg)

The UNO (ATmega328P) runs the control program. In this robot its job is decision-making, not power delivery:

- It outputs **direction signals** (HIGH/LOW) to the L298N's IN1–IN4 pins.
- It outputs **PWM** (pulse-width modulation — rapidly switching a pin on/off, where the duty cycle sets average voltage) on ENA/ENB to control each motor's speed.
- It can read sensors or a remote receiver on its digital/analog pins and change behaviour accordingly.

An UNO pin can only supply about 20 mA safely, while a geared DC motor under pushing load draws hundreds of milliamps to amps. Connecting a motor straight to the UNO would damage it — which is why the L298N sits between them.

## L298N dual H-bridge — the muscle interface

![L298N motor driver](../images/l298n-motor-driver.jpg)

An **H-bridge** is four switches arranged so current can be sent through a motor in either direction: close one diagonal pair and the motor spins forward; close the other pair and it reverses. The L298N contains **two** H-bridges, one per wheel.

| L298N pin | Connected to | Purpose |
|---|---|---|
| IN1, IN2 | UNO digital pins | Left motor direction |
| IN3, IN4 | UNO digital pins | Right motor direction |
| ENA | UNO PWM pin | Left motor speed (PWM duty cycle) |
| ENB | UNO PWM pin | Right motor speed |
| OUT1, OUT2 | Left motor terminals | Switched battery power |
| OUT3, OUT4 | Right motor terminals | Switched battery power |
| +12V (motor supply) | Battery positive | Power for the motors (6 V motors — supply matched to them) |
| GND | Battery negative **and** UNO GND | Common ground so logic signals have a reference |

Direction truth table for one motor:

| INa | INb | EN (PWM) | Motor |
|---|---|---|---|
| HIGH | LOW | PWM | Forward, speed ∝ duty cycle |
| LOW | HIGH | PWM | Reverse, speed ∝ duty cycle |
| LOW | LOW | any | Coast / stop |
| HIGH | HIGH | HIGH | Brake |

The module also has a 5 V regulator output that can power the UNO's logic when the motor supply is high enough — convenient, but motor noise on a shared supply can reset the controller, so separate logic power with a common ground is the more robust arrangement. Note the L298N is an older bipolar design and drops roughly 2 V across its output stage, so the motors see noticeably less than battery voltage; that voltage drop is the price of its simplicity and low cost.

## GA25-370 geared DC motors — 6 V, 280 RPM

![GA25-370 geared motor](../images/ga25-370-geared-motor.jpg)

A small DC motor alone spins very fast with very little torque. The GA25-370 adds a **gearbox** (the wider front section) that reduces output speed to **280 RPM at 6 V** and multiplies torque by roughly the same ratio. For sumo this is the right trade:

- Pushing needs **wheel torque**, not top speed.
- 280 RPM with ~60 mm wheels gives a no-load top speed around 0.88 m/s — quick enough to charge, slow enough to control.
- Geared motors also resist being back-driven, helping the robot hold its ground.

Two motors, one per wheel, give **differential drive**: steering by speed difference, including spinning on the spot — valuable in a ring where turning radius matters. In the CAD design phase the motors were drawn as 25 mm gearhead units (Lab 04: 25 mm body, 53.5 mm long; Lab 06 components list), matching this motor class.

## Wheels and tyres — turning torque into push

![Drive wheels](../images/drive-wheels.jpg)

Motor torque only becomes pushing force through tyre grip: `push ≤ friction coefficient × weight on the wheels`. The wide rubber tyres with deep tread maximise contact patch and grip on the ring surface. Wheel diameter also sets speed and force: a larger wheel goes faster but pushes weaker for the same motor torque. The CAD tyre design (Lab 03) was 60 mm diameter with a 3 mm shaft hole — the built wheels follow the same idea, with blue rims and hex hubs on couplers.

## Chassis, MDF body and front blade

![Finished sumo robot](../images/finished-sumo-robot.jpg)

- **Base/chassis** carries the two motor brackets; the CAD chassis (Lab 05) was drawn 150 × 150 mm with bracket holes and tolerances.
- **MDF box body** protects the electronics, adds useful mass low down (more weight = more friction = more push, within the class limit), and gives the robot its compact footprint. Wheel-arch cut-outs let the tyres reach the ground while the body stays low. A hinged lid gives access to the UNO, driver and wiring.
- **Front blade** is the weapon: a low, wide, angled plate that gets under an opponent's edge so forward drive lifts and shoves them instead of meeting them bumper-to-bumper. It also shields the wheels behind it.

![Inside the robot](../images/inside-the-robot.jpg)

## Power

The motors are rated 6 V, so the motor supply through the L298N should be around that (accounting for the driver's voltage drop). The exact battery pack used in the build is not documented in the photos, so it is not specified here. Whatever the pack: motor power and logic power should meet only at a common ground, and the pack must supply stall current for both motors when pushing — sumo robots spend much of a match near stall, which is the hardest condition for motors, driver and battery alike.

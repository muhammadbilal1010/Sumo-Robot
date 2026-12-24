# Troubleshooting

Common issues when building and driving the sumo robot:

| Symptom | Likely cause | Check |
|---|---|---|
| One wheel does not turn | Loose motor wire or L298N output | Swap OUT1/OUT2 with OUT3/OUT4 to isolate motor vs driver channel |
| Robot drives in a circle | Motors wired with opposite polarity, or unequal PWM | Reverse one motor's leads, or trim the faster side's PWM value |
| Motors hum but do not move | PWM too low to overcome static friction, or battery voltage sagging under load | Raise PWM, charge the pack, shorten/thicken power wires |
| Arduino resets when motors start | Motor supply dragging down the logic supply | Power motors from the battery through the L298N, keep grounds common, do not power motors from the Arduino 5 V pin |
| L298N gets hot | Stall current or long full-power pushing | Avoid holding the robot stalled, check wheel alignment, allow cooling |
| Weak pushing force | Blade too high, wheels slipping, low battery | Lower the front blade, clean tyres, charge battery |

Safety: disconnect the battery before rewiring, and keep fingers clear of the wheels during bench tests — geared motors have enough torque to pinch.

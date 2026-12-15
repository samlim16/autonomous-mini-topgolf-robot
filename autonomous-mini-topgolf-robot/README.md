# Autonomous Mini TopGolf Robot

**University of Georgia | MCHE 1940 | Fall 2026**

A team-built mobile robot designed to autonomously deliver three golf balls to designated scoring targets. The project integrates custom mechanical components, embedded motor control, servo-actuated release mechanisms and experimental navigation calibration.

## Engineering overview

- Four-wheel drivetrain using TT DC gear motors and two TB6612FNG motor drivers.
- Arduino Mega 2560 controller with single-button autonomous operation.
- Custom PLA chassis, motor cradles and retaining clamps; team-designed upper frame and ball-release hardware.
- Three SG90 servos actuating independent ball-release mechanisms.
- Open-loop navigation using experimentally tuned movement durations.

## Firmware

[`firmware/Competition_Run/Competition_Run.ino`](firmware/Competition_Run/Competition_Run.ino) contains the competition-only sketch. It executes a single autonomous run after a button press, then disables the drivetrain until reset. This is the reconstructed competition configuration, not independently verified as the exact sketch used on competition day. It has not been compiled or hardware-tested as part of this repository packaging.

| Function | Arduino Mega pin |
|---|---|
| AIN1 / AIN2 | D22 / D23 |
| BIN1 / BIN2 | D24 / D25 |
| Driver standby | D26 |
| Start button | D30 (INPUT_PULLUP) |
| Front servo A | D32 |
| Rear servo C | D33 |
| Right servo B | D34 |

Both motor drivers share the direction and standby signals. The Arduino uses a separate USB power supply; the motor and servo supply is a 4.8 V battery pack with common ground. Verify driver VCC, PWMA and PWMB wiring, current capacity and motor polarity before operating; this is not a complete wiring schematic.

## Course sequence

1. Approach the purple target and release ball B.
2. Advance toward the red target row and turn right.
3. Reverse into position and release ball C.
4. Drive toward the opposite red target and release ball A.
5. Stop the drivetrain.

## Experimental results

Five reported full-course tests of the final build produced raw scores of 25, 0, 60, 85 and 85 points (before cost penalty).

| Metric | Result |
|---|---:|
| Highest raw score | 85 / 145 |
| Mean raw score | 51 / 145 |
| Successful target deliveries | 6 / 15 (40%) |
| Trials scoring points | 4 / 5 (80%) |
| Purple target success | 3 / 5 |
| Red target 1 success | 2 / 5 |
| Red target 2 success | 1 / 5 |

These are development test results, not an official competition score. Completion times were not recorded. The tests do not establish performance of the exact firmware revision in this repository.

## Running the sketch

1. Open the sketch in Arduino IDE and install the Servo library if needed.
2. Select Arduino Mega or Mega 2560 and the correct port.
3. Verify and upload the sketch.
4. With the robot secured and release mechanisms unloaded, check startup and motor polarity. Recalibrate movement durations for the surface and battery condition.
5. With the mechanisms in their holding positions, load the balls and press the start button once in a clear test area.

The competition sketch has no software emergency stop. Keep a physical power disconnect accessible during tests. Disconnect power before changing wiring and unload the mechanisms before reset.

## Limitations and future development

Timed open-loop control is sensitive to wheel slip, drivetrain alignment, supply voltage and floor conditions. Wheel encoders, closed-loop heading control and controlled repeatability testing would help improve navigation accuracy. No complete three-ball delivery was recorded in the five reported trials.

## Contributions

Developed as a team project for MCHE 1940. This repository documents the firmware and project performance; shared CAD models, course materials and teammates' work are not included in this initial package.

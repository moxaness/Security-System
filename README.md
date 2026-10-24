# Smart Car-Door Safety System – Arduino

![Arduino](https://img.shields.io/badge/Arduino-00878F?logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/C++-00599C?logo=cplusplus&logoColor=white)
![Proteus](https://img.shields.io/badge/Simulation-Proteus-555)

An embedded system that **stops a parked car's door from opening when something is approaching**, such as a cyclist or a passing car. An ultrasonic sensor measures the distance behind the door twice, one second apart. If the obstacle is too close or approaching fast, a servo keeps the door locked and the system shows a warning.

Built as an electronics project in a team of three, simulated in **Proteus** and programmed in Arduino C++.

---

## How it works

```mermaid
flowchart LR
    US[HC-SR04<br/>ultrasonic sensor] -->|echo time| MCU[Arduino Uno]
    MCU --> SV[Servo motor<br/>door lock]
    MCU --> LCD[16x2 LCD<br/>status]
    MCU --> LG[Green LED]
    MCU --> LR[Red LED]
```

1. Measure the distance to the nearest obstacle (`distance = echo time / 2 × speed of sound`).
2. Wait one second and measure again.
3. Compare the two readings:
   - **Obstacle still or slow, and far enough away** → servo unlocks the door (0°), LCD shows `OUVERTE / PAS DE DANGER` (open / no danger), green LED blinks.
   - **Obstacle close or approaching fast** → servo keeps the door locked (90°), LCD shows `FERME / ATTENTION DANGER` (closed / danger), red LED blinks.
4. Repeat.

## Hardware

| Component | Arduino pin |
|---|---|
| HC-SR04 ultrasonic sensor – trigger / echo | 7 / 8 |
| Servo motor (door lock) | 6 |
| 16x2 LCD (RS, E, D4–D7) | 12, 11, 5, 4, 3, 2 |
| Green LED | 13 |
| Red LED | 10 |

## Repository contents

| Path | Content |
|---|---|
| `projet/Projet_Electronique/Projet_Electronique.ino` | Arduino source code |
| `projet/Projet_Electronique/*.hex` | Compiled firmware, loaded into the Proteus simulation |
| `projet/project Electronique.pdsprj` | Proteus circuit and simulation |
| `projet/chaier_des_charges.docx` | Project specification (French) |

## How to run

- **In simulation:** open `project Electronique.pdsprj` in Proteus 8+, make sure the Arduino component points to the `.hex` file, and start the simulation. Move the ultrasonic sensor's distance slider to see the door react.
- **On real hardware:** wire the components as in the table, open the `.ino` file in the Arduino IDE, and upload it to an Arduino Uno.

## Skills used

Embedded C++ · sensor reading and signal timing (`pulseIn`) · actuator control (servo PWM) · LCD output · circuit design and simulation in Proteus · teamwork from a written specification

## Author

**Mohammed Anes Boucetla** with two teammates – [github.com/moxaness](https://github.com/moxaness)

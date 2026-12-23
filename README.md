# Bluetooth RC Car

Smartphone-controlled Arduino car with an HC-05 module, eight drive directions, speed levels, lights and horn.

**Category:** Robotics · **Board:** Arduino Uno

## Overview

The car receives single-character commands from a Bluetooth controller app and drives its motors through an H-bridge. The main sketch adds head lights, tail lights, a horn and an electronic brake. Two alternative motor-driver versions are included in `variants/`.

## Features

- Eight drive directions plus electronic braking
- Selectable speed levels
- Front and rear lights and a buzzer horn
- Variants for L298N with enable pins and for two BTS7960 high-current drivers

## Components

| Qty | Component |
|----:|-----------|
| 1 | Arduino Uno |
| 1 | HC-05 Bluetooth module |
| 1 | L298N motor driver |
| 2–4 | DC gear motors with wheels |
| 1 | 2S Li-ion battery (7.4 V) |
| 4 | LEDs with 220 Ω resistors |
| 1 | Active buzzer |
| 2 | Resistors 1 kΩ and 2 kΩ (RX divider) |

## Circuit

### Main build (L298N)

![Main build (L298N)](docs/circuit.svg)

| Module | Module pin | Arduino Uno pin |
|---|---|---|
| HC-05 Bluetooth | VCC | 5V |
| HC-05 Bluetooth | GND | GND |
| HC-05 Bluetooth | TXD | D0 (RX) |
| HC-05 Bluetooth | RXD (via 1k/2k divider) | D1 (TX) |
| L298N driver | IN1 | D5 |
| L298N driver | IN2 | D6 |
| L298N driver | IN3 | D10 |
| L298N driver | IN4 | D11 |
| Lights and horn | Front-right LED | A0 |
| Lights and horn | Front-left LED | A1 |
| Lights and horn | Rear-right LED | A2 |
| Lights and horn | Rear-left LED | A3 |
| Lights and horn | Buzzer + | A4 |

> **Power:** Battery → L298N 12V input; L298N 5V → Arduino 5V; common GND.

- Motor outputs: left motor(s) on OUT1/OUT2, right motor(s) on OUT3/OUT4. Swap a motor’s two wires if it spins backwards.

### Variant: L298N with enable pins

![Variant: L298N with enable pins](docs/circuit-l298n-enable.svg)

| Module | Module pin | Arduino Uno pin |
|---|---|---|
| L298N driver | ENA | D9 |
| L298N driver | IN1 | D8 |
| L298N driver | IN2 | D7 |
| L298N driver | IN3 | D6 |
| L298N driver | IN4 | D5 |
| L298N driver | ENB | D4 |
| HC-05 Bluetooth | VCC | 5V |
| HC-05 Bluetooth | GND | GND |
| HC-05 Bluetooth | TXD | D0 (RX) |
| HC-05 Bluetooth | RXD (via 1k/2k divider) | D1 (TX) |

> **Power:** Battery → L298N; common GND.

- D4 has no hardware PWM on the Uno, so the channel on ENB is only on/off. Move ENB to D3 (and edit `#define enB`) for speed control on both sides.

### Variant: two BTS7960 drivers

![Variant: two BTS7960 drivers](docs/circuit-bts7960.svg)

| Module | Module pin | Arduino Uno pin |
|---|---|---|
| BTS7960 #1 | L_EN | D2 |
| BTS7960 #1 | R_EN | D3 |
| BTS7960 #1 | LPWM | D11 |
| BTS7960 #1 | RPWM | D10 |
| BTS7960 #2 | L_EN | D7 |
| BTS7960 #2 | R_EN | D8 |
| BTS7960 #2 | LPWM | D6 |
| BTS7960 #2 | RPWM | D5 |
| HC-05 Bluetooth | VCC | 5V |
| HC-05 Bluetooth | GND | GND |
| HC-05 Bluetooth | TXD | D0 (RX) |
| HC-05 Bluetooth | RXD (via 1k/2k divider) | D1 (TX) |

> **Power:** Power each BTS7960 B+/B- from the battery with thick wire; driver VCC to 5V; common GND.

## Software setup

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Select **Tools → Board → Arduino Uno** (a Nano works with the same pin numbers).

## Build and upload

1. Clone or download this repository.
2. Open `bluetooth_rc_car/bluetooth_rc_car.ino` in the Arduino IDE.
3. Install the libraries listed above with **Library Manager**.
4. **Disconnect the HC-05 TXD wire** (it shares the USB serial pin).
5. Select the board and port, then click **Upload**.

## Usage

Pair with the HC-05 (usual PIN `1234` or `0000`), open any "Arduino Bluetooth RC Car" controller app and connect. The serial speed is 9600 baud.

| Command | Action |
|---|---|
| `F` / `B` | Forward / backward |
| `L` / `R` | Turn left / right |
| `G` / `I` | Forward-left / forward-right |
| `H` / `J` | Backward-left / backward-right |
| `S` | Stop |
| `0`–`9`, `q` | Speed levels |
| `W`/`w`, `U`/`u`, `V`/`v` | Front lights, rear lights, horn on/off (main sketch) |

## How it works

Each received byte first stops the motors, updates the light and horn outputs, then applies the new direction with PWM on the L298N input pins. On `S` all four inputs are driven high for 45 ms to brake.

## Repository layout

```
bluetooth-rc-car/
├── bluetooth_rc_car/
│   └── bluetooth_rc_car.ino
├── docs/
│   ├── circuit-bts7960.svg
│   ├── circuit-l298n-enable.svg
│   └── circuit.svg
├── variants/
│   ├── bts7960_high_power/
│   │   └── bts7960_high_power.ino
│   └── l298n_enable_pins/
│       └── l298n_enable_pins.ino
├── .gitignore
└── README.md
```

## Troubleshooting

| Problem | Check |
|---|---|
| Upload fails | Remove the HC-05 TXD wire during upload. |
| Car turns when it should go straight | Swap the wires of the reversed motor. |
| Arduino resets when motors start | Use a battery that can supply the motor current and keep grounds short. |

## Known limitations

- Light and horn changes take effect on the command that follows them.
- There is no fail-safe: the car keeps moving if the Bluetooth link drops.

## Author

[Mukut313](https://github.com/Mukut313)

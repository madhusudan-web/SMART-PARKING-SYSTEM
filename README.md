# ESP32 Smart Parking System

An IoT-based smart parking prototype using an ESP32, two IR sensors, an SG90 servo motor, and a 16x2 LCD.

## Features

- Detects vehicle entry and exit using two IR sensors.
- Tracks up to 10 parking spaces.
- Displays occupied and available spaces together on the LCD.
- Displays `PARKING IS FULL` when all 10 spaces are occupied.
- Scrolls the `SMART PARKING` heading across the LCD's first line.
- Opens and closes the entry barrier using an SG90 servo.
- Prints parking status to the Arduino Serial Monitor.

## Hardware

- ESP32 Dev Module
- 2 IR obstacle sensors
- SG90 servo motor
- 16x2 character LCD (4-bit mode)
- Regulated 5V supply for components as required
- Breadboard and jumper wires

## Pin connections

| Component | Connection |
|---|---|
| Entry IR sensor OUT | ESP32 D15 |
| Exit IR sensor OUT | ESP32 D4 |
| Servo signal | ESP32 D18 |
| LCD RS | ESP32 D23 |
| LCD E | ESP32 D22 |
| LCD D4 | ESP32 D21 |
| LCD D5 | ESP32 D19 |
| LCD D6 | ESP32 TX2 / GPIO17 |
| LCD D7 | ESP32 RX2 / GPIO16 |
| LCD VO (contrast) | GND, as tested in this build |
| LCD RW | GND |

LCD power and backlight connections must match the LCD module's requirements. Connect the external 5V supply ground to ESP32 GND (common ground). Never connect 5V to an ESP32 GPIO or the 3V3 pin.

## Software requirements

- Arduino IDE
- ESP32 board support package
- `ESP32Servo` library
- Arduino `LiquidCrystal` library (normally included with Arduino IDE)

## Upload instructions

1. Open `SmartParking.ino` in Arduino IDE.
2. Select the correct ESP32 board and COM port.
3. Install `ESP32Servo` if it is not already installed.
4. Upload the sketch.
5. Open Serial Monitor at **115200 baud**.

## Important notes

- The sketch assumes both IR sensors are active-LOW (they output LOW when detecting an object).
- The parking count starts at zero after every ESP32 restart; it is not stored in non-volatile memory.
- The servo angles are set to 80 degrees (open) and 150 degrees (closed). Confirm these angles are safe for the physical gate mechanism before operation.
- This is a prototype. Test the gate and sensors safely before using it with a real vehicle.

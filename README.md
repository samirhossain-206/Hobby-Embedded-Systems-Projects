# Hobby-Embedded-Systems-Projects
# Arduino & Embedded Projects Portfolio

This repository showcases a variety of Arduino and embedded systems projects, ranging from interactive games to smart sensor systems.

---

## 1. PWM Fan Control via Serial Input
- Controls a fan or motor speed using an NPN transistor and PWM.
- User inputs a digit (0–9) via Serial Monitor, mapped to PWM values (0–255).
- Provides real-time feedback of fan speed in Serial Monitor.

---

## 2. 7-Segment Dice Spinner
- Uses a single 7-segment display and push button.
- Pressing the button triggers a “spin” animation before displaying a random number (1–6).
- Smooth visual transitions implemented via segment mapping arrays.

---

## 3. LED Matrix Falling Pixel Game
- Built on an 8x8 MAX7219 LED matrix.
- Player controls a 3-pixel-wide platform with a joystick to avoid falling pixels.
- Includes stopwatch-based survival timer and win/lose conditions.
- Supports scrolling and static text display for messages.

---

## 4. 4-Digit Stopwatch with 74HC595 Shift Register
- 4-digit multiplexed display using a 74HC595 shift register.
- Start/stop/reset via single push button with debounce.
- Displays minutes:seconds up to 100 minutes.
- Uses precomputed segment byte patterns for fast display updates.

---

## 5. Servo Pan-Tilt Control with Wii Nunchuk
- Two servos controlled by Wii Nunchuk joystick input.
- Joystick X/Y mapped to servo angles (0–180°) for smooth pan/tilt control.
- Small delays used to prevent servo jitter.

---

## 6. Smart Obstacle Detection & Ambient Light System
- Combines ultrasonic sensor, photoresistor, push button, IR remote, and LCD display.
- Displays distance, luminosity, and settings on a 16x2 LCD.
- Warning/error LEDs dynamically respond to obstacle proximity.
- Supports cm/inch unit conversion stored in EEPROM.
- IR remote allows toggling units, LCD modes, and resetting settings.

---

## Skills Highlighted
- Embedded systems programming (Arduino/C++)
- Sensor integration: ultrasonic, photoresistor, joystick, IR remote
- Actuators: servo motors, LEDs, fans
- Display handling: 7-segment, 8x8 LED matrix, 16x2 LCD
- EEPROM memory and state persistence
- Debouncing, PWM, interrupts, and timing control

// For this code, I used the following library: https://github.com/madhephaestus/WiiChuck

#include <Servo.h>     // Library to control servo motors
#include <Wire.h>      // I2C communication library
#include <WiiChuck.h>  // Wii Nunchuk library by madhephaestus

// Create servo objects
Servo myservo1;  // Servo for pan
Servo myservo2;  // Servo for tilt

// Define Nunchuk
Accessory nunchuk;   // Nunchuk controller object

// Variables to store servo positions
int pos1 = 90;   // initial servo1 position (center)
int pos2 = 90;   // initial servo2 position (center)

void setup() {
  myservo1.attach(9);   // attach servo1 to pin 9
  myservo2.attach(10);  // attach servo2 to pin 10

  nunchuk.begin();  // initialize Nunchuk
  if (nunchuk.type == UnknownChuck) {
    nunchuk.type = NUNCHUCK;  // force Nunchuk mode if detection fails
  }

  // center both servos at start
  myservo1.write(pos1);
  myservo2.write(pos2);
  delay(15);  // small delay to let servos move
}

void loop() {
  nunchuk.readData();  // update Nunchuk values

  // Read joystick values from Nunchuk (0–255 range)
  int joyX = nunchuk.getJoyX();  // horizontal movement
  int joyY = nunchuk.getJoyY();  // vertical movement

  // Map joystick ranges to servo angles (0–180 degrees)
  pos1 = map(joyX, 212, 24, 0, 180);  // left to right mapping
  pos2 = map(joyY, 38, 220, 0, 180);  // up to down mapping

  // Move servos based on mapped values
  myservo1.write(pos1);  // move pan servo
  delay(15);             // wait for servo to reach position
  myservo2.write(pos2);  // move tilt servo
  delay(15);             // wait for servo to reach position
}

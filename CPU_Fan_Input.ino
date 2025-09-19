#define motorPin 11 // PWM-capable pin connected to the base of the NPN transistor to control motor/fan speed

void setup() {
  pinMode(motorPin, OUTPUT); // Set the motor pin as an output
  analogWrite(motorPin, 0);  // Start with fan off (PWM = 0)

  Serial.begin(9600);        // Start serial communication at 9600 baud
  // Without this, Serial functions like read() and println() won't work

  Serial.println("Enter a number between 0 and 9: "); // Instruction for user
}

void loop() {
  // Serial.available() checks how many bytes are waiting in the serial buffer
  // It's used to make sure we only read when there's something to read
  if (Serial.available()) {
    
    // Serial.read() reads one byte from the input buffer
    // Returns it as a char (character), like '5' (ASCII value 53)
    char ch = Serial.read();

    // Check if the character is between '0' and '9'
    // This is a safe way to make sure the user entered a valid digit
    if (ch >= '0' && ch <= '9') {
      
      int speed = ch - '0';

      // map() scales the input range (0–9) to the PWM range (0–255)
      // So speed 0 = 0 PWM (off), 9 = 255 PWM (full speed)
      analogWrite(motorPin, map(speed, 0, 9, 0, 255));

      // Optional: give feedback in Serial Monitor
      Serial.print("Fan speed set to level ");
      Serial.print(speed);
      Serial.print(" (PWM = ");
      Serial.print(map(speed, 0, 9, 0, 255));
      Serial.println(")");
    }
  }
}

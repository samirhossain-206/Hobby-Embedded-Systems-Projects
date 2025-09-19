#define motorPin 11              // PWM pin connected to the CPU fan
#define pushButton 5             // Pin connected to the push button
int state = 0;                   // Tracks the current fan speed state

void setup() {
  // Set the motor pin as an output
  pinMode(motorPin, OUTPUT);

  // Set the button pin as input with internal pull-up resistor enabled
  // This means the default state is HIGH, and pressing the button pulls it LOW
  pinMode(pushButton, INPUT_PULLUP);

  // Initially turn off the fan
  analogWrite(motorPin, 0);

  // Start serial communication (not used here, but useful for debugging if needed)
  Serial.begin(9600);
}

void loop() {
  // Check if the button is pressed (i.e., pin reads LOW)
  if (digitalRead(pushButton) == LOW) {
    
    // Cycle through fan speed settings based on the current state

    if (state == 0) {
      // Set fan to low speed (~33% PWM)
      analogWrite(motorPin, map(3, 0 , 9, 0, 255));
      state = 1;

    } else if (state == 1){
      // Set fan to medium speed (~66% PWM)
      analogWrite(motorPin, map(6, 0 , 9, 0, 255));
      state = 2;

    } else if (state == 2){
      // Set fan to high speed (100% PWM)
      analogWrite(motorPin, map(9, 0 , 9, 0, 255));
      state = 3;

    } else if (state == 3){
      // Turn off the fan
      analogWrite(motorPin, 0);
      state = 0;
    }

    // Delay to handle debounce and prevent rapid multiple state changes
    delay(1000);
  }
}

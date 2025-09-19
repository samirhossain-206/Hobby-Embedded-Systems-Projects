//REMEMBER YOUR DISPLAY IS COMMON CATHODE

// In this code, I used the following libraries:
// https://github.com/thomasfredericks/Bounce2
// https://github.com/RobTillaart/Stopwatch_RT

#include <StopWatch.h>   // Library to handle stopwatch functionality
#include <Bounce2.h>     // Library to handle button debouncing

// Control pins for selecting which digit is active (4 digits total)
int displayPins[] = {10, 11, 12, 13};
// Global variables for holding the 4 digits to be displayed
int num1, num2, num3, num4;
int displayValue = 0; // Stores total seconds elapsed for display

// Start/Stop/Reset Button
#define buttonPin 5
// Instantiate Bounce object for debouncing button input
Bounce debouncer = Bounce();
unsigned long buttonPressTimeStamp; // Records when the button was pressed

// Shift register control pins (74HC595)
#define latchPin 8   // Latch pin (tells the chip when to update outputs)
#define clockPin 7   // Clock pin (shifts the data in)
#define dataPin 6    // Data pin (serial data line)

// Values for seven segment display
byte leds = 0;
byte digitVals[10]; // Stores byte patterns for digits 0–9

// Create stopwatch objects
StopWatch SW_secs(StopWatch::SECONDS); // Stopwatch measuring in seconds
StopWatch SW_millis; // Stopwatch measuring in milliseconds (default)

// Segment ON/OFF mappings for each digit 0–9
// Each row = {a, b, c, d, e, f, g, .}
byte digits[10][8] = {
  { 1, 1, 1, 1, 1, 1, 0, 0}, // 0
  { 0, 1, 1, 0, 0, 0, 0, 0}, // 1
  { 1, 1, 0, 1, 1, 0, 1, 0}, // 2
  { 1, 1, 1, 1, 0, 0, 1, 0}, // 3
  { 0, 1, 1, 0, 0, 1, 1, 0}, // 4
  { 1, 0, 1, 1, 0, 1, 1, 0}, // 5
  { 1, 0, 1, 1, 1, 1, 1, 0}, // 6
  { 1, 1, 1, 0, 0, 0, 0, 0}, // 7
  { 1, 1, 1, 1, 1, 1, 1, 0}, // 8
  { 1, 1, 1, 1, 0, 1, 1, 0}  // 9
};

void updateDisplay(int digit1, int digit2, int digit3, int digit4) {
  // Refresh the 4-digit display one digit at a time (multiplexing)

  // Turn ON only digit 1
  digitalWrite(displayPins[0], LOW);   // LOW = ON for common cathode
  digitalWrite(displayPins[1], HIGH);
  digitalWrite(displayPins[2], HIGH);
  digitalWrite(displayPins[3], HIGH);
  setSegments(digit1);
  delay(2);

  // Turn ON only digit 2
  digitalWrite(displayPins[0], HIGH);
  digitalWrite(displayPins[1], LOW);
  digitalWrite(displayPins[2], HIGH);
  digitalWrite(displayPins[3], HIGH);
  setSegments(digit2);
  delay(2);

  // Turn ON only digit 3
  digitalWrite(displayPins[0], HIGH);
  digitalWrite(displayPins[1], HIGH);
  digitalWrite(displayPins[2], LOW);
  digitalWrite(displayPins[3], HIGH);
  setSegments(digit3);
  delay(2);

  // Turn ON only digit 4
  digitalWrite(displayPins[0], HIGH);
  digitalWrite(displayPins[1], HIGH);
  digitalWrite(displayPins[2], HIGH);
  digitalWrite(displayPins[3], LOW);
  setSegments(digit4);
  delay(2);
}

void setSegments(int n) {
  // Send the precomputed bit pattern for digit n to the shift register
  digitalWrite(latchPin, LOW);                 // Start updating outputs
  shiftOut(dataPin, clockPin, LSBFIRST, digitVals[n]); // Send 8 bits
  digitalWrite(latchPin, HIGH);                // Apply changes
}

// Restart stopwatch, with option to start counting immediately
void startOver(bool startCount) {
  // Reset stopwatch counters
  displayValue = 0;
  SW_secs.reset();
  SW_millis.reset();
  if (startCount) {
    // Automatically restart
    SW_secs.start();
    SW_millis.start();
  } else {
    // Do not restart and reset digits to 0
    num1 = 0;
    num2 = 0;
    num3 = 0;
    num4 = 0;
  }
}

void setDigitVals() {
  // Precompute byte patterns for digits 0–9
  for (int j = 0; j < 10; j++) {
    byte leds = 0;
    for (int i = 0; i < 8; i++) {
      // If segment is ON, set corresponding bit
      if (digits[j][i] == 1) {
        bitSet(leds, 7 - i);   // Store at bit position (reversed order)
      } else {
        bitClear(leds, 7 - i); // Otherwise clear it
      }
    }
    digitVals[j] = leds;       // Save the byte pattern
  }
}

void setup() {
  // Configure digit select pins as outputs
  for (int i = 0; i < 4; i++) {
    pinMode(displayPins[i], OUTPUT);
  }   
  // Turn all digits OFF initially (HIGH = OFF for common cathode)
  for (int i = 0; i < 4; i++) {
    digitalWrite(displayPins[i], HIGH);
  }
  Serial.begin(115200);
  
  // Setup debouncer for button input
  debouncer.attach(buttonPin);
  debouncer.interval(5); // Debounce interval in ms

  // Initialize display digits to 0
  num1=0; num2=0; num3=0; num4=0;

  // Configure shift register and button pins
  pinMode(latchPin, OUTPUT);
  pinMode(clockPin, OUTPUT);
  pinMode(dataPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);

  // Generate segment patterns for digits 0–9
  setDigitVals();
  // Initialize stopwatch value
  displayValue = 0;
}

void loop() {
  // Check for button input (start/stop/reset)

  // Update button state with debounce
  debouncer.update();

  // If button pressed (falling edge detected)
  if ( debouncer.fell()  ) {
    buttonPressTimeStamp = millis(); // Record press time
    if (SW_secs.isRunning()) {
      // Stop stopwatch if running
      SW_secs.stop();
      SW_millis.stop();
    } else {
      // Start stopwatch if stopped
      SW_secs.start();
      SW_millis.start();
    }
  }

  // If button released (rising edge detected)
  if ( debouncer.rose()) {
    // Check if button was held for more than 2 seconds
    if (millis() - buttonPressTimeStamp > 2000) {
      // Reset stopwatch completely
      startOver(false);
    }
  }

  // Update display once every second
  if ( SW_secs.elapsed() == (displayValue + 1)) {
    displayValue++;
    // Limit stopwatch to 100 minutes (6000 seconds)
    if (displayValue == 6000) {
      // Reset and start over after 100 mins
      startOver(true);
    }
    // Break down total seconds into 4 display digits
    num1 = (displayValue / 60) / 10;   // Tens of minutes
    num2 = (displayValue / 60) % 10;   // Minutes
    num3 = (displayValue % 60) / 10;   // Tens of seconds
    num4 = (displayValue % 60) % 10;   // Seconds
  }

  // Refresh the display with current digits
  updateDisplay(num1, num2, num3, num4);
}
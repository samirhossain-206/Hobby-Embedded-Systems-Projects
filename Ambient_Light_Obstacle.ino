#include <LiquidCrystal.h>   // Library for LCD display
#include <IRremote.h>        // Library for IR remote control
#include <EEPROM.h>          // Library to read/write EEPROM memory

#define IR_RECEIVE_PIN 5     // Pin connected to IR receiver

#define ECHO_PIN 3           // Ultrasonic sensor echo pin
#define TRIGGER_PIN 4        // Ultrasonic sensor trigger pin

#define WARNING_LED_PIN 11   // LED to indicate warning
#define ERROR_LED_PIN 12     // LED to indicate error/lock
#define LIGHT_LED_PIN 10     // LED controlled by luminosity sensor

#define BUTTON_PIN 2         // Push button pin

#define PHOTORESISTOR_PIN A0 // Photoresistor pin for measuring luminosity

// LCD pin configuration
#define LCD_RS_PIN A5
#define LCD_E_PIN A4
#define LCD_D4_PIN 6
#define LCD_D5_PIN 7
#define LCD_D6_PIN 8
#define LCD_D7_PIN 9

// Distances in cm
#define LOCK_DISTANCE 10.0    // Lock system if obstacle < 10 cm
#define WARNING_DISTANCE 50.0 // Trigger warning if obstacle < 50 cm

// IR remote button codes
#define IR_BUTTON_PLAY 64
#define IR_BUTTON_OFF  69
#define IR_BUTTON_EQ   25
#define IR_BUTTON_UP   9
#define IR_BUTTON_DOWN 7

// Distance units
#define DISTANCE_UNIT_CM 0
#define DISTANCE_UNIT_IN 1
#define CM_TO_INCHES 0.393701  // Conversion factor
#define EEPROM_ADDRESS_DISTANCE_UNIT 50 // EEPROM address to store unit setting

// LCD display modes
#define LCD_MODE_DISTANCE 0
#define LCD_MODE_SETTINGS 1
#define LCD_MODE_LUMINOSITY 2

// LCD object
LiquidCrystal lcd(LCD_RS_PIN, LCD_E_PIN, LCD_D4_PIN,
                  LCD_D5_PIN, LCD_D6_PIN, LCD_D7_PIN);

// Ultrasonic timing variables
unsigned long lastTimeUltrasonicTrigger = millis();
unsigned long ultrasonicTriggerDelay = 60;

volatile unsigned long pulseInTimeBegin; // Time echo pulse started
volatile unsigned long pulseInTimeEnd;   // Time echo pulse ended
volatile bool newDistanceAvailable = false;

double previousDistance = 400.0; // Default max distance

// Warning LED blinking
unsigned long lastTimeWarningLEDBlinked = millis();
unsigned long warningLEDDelay = 500;
byte warningLEDState = LOW;

// Error LED blinking
unsigned long lastTimeErrorLEDBlinked = millis();
unsigned long errorLEDDelay = 300;
byte errorLEDState = LOW;

// Photoresistor reading
unsigned long lastTimeReadLuminosity = millis();
unsigned long readLuminosityDelay = 100;

// Button debouncing
unsigned long lastTimeButtonChanged = millis();
unsigned long buttonDebounceDelay = 50;
byte buttonState;

bool isLocked = false; // Lock state flag

int distanceUnit = DISTANCE_UNIT_CM; // Default unit is cm
int lcdMode = LCD_MODE_DISTANCE;     // Default LCD mode is distance

// Trigger ultrasonic sensor to send pulse
void triggerUltrasonicSensor()
{
  digitalWrite(TRIGGER_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIGGER_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIGGER_PIN, LOW);
}

// Calculate distance based on echo timing
double getUltrasonicDistance()
{
  double durationMicros = pulseInTimeEnd - pulseInTimeBegin;
  double distance = durationMicros / 58.0; // Convert to cm
  if (distance > 400.0) { // Ignore out-of-range readings
    return previousDistance;
  }
  // Apply smoothing (weighted average)
  distance = previousDistance * 0.6 + distance * 0.4;
  previousDistance = distance;
  return distance;
}

// Interrupt for echo pin to capture pulse start/end
void echoPinInterrupt()
{
  if (digitalRead(ECHO_PIN) == HIGH) { // Pulse started
    pulseInTimeBegin = micros();
  }
  else { // Pulse ended
    pulseInTimeEnd = micros();
    newDistanceAvailable = true;
  }
}

// Toggle error LED state
void toggleErrorLED()
{
  errorLEDState = (errorLEDState == HIGH) ? LOW : HIGH;
  digitalWrite(ERROR_LED_PIN, errorLEDState);
}

// Toggle warning LED state
void toggleWarningLED()
{
  warningLEDState = (warningLEDState == HIGH) ? LOW : HIGH;
  digitalWrite(WARNING_LED_PIN, warningLEDState);
}

// Adjust warning LED blink rate based on distance
void setWarningLEDBlinkRateFromDistance(double distance)
{
  warningLEDDelay = distance * 4; // closer = faster blink
}

// Lock system (obstacle too close)
void lock()
{
  if (!isLocked) {
    isLocked = true;
    warningLEDState = LOW;
    errorLEDState = LOW;
  }
}

// Unlock system (manual or remote action)
void unlock()
{
  if (isLocked) {
    isLocked = false;
    errorLEDState = LOW;
    digitalWrite(ERROR_LED_PIN, errorLEDState);
    lcd.clear();
  }
}

// Show distance on LCD
void printDistanceOnLCD(double distance)
{
  if (isLocked) { // Locked screen
    lcd.setCursor(0, 0);
    lcd.print("!!! Obstacle !!!     ");
    lcd.setCursor(0, 1);
    lcd.print("Press to unlock.   ");
  }
  else if (lcdMode == LCD_MODE_DISTANCE) { // Normal distance mode
    lcd.setCursor(0, 0);
    lcd.print("Dist: ");
    if (distanceUnit == DISTANCE_UNIT_IN) {
      lcd.print(distance * CM_TO_INCHES);
      lcd.print(" in       ");
    }
    else {
      lcd.print(distance);
      lcd.print(" cm     ");
    }
    
    lcd.setCursor(0, 1);
    if (distance > WARNING_DISTANCE) {
      lcd.print("No obstacle.         ");
    }
    else {
      lcd.print("!! Warning !!        ");
    }
  }
}

// Switch between cm and inches
void toggleDistanceUnit()
{
  if (distanceUnit == DISTANCE_UNIT_CM) {
    distanceUnit = DISTANCE_UNIT_IN;
  }
  else {
    distanceUnit = DISTANCE_UNIT_CM;
  }
  EEPROM.write(EEPROM_ADDRESS_DISTANCE_UNIT, distanceUnit);
}

// Cycle LCD through modes (distance, settings, luminosity)
void toggleLCDScreen(bool next)
{
  switch (lcdMode) {
    case LCD_MODE_DISTANCE:
      lcdMode = (next) ? LCD_MODE_SETTINGS : LCD_MODE_LUMINOSITY;
      break;
    case LCD_MODE_SETTINGS:
      lcdMode = (next) ? LCD_MODE_LUMINOSITY : LCD_MODE_DISTANCE;
      break;
    case LCD_MODE_LUMINOSITY:
      lcdMode = (next) ? LCD_MODE_DISTANCE : LCD_MODE_SETTINGS;
      break;
    default:
      lcdMode = LCD_MODE_DISTANCE;
  }

  lcd.clear();

  // Display settings instructions
  if (lcdMode == LCD_MODE_SETTINGS) {
    lcd.setCursor(0, 0);
    lcd.print("Press on OFF to");
    lcd.setCursor(0, 1);
    lcd.print("reset settings.");
  }
}

// Reset EEPROM settings to default
void resetSettingsToDefault()
{
  if (lcdMode == LCD_MODE_SETTINGS) {
    distanceUnit = DISTANCE_UNIT_CM;
    EEPROM.write(EEPROM_ADDRESS_DISTANCE_UNIT, distanceUnit);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Settings have");
    lcd.setCursor(0, 1);
    lcd.print("been reset.");
  }
}

// Handle IR remote commands
void handleIRCommand(long command)
{
  switch (command) {
    case IR_BUTTON_PLAY:
      unlock(); // Unlock system
      break;
    case IR_BUTTON_OFF:
      resetSettingsToDefault(); // Reset settings
      break;
    case IR_BUTTON_EQ:
      toggleDistanceUnit(); // Switch unit
      break;
    case IR_BUTTON_UP:
      toggleLCDScreen(true); // Next screen
      break;
    case IR_BUTTON_DOWN:
      toggleLCDScreen(false); // Previous screen
      break;
    default:
      // Do nothing for other buttons
      break;
  }
}

// Adjust LED brightness from photoresistor
void setLightLEDFromLuminosity(int luminosity)
{
  byte brightness = 255 - luminosity / 4; // Map sensor to PWM
  analogWrite(LIGHT_LED_PIN, brightness);
}

// Show luminosity on LCD
void printLuminosityOnLCD(int luminosity)
{
  if (!isLocked && lcdMode == LCD_MODE_LUMINOSITY) {
    lcd.setCursor(0, 0);
    lcd.print("Luminosity: ");
    lcd.print(luminosity);
    lcd.print("    ");
  }
}

void setup() {
  Serial.begin(115200);
  lcd.begin(16,2);  // Initialize LCD (16x2)
  IrReceiver.begin(IR_RECEIVE_PIN); // Start IR receiver
  pinMode(ECHO_PIN, INPUT);
  pinMode(TRIGGER_PIN, OUTPUT);
  pinMode(WARNING_LED_PIN, OUTPUT);
  pinMode(ERROR_LED_PIN, OUTPUT);
  pinMode(LIGHT_LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT);

  buttonState = digitalRead(BUTTON_PIN); // Initial button state

  // Attach interrupt for ultrasonic echo pin
  attachInterrupt(digitalPinToInterrupt(ECHO_PIN),
                  echoPinInterrupt,
                  CHANGE);

  // Load unit setting from EEPROM
  distanceUnit = EEPROM.read(EEPROM_ADDRESS_DISTANCE_UNIT);
  if (distanceUnit == 255) { // EEPROM empty
    distanceUnit = DISTANCE_UNIT_CM;
  }

  // Initial LCD message
  lcd.print("Initializing...");
  delay(1000);
  lcd.clear();
}

void loop() {
  unsigned long timeNow = millis();

  // Handle locked state
  if (isLocked) {
    // Blink LEDs when locked
    if (timeNow - lastTimeErrorLEDBlinked > errorLEDDelay) {
      lastTimeErrorLEDBlinked += errorLEDDelay;
      toggleErrorLED();
      toggleWarningLED();
    }

    // Check button press to unlock
    if (timeNow - lastTimeButtonChanged > buttonDebounceDelay) {
      byte newButtonState = digitalRead(BUTTON_PIN);
      if (newButtonState != buttonState) {
        lastTimeButtonChanged = timeNow;
        buttonState = newButtonState;
        if (buttonState == LOW) { // Released
          unlock();
        }
      }
    }
  }
  else {
    // Blink warning LED periodically
    if (timeNow - lastTimeWarningLEDBlinked > warningLEDDelay) {
      lastTimeWarningLEDBlinked += warningLEDDelay;
      toggleWarningLED();
    }
  }

  // Handle IR remote input
  if (IrReceiver.decode()) {
    IrReceiver.resume();
    long command = IrReceiver.decodedIRData.command;
    handleIRCommand(command);
  }

  // Trigger ultrasonic sensor at set interval
  if (timeNow - lastTimeUltrasonicTrigger > ultrasonicTriggerDelay) {
    lastTimeUltrasonicTrigger += ultrasonicTriggerDelay;
    triggerUltrasonicSensor();
  }

  // Process ultrasonic distance reading
  if (newDistanceAvailable) {
    newDistanceAvailable = false;
    double distance = getUltrasonicDistance();
    setWarningLEDBlinkRateFromDistance(distance);
    printDistanceOnLCD(distance);
    if (distance < LOCK_DISTANCE) {
      lock(); // Lock system if too close
    }
  }

  // Process photoresistor (luminosity) reading
  if (timeNow - lastTimeReadLuminosity > readLuminosityDelay) {
    lastTimeReadLuminosity += readLuminosityDelay;
    int luminosity = analogRead(PHOTORESISTOR_PIN);
    setLightLEDFromLuminosity(luminosity);
    printLuminosityOnLCD(luminosity);
  }
}

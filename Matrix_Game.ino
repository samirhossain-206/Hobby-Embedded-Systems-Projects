// The 3 libraries I used for this project:
// https://github.com/markruys/arduino-Max72xxPanel
// https://github.com/adafruit/Adafruit-GFX-Library
// https://github.com/RobTillaart/Stopwatch_RT

#include <SPI.h>              // SPI communication library (used for LED matrix)
#include <Adafruit_GFX.h>     // Graphics library (needed by Max72xxPanel)
#include <Max72xxPanel.h>     // Library to control MAX7219/7221 LED matrices
#include <StopWatch.h>        // Stopwatch library

int pinCS = 10;               // Chip Select pin for LED matrix
int horizontal_displays = 1;  // Number of LED matrices horizontally
int vertical_displays = 1;    // Number of LED matrices vertically

// Create matrix object with given CS pin and number of displays
Max72xxPanel matrix = Max72xxPanel(pinCS, horizontal_displays, vertical_displays);

const int pin_random = A0;    // Analog pin used to seed random numbers

const int wait = 300;         // Delay for falling pixels (ms)
const int length = 8;         // Length of arrays for coordinates

int x[length], y[length];     // Arrays for storing coordinates
int ptr, next_ptr;            // Index pointers

// Joystick variables
int matrix_x, matrix_y;       // Current joystick-controlled matrix position
int curr_matrix_x = 0;
int curr_matrix_y = 0;
int curr_fall_x = 0;          // Current falling pixel x
int curr_fall_y = 0;          // Current falling pixel y
int vertical, horizontal, select; // Raw joystick values
const int VERT = 0;           // Joystick vertical axis (A0)
const int HORIZ = 1;          // Joystick horizontal axis (A1)
const int SEL = A2;           // Joystick button (digital input)

// Create stopwatch object that counts in seconds
StopWatch SW_secs(StopWatch::SECONDS);
int timeToWin = 10;           // Time player needs to survive (seconds)

void setup() {
  matrix.setIntensity(4);     // Set LED matrix brightness (0–15)

  // Initialize position arrays to center of matrix
  for ( ptr = 0; ptr < length; ptr++ ) {
    x[ptr] = horizontal_displays * 8 / 2;
    y[ptr] = vertical_displays * 8 / 2;
  }
  next_ptr = 0;

  randomSeed(analogRead(pin_random)); // Seed random generator from floating analog pin

  pinMode(SEL, INPUT);        // Joystick button as input
  digitalWrite(SEL, HIGH);    // Enable pull-up on joystick button
  Serial.begin(115200);       // Serial monitor for debugging
  start_game();               // Start game timer
}

void loop() {
  play_game();                // Run main game loop
  if (SW_secs.elapsed() >= timeToWin) { // Check if player survived long enough
    winner();
  }
}

// Draws scrolling text across the LED matrix
void draw_scrolling_text(String text) {
  if (text.length() > 0) {
    int spacer = 1;           // Space between characters
    int width = 5 + spacer;   // Each char is 5 pixels wide
    for ( int i = 0 ; i < width * text.length() + width - 1 - spacer; i++ ) {
      matrix.fillScreen(0);   // Clear screen
      int letter = i / width; // Current letter index
      int x = (matrix.width() - 1) - i % width; // X position of char
      int y = (matrix.height() - 8) / 2;        // Center vertically

      // Draw letters in sequence
      while ( x + width - spacer >= 0 && letter >= 0 ) {
        if ( letter < text.length() ) {
          matrix.drawChar(x, y, text[letter], 1, 0, 1);
        }
        letter--;
        x -= width;
      }
      matrix.write();         // Update matrix
      delay(100);             // Control scroll speed
    }
  }
}

// Draws static text, one char at a time
void draw_text(String input) {
  if (input.length() > 0 ) {
    for (int i = 0; i < input.length(); i++) {
      matrix.fillScreen(0);                 // Clear screen
      matrix.drawChar(0, 0, input[i], 1, 0, 1); // Draw character
      matrix.write();                       // Update display
      delay(1000);                          // Hold character for 1s
      matrix.fillScreen(0);                 // Clear again
      matrix.write();
      delay(20);
    }
  }
}

// Handles the falling pixel logic
void play_game () {
  int y = random(0, 8);       // Pick random row for falling pixel
  for (int i = 0; i < 8; i++) {
    matrix.drawPixel(i, y, HIGH); // Light up falling pixel
    curr_fall_x = i;
    curr_fall_y = y;
    joystick_position();          // Update player’s position
    matrix.write();               // Update matrix
    delay(wait);                  // Control falling speed
    matrix.drawPixel(i, y, LOW);  // Turn off old pixel
    matrix.write();
    if (collision_occurence()) {  // Check for collision
      Serial.println("Hit");
      return;
    }
    if (i == 7) {                 // Pixel reached bottom
      game_over();
    }
  }
}

// Draws joystick-controlled "platform" on the matrix
void joystick_position() {
    vertical = analogRead(VERT);   // Read vertical axis
    horizontal = analogRead(HORIZ);// Read horizontal axis
    select = digitalRead(SEL);     // Read button press

    // Map joystick values to LED matrix grid (0–7)
    matrix_y = map(vertical, 5, 1018, 7, 0);
    matrix_x = map(horizontal, 1018, 5, 0, 7);

    // Remove old joystick pixels
    matrix.drawPixel(curr_matrix_x, curr_matrix_y, LOW);

    // Draw new joystick pixel
    matrix.drawPixel(matrix_x, matrix_y, HIGH);

    // Remove old extra pixels
    matrix.drawPixel(curr_matrix_x, curr_matrix_y-1, LOW);
    matrix.drawPixel(curr_matrix_x, curr_matrix_y+1, LOW);

    // Add new extra pixels (platform width = 3 pixels)
    matrix.drawPixel(matrix_x, matrix_y+1, HIGH);
    matrix.drawPixel(matrix_x, matrix_y-1, HIGH);

    // Update global position
    curr_matrix_x = matrix_x;
    curr_matrix_y = matrix_y;
}

// Start/reset stopwatch
void start_game() {
  SW_secs.reset();
  SW_secs.start();
}

// Winning condition
void winner() {
  Serial.println("WIN");
  draw_text("Win");      // Show win message
  start_game();         // Restart timer
}

// Game over condition
void game_over() {
  Serial.println("LOOSE");
  draw_text("Loose");    // Show lose message
  start_game();
}

// Check if falling pixel hits platform
boolean collision_occurence() {
  return ( ((curr_matrix_x == curr_fall_x) || (curr_matrix_x == curr_fall_x+1)) &&
           ((curr_matrix_y == curr_fall_y) || 
            (curr_matrix_y+1 == curr_fall_y) ||
            (curr_matrix_y-1 == curr_fall_y)) );
}

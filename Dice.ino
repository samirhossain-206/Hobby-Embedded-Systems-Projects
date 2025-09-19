#define button_pin 9

int segment_pins[] = { 2, 3, 4, 5, 6, 7, 8 };

int digits[10][8]{
  // a, b, c, d, e, f, g, .
  { 1, 1, 1, 1, 1, 1, 0, 0 },  // 0
  { 0, 1, 1, 0, 0, 0, 0, 0 },  // 1
  { 1, 1, 0, 1, 1, 0, 1, 0 },  // 2
  { 1, 1, 1, 1, 0, 0, 1, 0 },  // 3
  { 0, 1, 1, 0, 0, 1, 1, 0 },  // 4
  { 1, 0, 1, 1, 0, 1, 1, 0 },  // 5
  { 1, 0, 1, 1, 1, 1, 1, 0 },  // 6
  { 1, 1, 1, 0, 0, 0, 0, 0 },  // 7
  { 1, 1, 1, 1, 1, 1, 1, 0 },  // 8
  { 1, 1, 1, 1, 0, 1, 1, 0 }   // 9
};

int spin_digits[6][8]{
  { 1, 0, 0, 0, 0, 0, 0, 0 },  // a
  { 0, 1, 0, 0, 0, 0, 0, 0 },  // b
  { 0, 0, 1, 0, 0, 0, 0, 0 },  // c
  { 0, 0, 0, 1, 0, 0, 0, 0 },  // d
  { 0, 0, 0, 0, 1, 0, 0, 0 },  // e
  { 0, 0, 0, 0, 0, 1, 0, 0 },  // f

};

void segment_display(int num) {
  for (int i = 0; i < 8; i++) {
    digitalWrite(segment_pins[i], digits[num][i]);
  }
}

void roll_function() {
  int roll_dice = random(1, 7);
  segment_display(roll_dice);
}

void spin() {
  for (int j = 0; j < 6; j++) {
    for (int i = 0; i < 8; i++) {
      digitalWrite(segment_pins[i], spin_digits[j][i]);
    }
    delay(250);
  }
}

void setup() {
  for (int i = 0; i < 8; i++) {
    pinMode(segment_pins[i], OUTPUT);
    digitalWrite(segment_pins[i], LOW);
  }
  pinMode(button_pin, INPUT_PULLUP);
}

void loop() {
  if (digitalRead(button_pin) == LOW) {
    spin();
    roll_function();
    delay(250);
  }
}

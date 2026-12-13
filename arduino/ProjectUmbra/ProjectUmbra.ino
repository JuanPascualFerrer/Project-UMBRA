// Project UMBRA - Arduino UNO. Set to 0 only for a test without the remote.
#define USE_IR 1

#if USE_IR
#include <IRremote.hpp>
#endif

const byte lidPin = 2, irPin = 3, trigPin = 7, echoPin = 8;

// From left to right the buttons are Sun, Moon and Star.
const byte buttons[] = {4, 5, 6};
const byte code[] = {1, 2, 3, 1};
const byte lightPin = A0;

const unsigned long roundMs = 180000UL;

int darkLimit = 90, target = 12;
int light = 0, distance10 = -1;

// 0 standby, 1 light, 2 distance, 3 symbols,
// 4 won, 5 lid opened early, 6 timeout.
byte stage = 0, stepIndex = 0, hints = 0;

unsigned int mistakes = 0;

bool holding = false, hint = false, lidOpen = true;

unsigned long started, holdStart, lastRead, lastReport;

char command[10];
byte lengthUsed = 0;
bool overflowed = false;

// The lid and buttons connect to ground when closed.
void setup() {
  Serial.begin(9600);

  pinMode(lidPin, INPUT_PULLUP);

  for (byte i = 0; i < 3; i++) {
    pinMode(buttons[i], INPUT_PULLUP);
  }

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);

#if USE_IR
  IrReceiver.begin(irPin, false);
#endif
}

// Check if the game is running.
bool playing() {
  return stage >= 1 && stage <= 3;
}

// Change the current puzzle.
void changeStage(byte next) {
  stage = next;
  holding = false;
  hint = false;

  digitalWrite(LED_BUILTIN, stage == 4 ? HIGH : LOW);
}

// Check if the player opens the lid.
void checkLid() {
  static int previous = HIGH;
  static unsigned long changed = 0;

  int reading = digitalRead(lidPin);

  if (reading != previous) {
    previous = reading;
    changed = millis();
  }

  if (millis() - changed >= 50) {
    lidOpen = reading == HIGH;
  }

  if (playing() && lidOpen) {
    changeStage(5);
  }
}

// Calculate the remaining time.
// Each hint costs 10 seconds.
unsigned long remaining() {
  if (stage == 0) return roundMs;

  unsigned long elapsed = millis() - started + hints * 10000UL;

  return elapsed >= roundMs ? 0 : roundMs - elapsed;
}

// Process commands received from Node-RED.
void handleCommand() {

  if (!strcmp(command, "RESET")) {
    stepIndex = 0;
    hints = 0;
    mistakes = 0;

    changeStage(0);
  }

  else if (!strcmp(command, "START")) {

    if (stage == 0 && !lidOpen && digitalRead(lidPin) == LOW) {
      started = millis();
      changeStage(1);
    }
  }

  else if ((command[0] == 'L' || command[0] == 'D') &&
           lengthUsed >= 2 && lengthUsed <= 5) {

    for (byte i = 1; i < lengthUsed; i++) {
      if (!isDigit(command[i])) return;
    }

    int value = atoi(command + 1);

    if (command[0] == 'L' && value >= 1 && value <= 1023) {
      darkLimit = value;
    }

    else if (command[0] == 'D' && value >= 5 && value <= 40) {
      target = value;
    }

    else {
      return;
    }

    holding = false;
  }
}

// Read USB commands until a new line arrives.
void readCommands() {

  while (Serial.available()) {

    char c = Serial.read();

    if (c == '\n') {
      command[lengthUsed] = 0;

      if (!overflowed) {
        handleCommand();
      }

      lengthUsed = 0;
      overflowed = false;
    }

    else if (c != '\r') {

      if (lengthUsed < sizeof(command) - 1) {
        command[lengthUsed++] = c;
      }

      else {
        overflowed = true;
      }
    }
  }
}

// Allow one hint per puzzle.
void checkRemote() {

#if USE_IR

  if (IrReceiver.decode()) {

    if (IrReceiver.decodedIRData.protocol == NEC &&
        playing() && !hint) {

      hint = true;
      hints++;

      Serial.println(F("HINT ACTIVATED"));
    }

    IrReceiver.resume();
  }

#endif
}

// Measure the distance in millimetres.
int readDistance() {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  unsigned long duration = pulseIn(echoPin, HIGH, 25000UL);

  // The sound travels to the hand and back.
  int mm = (duration * 343UL + 1000) / 2000;

  if (mm < 20 || mm > 4000) {
    return -1;
  }

  return mm;
}

// Read both sensors and check the first two puzzles.
void checkSensors() {

  light = analogRead(lightPin);
  distance10 = readDistance();

  if (stage != 1 && stage != 2) return;

  bool correct = light < darkLimit;

  // Puzzle 2 - The Threshold.
  if (stage == 2) {

    static byte good = 0;
    static byte missed = 0;

    if (!holding) {
      good = 0;
      missed = 0;
    }

    // Allow a margin of 4 cm.
    if (distance10 >= 0 &&
        abs(distance10 - 10 * target) <= 40) {

      holding = true;
      missed = 0;
      good++;

      // Complete the puzzle after 15 valid readings.
      if (good >= 15) {
        changeStage(3);
      }
    }

    else if (holding && ++missed >= 3) {
      holding = false;
      mistakes++;
    }

    return;
  }

  // Puzzle 1 - The Watcher.
  if (!correct) {

    if (holding) {
      mistakes++;
    }

    holding = false;
  }

  else if (!holding) {
    holdStart = millis();
    holding = true;
  }

  // Keep the light sensor covered for 3 seconds.
  else if (millis() - holdStart >= 3000) {
    changeStage(stage + 1);
  }
}

// Puzzle 3 - The Message.
void checkButtons() {

  static byte previous = 0;
  static byte stable = 0;
  static unsigned long changed = 0;

  byte key = 0;

  for (byte i = 0; i < 3; i++) {

    if (digitalRead(buttons[i]) == LOW) {
      key = key == 0 ? i + 1 : 4;
    }
  }

  if (key != previous) {
    previous = key;
    changed = millis();
  }

  // Button debounce.
  if (millis() - changed < 40 || stable == key) {
    return;
  }

  bool released = stable == 0;
  stable = key;

  if (!released || key == 0 || stage != 3) {
    return;
  }

  // Check the button sequence.
  if (key == code[stepIndex]) {

    stepIndex++;

    if (stepIndex == 4) {
      changeStage(4);
    }
  }

  else {
    stepIndex = 0;
    mistakes++;
  }
}

// Send sensor readings and game information to Node-RED.
void report() {

  static int seconds = 180;

  if (playing() || stage == 0 || stage == 6) {
    seconds = (remaining() + 999) / 1000;
  }

  Serial.print(F("DATA,"));

  Serial.print(light);
  Serial.print(',');

  Serial.print(distance10);
  Serial.print(',');

  Serial.print(stage);
  Serial.print(',');

  Serial.print(seconds);
  Serial.print(',');

  Serial.print(stepIndex);
  Serial.print(',');

  Serial.print(lidOpen);
  Serial.print(',');

  Serial.print(darkLimit);
  Serial.print(',');

  Serial.print(target);
  Serial.print(',');

  Serial.print(hints);
  Serial.print(',');

  Serial.print(hint);
  Serial.print(',');

  Serial.print(mistakes);
  Serial.print(',');

  Serial.println(holding);
}

// Main game loop.
void loop() {

  checkLid();
  readCommands();
  checkRemote();

  // Check if the player runs out of time.
  if (playing() && remaining() == 0) {
    changeStage(6);
  }

  checkButtons();

  // Read sensors every 100 milliseconds.
  if (millis() - lastRead >= 100) {
    lastRead = millis();
    checkSensors();
  }

  // Send data every 250 milliseconds.
  if (millis() - lastReport >= 250) {
    lastReport = millis();
    report();
  }
}
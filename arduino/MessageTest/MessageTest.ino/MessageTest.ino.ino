const int sunPin = 4;
const int moonPin = 5;
const int starPin = 6;
const int ledPin = LED_BUILTIN;

int step = 0;
int lastReading = 0;
int stableButton = 0;

unsigned long changeTime = 0;

bool solved = false;
bool waitingRelease = false;

void setup() {
  pinMode(sunPin, INPUT_PULLUP);
  pinMode(moonPin, INPUT_PULLUP);
  pinMode(starPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);

  digitalWrite(ledPin, LOW);

  Serial.begin(9600);
  Serial.println("EVENT,MESSAGE_READY");
}

int getButton() {
  bool sun = digitalRead(sunPin) == LOW;
  bool moon = digitalRead(moonPin) == LOW;
  bool star = digitalRead(starPin) == LOW;

  // Pressing several buttons together is invalid.
  if ((sun && moon) || (sun && star) || (moon && star)) {
    return 4;
  }

  if (sun) {
    return 1;
  }

  if (moon) {
    return 2;
  }

  if (star) {
    return 3;
  }

  return 0;
}

void checkSequence(int button) {
  bool correct = false;

  if (step == 0 && button == 1) {
    correct = true;
  } else if (step == 1 && button == 2) {
    correct = true;
  } else if (step == 2 && button == 3) {
    correct = true;
  } else if (step == 3 && button == 1) {
    correct = true;
  }

  if (correct) {
    step++;

    Serial.print("MESSAGE,STEP,");
    Serial.println(step);

    if (step == 4) {
      solved = true;
      digitalWrite(ledPin, HIGH);
      Serial.println("EVENT,MESSAGE_SOLVED");
    }
  } else {
    step = 0;
    Serial.println("EVENT,MESSAGE_WRONG");
  }
}

void loop() {
  int button = getButton();

  // Detect changes in the button reading.
  if (button != lastReading) {
    changeTime = millis();
    lastReading = button;
  }

  // Wait for a stable reading.
  if (millis() - changeTime >= 40) {
    if (button != stableButton) {
      stableButton = button;

      if (button == 0) {
        waitingRelease = false;
      } else if (!waitingRelease && !solved) {
        waitingRelease = true;
        checkSequence(button);
      }
    }
  }
}
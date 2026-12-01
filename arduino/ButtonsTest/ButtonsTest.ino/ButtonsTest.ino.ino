const int sunPin = 4;
const int moonPin = 5;
const int starPin = 6;

int lastReading = 0;
int stableButton = 0;

unsigned long changeTime = 0;

void setup() {
  pinMode(sunPin, INPUT_PULLUP);
  pinMode(moonPin, INPUT_PULLUP);
  pinMode(starPin, INPUT_PULLUP);

  Serial.begin(9600);
  Serial.println("Buttons ready");
}

int getButton() {
  if (digitalRead(sunPin) == LOW) {
    return 1;
  }

  if (digitalRead(moonPin) == LOW) {
    return 2;
  }

  if (digitalRead(starPin) == LOW) {
    return 3;
  }

  return 0;
}

void loop() {
  int button = getButton();

  // Restart the timer whenever the reading changes.
  if (button != lastReading) {
    changeTime = millis();
    lastReading = button;
  }

  // Accept the change after 40 milliseconds without bouncing.
  if (millis() - changeTime >= 40) {
    if (button != stableButton) {
      stableButton = button;

      if (button == 1) {
        Serial.println("BUTTON,SUN");
      } else if (button == 2) {
        Serial.println("BUTTON,MOON");
      } else if (button == 3) {
        Serial.println("BUTTON,STAR");
      }
    }
  }
}
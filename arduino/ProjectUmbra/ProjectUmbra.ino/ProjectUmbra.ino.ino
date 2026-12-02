const int lightPin = A0;
const int trigPin = 7;
const int echoPin = 8;

const int sunPin = 4;
const int moonPin = 5;
const int starPin = 6;
const int ledPin = LED_BUILTIN;

unsigned long lastPrintTime = 0;

// Game settings
int darkLimit = 150;
float minDistance = 10;
float maxDistance = 14;

// 1 = light, 2 = distance, 3 = buttons, 4 = completed
int stage = 1;
int step = 0;

// Sensor timers
unsigned long lastReading = 0;
unsigned long startTime = 0;
bool counting = false;

// Button handling
int lastButton = 0;
int stableButton = 0;
unsigned long changeTime = 0;
bool waitingRelease = false;

void setup() {
  pinMode(lightPin, INPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(sunPin, INPUT_PULLUP);
  pinMode(moonPin, INPUT_PULLUP);
  pinMode(starPin, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);

  digitalWrite(trigPin, LOW);
  digitalWrite(ledPin, LOW);

  Serial.begin(9600);
  Serial.println("STAGE,1");
}

float getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration = pulseIn(echoPin, HIGH, 25000);
  float distance = duration * 0.0343 / 2;

  if (duration == 0 || distance < 2 || distance > 400) {
    return -1;
  }

  return distance;
}

int getButton() {
  bool sun = digitalRead(sunPin) == LOW;
  bool moon = digitalRead(moonPin) == LOW;
  bool star = digitalRead(starPin) == LOW;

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
      stage = 4;
      digitalWrite(ledPin, HIGH);

      Serial.println("STAGE,4");
      Serial.println("EVENT,GAME_WON");
    }
  } else {
    step = 0;
    Serial.println("EVENT,MESSAGE_WRONG");
  }
}

void checkButtons() {
  int button = getButton();

  if (button != lastButton) {
    changeTime = millis();
    lastButton = button;
  }

  if (millis() - changeTime >= 40) {
    if (button != stableButton) {
      stableButton = button;

      if (button == 0) {
        waitingRelease = false;
      } else if (!waitingRelease) {
        waitingRelease = true;

        // Only accept the sequence during stage 3.
        if (stage == 3) {
          checkSequence(button);
        }
      }
    }
  }
}

void checkSensors() {
  int light = analogRead(lightPin);
  float distance = getDistance();
  float lightPercent = light * 100.0 / 1023.0;

  if (millis() - lastPrintTime >= 1000) {
    lastPrintTime = millis();

    Serial.print("LIGHT,");
    Serial.print(light);
    Serial.print(",");
    Serial.println(lightPercent, 1);

    if (distance == -1) {
      Serial.println("DISTANCE,INVALID");
    } else {
      Serial.print("DISTANCE,");
      Serial.println(distance, 1);
    }
  }

  bool correct = false;

  if (stage == 1) {
    correct = light < darkLimit;
  } else if (stage == 2) {
    correct = distance >= minDistance &&
              distance <= maxDistance;
  } else {
    return;
  }

  if (correct) {
    if (!counting) {
      startTime = millis();
      counting = true;
      Serial.println("EVENT,HOLD_STARTED");
    }

    if (millis() - startTime >= 3000) {
      counting = false;
      stage++;

      Serial.print("STAGE,");
      Serial.println(stage);
    }
  } else {
    if (counting) {
      Serial.println("EVENT,HOLD_INTERRUPTED");
    }

    counting = false;
  }
}

void loop() {
  checkButtons();

  if (millis() - lastReading >= 100) {
    lastReading = millis();
    checkSensors();
  }
}
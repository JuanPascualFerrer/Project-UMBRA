const int lidPin = 2;

int lastReading = HIGH;
int lidState = -1;

unsigned long changeTime = 0;

void setup() {
  pinMode(lidPin, INPUT_PULLUP);
  Serial.begin(9600);
}

void loop() {
  int reading = digitalRead(lidPin);

  // Restart the timer when the contact changes.
  if (reading != lastReading) {
    lastReading = reading;
    changeTime = millis();
  }

  // Accept the state after 50 milliseconds without changes.
  if (millis() - changeTime >= 50) {
    if (reading != lidState) {
      lidState = reading;

      if (lidState == LOW) {
        Serial.println("LID,CLOSED");
      } else {
        Serial.println("LID,OPEN");
      }
    }
  }
}
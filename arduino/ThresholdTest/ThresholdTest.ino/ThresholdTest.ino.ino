const int trigPin = 7;
const int echoPin = 8;
const int ledPin = LED_BUILTIN;

unsigned long lastReading = 0;
unsigned long startTime = 0;

bool counting = false;
bool solved = false;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);

  digitalWrite(trigPin, LOW);
  digitalWrite(ledPin, LOW);

  Serial.begin(9600);
}

float getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Wait up to 25 milliseconds for the echo.
  unsigned long duration = pulseIn(echoPin, HIGH, 25000);

  float distance = duration * 0.0343 / 2;

  // Return -1 if the reading is invalid.
  if (duration == 0 || distance < 2 || distance > 400) {
    return -1;
  }

  return distance;
}

void loop() {
  // Take a reading every 100 milliseconds.
  if (millis() - lastReading >= 100) {
    lastReading = millis();

    float distance = getDistance();

    if (distance == -1) {
      Serial.println("DISTANCE,INVALID");
    } else {
      Serial.print("DISTANCE,");
      Serial.println(distance, 1);
    }

    if (!solved) {
      if (distance >= 10 && distance <= 14) {

        // Start counting when the hand enters the range.
        if (!counting) {
          startTime = millis();
          counting = true;
          Serial.println("EVENT,THRESHOLD_TIMING");
        }

        // Complete the puzzle after 3 seconds.
        if (millis() - startTime >= 3000) {
          solved = true;
          digitalWrite(ledPin, HIGH);
          Serial.println("EVENT,THRESHOLD_SOLVED");
        }

      } else {
        // Leaving the range or losing the reading resets the timer.
        if (counting) {
          Serial.println("EVENT,THRESHOLD_INTERRUPTED");
        }

        counting = false;
      }
    }
  }
}
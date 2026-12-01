const byte TRIGGER_PIN = 7;
const byte ECHO_PIN = 8;

const unsigned long SAMPLE_INTERVAL_MS = 100;
const unsigned long ECHO_TIMEOUT_US = 25000;

unsigned long lastSampleTime = 0;

void setup() {
  pinMode(TRIGGER_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIGGER_PIN, LOW);

  Serial.begin(9600);
}

float readDistanceCm() {
  // Send a short pulse to start the measurement.
  digitalWrite(TRIGGER_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIGGER_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIGGER_PIN, LOW);

  // Wait for the echo, with a maximum wait of 25 ms.
  unsigned long duration =
      pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT_US);

  if (duration == 0) {
    return -1.0;
  }

  // Sound travels to the object and back, so divide by two.
  float distanceCm = duration * 0.0343 / 2.0;

  if (distanceCm < 2.0 || distanceCm > 400.0) {
    return -1.0;
  }

  return distanceCm;
}

void sendDistanceReading(float distanceCm) {
  if (distanceCm < 0) {
    Serial.println("DISTANCE,INVALID");
    return;
  }

  Serial.print("DISTANCE,");
  Serial.println(distanceCm, 1);
}

void loop() {
  unsigned long currentTime = millis();

  if (currentTime - lastSampleTime >= SAMPLE_INTERVAL_MS) {
    lastSampleTime = currentTime;

    float distanceCm = readDistanceCm();
    sendDistanceReading(distanceCm);
  }
}
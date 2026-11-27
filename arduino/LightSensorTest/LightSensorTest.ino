const byte LIGHT_SENSOR_PIN = A0;
const unsigned long SAMPLE_INTERVAL_MS = 200;

unsigned long lastSampleTime = 0;

void setup() {
  Serial.begin(9600);
  pinMode(LIGHT_SENSOR_PIN, INPUT);
}

void sendLightReading() {
  int rawValue = analogRead(LIGHT_SENSOR_PIN);

  // Percentage of the ADC range, not a measurement in lux.
  float lightPercent = rawValue * 100.0 / 1023.0;

  Serial.print("LIGHT,");
  Serial.print(rawValue);
  Serial.print(",");
  Serial.println(lightPercent, 1);
}

void loop() {
  unsigned long currentTime = millis();

  // Read the sensor every 200 ms without blocking the program.
  if (currentTime - lastSampleTime >= SAMPLE_INTERVAL_MS) {
    lastSampleTime = currentTime;
    sendLightReading();
  }
}
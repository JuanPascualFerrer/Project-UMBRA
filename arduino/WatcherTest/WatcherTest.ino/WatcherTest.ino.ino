const byte LIGHT_SENSOR_PIN = A0;
const byte STATUS_LED_PIN = LED_BUILTIN;

// Initial threshold for testing; dashboard control comes later.
const int DARK_THRESHOLD = 150;

const unsigned long REQUIRED_DARK_TIME_MS = 3000;
const unsigned long SAMPLE_INTERVAL_MS = 100;

unsigned long lastSampleTime = 0;
unsigned long darknessStartTime = 0;

bool darknessTimerRunning = false;
bool puzzleSolved = false;

void setup() {
  pinMode(LIGHT_SENSOR_PIN, INPUT);
  pinMode(STATUS_LED_PIN, OUTPUT);
  digitalWrite(STATUS_LED_PIN, LOW);

  Serial.begin(9600);
  Serial.println("EVENT,WATCHER_READY");
}

void updateWatcher(int rawValue, unsigned long currentTime) {
  // Once solved, the puzzle stays solved until the board resets.
  if (puzzleSolved) {
    return;
  }

  bool isDark = rawValue < DARK_THRESHOLD;

  if (!isDark) {
    if (darknessTimerRunning) {
      Serial.println("EVENT,WATCHER_INTERRUPTED");
    }

    darknessTimerRunning = false;
    return;
  }

  // Start timing when darkness is first detected.
  if (!darknessTimerRunning) {
    darknessStartTime = currentTime;
    darknessTimerRunning = true;
    Serial.println("EVENT,WATCHER_TIMING");
  }

  // Check for three uninterrupted seconds of darkness.
  if (currentTime - darknessStartTime >= REQUIRED_DARK_TIME_MS) {
    puzzleSolved = true;
    darknessTimerRunning = false;

    digitalWrite(STATUS_LED_PIN, HIGH);
    Serial.println("EVENT,WATCHER_SOLVED");
  }
}

void sendLightReading(int rawValue) {
  // Percentage of the ADC range, not lux.
  float lightPercent = rawValue * 100.0 / 1023.0;

  Serial.print("LIGHT,");
  Serial.print(rawValue);
  Serial.print(",");
  Serial.println(lightPercent, 1);
}

void loop() {
  unsigned long currentTime = millis();

  if (currentTime - lastSampleTime >= SAMPLE_INTERVAL_MS) {
    lastSampleTime = currentTime;

    int rawValue = analogRead(LIGHT_SENSOR_PIN);

    updateWatcher(rawValue, currentTime);
    sendLightReading(rawValue);
  }
}
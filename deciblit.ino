#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <math.h>

// ==========================================
// DECIBLIT - NOISE LEVEL INDICATOR
// ==========================================

// Change to 0x3F if your I2C scanner detects it.
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pin assignments
const int MIC_PIN    = A2;
const int GREEN_LED  = 9;
const int YELLOW_LED = 8;
const int RED_LED    = 10;
const int BUZZER     = 11;

// Set to true if an active buzzer is connected.
const bool USE_BUZZER = true;

// Noise thresholds
const float YELLOW_THRESHOLD = 60.0;
const float RED_THRESHOLD    = 70.0;
const float HYSTERESIS       = 1.0;

// Microphone sampling
const unsigned long WINDOW_MS = 125;
const int NUM_WINDOWS = 4;

// Placeholder calibration values
const int CAL_SIZE = 7;

const float rmsPoints[CAL_SIZE] = {
  2, 4, 7, 12, 20, 32, 51
};

const float dbPoints[CAL_SIZE] = {
  50, 55, 60, 65, 70, 75, 80
};

// 0 = Quiet, 1 = Moderate, 2 = Too loud
int noiseState = 0;

float lastRMS = 0;
float lastDB = 0;

// ==========================================
// SETUP
// ==========================================

void setup() {
  Serial.begin(115200);

  pinMode(MIC_PIN, INPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);

  // Use default ADC reference.
  // Leave AREF disconnected.
  analogReference(DEFAULT);

  // Initialize LCD
  Wire.begin();
  lcd.init();
  lcd.backlight();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("DECIBLIT SYSTEM");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");

  // Test LEDs
  digitalWrite(GREEN_LED, HIGH);
  delay(400);
  digitalWrite(GREEN_LED, LOW);

  digitalWrite(YELLOW_LED, HIGH);
  delay(400);
  digitalWrite(YELLOW_LED, LOW);

  digitalWrite(RED_LED, HIGH);
  delay(400);
  digitalWrite(RED_LED, LOW);

  lcd.setCursor(0, 1);
  lcd.print("System Ready    ");
  delay(1000);

  lcd.clear();

  Serial.println("==========================");
  Serial.println("     DECIBLIT SYSTEM");
  Serial.println("     System is ready.");
  Serial.println("==========================");
}

// ==========================================
// MAIN LOOP
// ==========================================

void loop() {
  float totalRMS = 0;

  for (int i = 0; i < NUM_WINDOWS; i++) {
    totalRMS += readMicrophoneRMS();
  }

  lastRMS = totalRMS / NUM_WINDOWS;
  lastDB = estimateDecibels(lastRMS);

  updateNoiseState(lastDB);
  updateLEDs();
  updateLCD();
  printSerialOutput();
}

// ==========================================
// MICROPHONE SAMPLING
// ==========================================

float readMicrophoneRMS() {
  unsigned long startTime = millis();
  unsigned long samples = 0;

  float sum = 0;
  float sumSquares = 0;

  while (millis() - startTime < WINDOW_MS) {
    int reading = analogRead(MIC_PIN);

    sum += reading;
    sumSquares += (float)reading * reading;
    samples++;
  }

  if (samples == 0) {
    return 0;
  }

  float mean = sum / samples;
  float variance = (sumSquares / samples)
                   - (mean * mean);

  if (variance < 0) {
    variance = 0;
  }

  return sqrt(variance);
}

// ==========================================
// ESTIMATED DECIBEL CONVERSION
// ==========================================

float estimateDecibels(float rms) {
  if (rms <= rmsPoints[0]) {
    return dbPoints[0];
  }

  if (rms >= rmsPoints[CAL_SIZE - 1]) {
    return dbPoints[CAL_SIZE - 1];
  }

  for (int i = 0; i < CAL_SIZE - 1; i++) {
    if (rms <= rmsPoints[i + 1]) {
      float fraction =
        (log10(rms) - log10(rmsPoints[i])) /
        (log10(rmsPoints[i + 1]) -
         log10(rmsPoints[i]));

      return dbPoints[i] +
             fraction * (dbPoints[i + 1] -
                         dbPoints[i]);
    }
  }

  return dbPoints[CAL_SIZE - 1];
}

// ==========================================
// NOISE CLASSIFICATION
// ==========================================

void updateNoiseState(float db) {
  if (noiseState == 0) {
    if (db >= RED_THRESHOLD) {
      noiseState = 2;
    }
    else if (db >= YELLOW_THRESHOLD) {
      noiseState = 1;
    }
  }
  else if (noiseState == 1) {
    if (db >= RED_THRESHOLD) {
      noiseState = 2;
    }
    else if (db < YELLOW_THRESHOLD - HYSTERESIS) {
      noiseState = 0;
    }
  }
  else {
    if (db < YELLOW_THRESHOLD - HYSTERESIS) {
      noiseState = 0;
    }
    else if (db < RED_THRESHOLD - HYSTERESIS) {
      noiseState = 1;
    }
  }
}

// ==========================================
// LED AND BUZZER CONTROL
// ==========================================

void updateLEDs() {
  digitalWrite(GREEN_LED, noiseState == 0 ? HIGH : LOW);
  digitalWrite(YELLOW_LED, noiseState == 1 ? HIGH : LOW);
  digitalWrite(RED_LED, noiseState == 2 ? HIGH : LOW);

  if (USE_BUZZER && noiseState == 2) {
    digitalWrite(BUZZER, HIGH);
  }
  else {
    digitalWrite(BUZZER, LOW);
  }
}

// ==========================================
// READABLE STATUS
// ==========================================

const char* getStatus() {
  if (noiseState == 0) {
    return "QUIET";
  }
  else if (noiseState == 1) {
    return "MODERATE";
  }
  else {
    return "TOO LOUD";
  }
}

// ==========================================
// LCD DISPLAY
// ==========================================

void updateLCD() {
  lcd.setCursor(0, 0);
  lcd.print("                ");
  lcd.setCursor(0, 0);
  lcd.print("Noise: ");
  lcd.print(lastDB, 1);
  lcd.print(" dB*");

  lcd.setCursor(0, 1);
  lcd.print("                ");
  lcd.setCursor(0, 1);
  lcd.print("Status: ");
  lcd.print(getStatus());
}

// ==========================================
// HUMAN-READABLE SERIAL MONITOR
// ==========================================

void printSerialOutput() {
  Serial.println("--------------------------");

  Serial.print("Microphone RMS: ");
  Serial.println(lastRMS, 2);

  Serial.print("Estimated noise level: ");
  Serial.print(lastDB, 1);
  Serial.println(" dB");

  Serial.print("Noise status: ");
  Serial.println(getStatus());

  Serial.print("Active LED: ");

  if (noiseState == 0) {
    Serial.println("GREEN");
  }
  else if (noiseState == 1) {
    Serial.println("YELLOW");
  }
  else {
    Serial.println("RED");
  }

  Serial.println("--------------------------");
}

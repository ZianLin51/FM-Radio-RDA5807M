#include "RDA5807M_Simple.h"

// =========================
// Pin mapping
// =========================
static const int PIN_KEY_FREQ_UP   = 26;
static const int PIN_KEY_FREQ_DOWN = 27;
static const int PIN_KEY_VOL_UP    = 14;
static const int PIN_KEY_VOL_DOWN  = 13;
static const int PIN_KEY_HP_SPK    = 5;

static const int PIN_AMP_ENABLE    = 12;

static const int PIN_RDA_SDA = 2;
static const int PIN_RDA_SCL = 15;

// =========================
// Radio object
// =========================
RDA5807M_Simple radio(Wire, 0x11);

// =========================
// App state
// =========================
uint32_t lastDebounce[5] = {0, 0, 0, 0, 0};
const uint32_t debounceMs = 180;
bool ampOn = true;

// =========================
// Helpers
// =========================
bool keyPressed(int pin, int idx) {
  if (digitalRead(pin) == LOW) {
    uint32_t now = millis();
    if (now - lastDebounce[idx] > debounceMs) {
      lastDebounce[idx] = now;
      return true;
    }
  }
  return false;
}

void printStatus() {
  Serial.println("================================");
  Serial.print("Freq   : ");
  Serial.print(radio.getFrequencyMHz(), 1);
  Serial.println(" MHz");

  Serial.print("Volume : ");
  Serial.println(radio.getVolume());

  Serial.print("RSSI   : ");
  Serial.println(radio.getRSSI());

  Serial.print("Stereo : ");
  Serial.println(radio.isStereo() ? "Yes" : "No");

  Serial.print("AMP    : ");
  Serial.println(ampOn ? "ON" : "OFF");
  Serial.println("================================");
}

void tuneUpStep() {
  float f = radio.getFrequencyMHz();
  f += 0.1f;
  if (f > 108.0f) f = 87.0f;

  if (radio.setFrequencyMHz(f)) {
    Serial.print("Tune + -> ");
    Serial.print(f, 1);
    Serial.println(" MHz");
  } else {
    Serial.println("Tune + failed");
  }
  printStatus();
}

void tuneDownStep() {
  float f = radio.getFrequencyMHz();
  f -= 0.1f;
  if (f < 87.0f) f = 108.0f;

  if (radio.setFrequencyMHz(f)) {
    Serial.print("Tune - -> ");
    Serial.print(f, 1);
    Serial.println(" MHz");
  } else {
    Serial.println("Tune - failed");
  }
  printStatus();
}

void volumeUp() {
  uint8_t v = radio.getVolume();
  if (v < 15) {
    radio.setVolume(v + 1);
  }
  printStatus();
}

void volumeDown() {
  uint8_t v = radio.getVolume();
  if (v > 0) {
    radio.setVolume(v - 1);
  }
  printStatus();
}

void toggleAmp() {
  ampOn = !ampOn;
  digitalWrite(PIN_AMP_ENABLE, ampOn ? HIGH : LOW);
  printStatus();
}

// =========================
// Setup
// =========================
void setup() {
  Serial.begin(115200);
  delay(300);

  pinMode(PIN_KEY_FREQ_UP,   INPUT_PULLUP);
  pinMode(PIN_KEY_FREQ_DOWN, INPUT_PULLUP);
  pinMode(PIN_KEY_VOL_UP,    INPUT_PULLUP);
  pinMode(PIN_KEY_VOL_DOWN,  INPUT_PULLUP);
  pinMode(PIN_KEY_HP_SPK,    INPUT_PULLUP);

  pinMode(PIN_AMP_ENABLE, OUTPUT);
  digitalWrite(PIN_AMP_ENABLE, HIGH);

  Serial.println();
  Serial.println("ESP32 + RDA5807M manual tuning test");

  if (!radio.begin(PIN_RDA_SDA, PIN_RDA_SCL, 100000)) {
    Serial.println("Radio init failed");
    while (1) {
      delay(1000);
    }
  }

  radio.setVolume(4);
  radio.setBassBoost(false);
  radio.setMono(false);
  radio.setMute(false);
  radio.setFrequencyMHz(101.9f);

  Serial.println("Key mapping:");
  Serial.println("GPIO26 -> Frequency +0.1 MHz");
  Serial.println("GPIO27 -> Frequency -0.1 MHz");
  Serial.println("GPIO14 -> Volume +");
  Serial.println("GPIO13 -> Volume -");
  Serial.println("GPIO5  -> Toggle AMP_ENABLE");

  printStatus();
}

// =========================
// Loop
// =========================
void loop() {
  if (keyPressed(PIN_KEY_FREQ_UP, 0)) {
    tuneUpStep();
  }

  if (keyPressed(PIN_KEY_FREQ_DOWN, 1)) {
    tuneDownStep();
  }

  if (keyPressed(PIN_KEY_VOL_UP, 2)) {
    volumeUp();
  }

  if (keyPressed(PIN_KEY_VOL_DOWN, 3)) {
    volumeDown();
  }

  if (keyPressed(PIN_KEY_HP_SPK, 4)) {
    toggleAmp();
  }

  delay(10);
}
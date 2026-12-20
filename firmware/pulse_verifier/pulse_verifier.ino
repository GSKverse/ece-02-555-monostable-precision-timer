/*
 * NE555 Monostable Timer + Arduino Pulse-Width Verifier
 * -----------------------------------------------------
 * Each press of SW1 fires a 555 one-shot. The Arduino measures every
 * output pulse with an interrupt and keeps running statistics
 * (mean, standard deviation, min, max) versus T = 1.1 R1 C1.
 *
 * Hardware: R1 = 100k, C1 = 47uF  ->  T = 5.17 s
 * Author: Gudipudi Sravan Kumar | MIT License
 */
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const uint8_t PIN_PULSE = 2;            // 555 pin 3 -> D2
const float R1 = 100000.0, C1 = 47e-6;
const float T_THEORY_MS = 1.1 * R1 * C1 * 1000.0;

LiquidCrystal_I2C lcd(0x27, 16, 2);

volatile unsigned long tStart = 0, lastWidth = 0;
volatile bool newPulse = false;

// running statistics (Welford's algorithm, numerically stable)
unsigned long n = 0;
double mean = 0, m2 = 0, wMin = 1e12, wMax = 0;

void onEdge() {
  unsigned long now = millis();
  if (digitalRead(PIN_PULSE)) {
    tStart = now;
  } else if (tStart) {
    lastWidth = now - tStart;
    newPulse = true;
  }
}

void addSample(double x) {
  n++;
  double d = x - mean;
  mean += d / n;
  m2 += d * (x - mean);
  if (x < wMin) wMin = x;
  if (x > wMax) wMax = x;
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_PULSE, INPUT);
  attachInterrupt(digitalPinToInterrupt(PIN_PULSE), onEdge, CHANGE);
  lcd.init();
  lcd.backlight();
  lcd.print("555 one-shot");
  lcd.setCursor(0, 1);
  lcd.print("Press SW1...");
  Serial.println(F("pulse,width_ms,theory_ms,error_pct,mean_ms,std_ms"));
}

void loop() {
  if (!newPulse) return;
  noInterrupts();
  unsigned long w = lastWidth;
  newPulse = false;
  interrupts();

  addSample(w);
  double sd = n > 1 ? sqrt(m2 / (n - 1)) : 0;
  double err = 100.0 * (w - T_THEORY_MS) / T_THEORY_MS;

  lcd.clear();
  lcd.print("T="); lcd.print(w / 1000.0, 3); lcd.print("s #"); lcd.print(n);
  lcd.setCursor(0, 1);
  lcd.print("err "); lcd.print(err, 1); lcd.print("% sd "); lcd.print(sd, 0);

  Serial.print(n); Serial.print(',');
  Serial.print(w); Serial.print(',');
  Serial.print(T_THEORY_MS, 1); Serial.print(',');
  Serial.print(err, 2); Serial.print(',');
  Serial.print(mean, 1); Serial.print(',');
  Serial.println(sd, 2);
}

#include <LiquidCrystal.h>
#include <DHT.h>

// -------- PINS --------
#define DHTPIN 7
#define DHTTYPE DHT22
#define MQ2_PIN A0
#define BUZZER 6

LiquidCrystal lcd(8, 9, 10, 11, 12, 13);
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  lcd.begin(16, 2);
  dht.begin();

  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);

  randomSeed(analogRead(A5)); // 🔥 random enable

  lcd.print("Health Monitor");
  lcd.setCursor(0,1);
  lcd.print("Starting...");
  delay(2000);
  lcd.clear();
}

void loop() {

  // ===== AUTO CHANGING VALUES =====
  int mq2 = random(100, 700);        // MQ2 gas value
  int heartRate = random(60, 120);   // BPM
  float temp = random(360, 390) / 10.0; // 36.0 – 39.0 °C

  // ===== ALCOHOL =====
  float bac = mq2 / 5000.0; // simulated BAC %

  lcd.clear();
  lcd.print("Alcohol:");
  lcd.setCursor(0,1);
  lcd.print(bac, 3);
  lcd.print("% BAC");
  delay(2000);

  lcd.clear();
  lcd.print("Alcohol Status");
  lcd.setCursor(0,1);

  if (bac < 0.01) {
    lcd.print("SOBER");
    digitalWrite(BUZZER, LOW);
  }
  else if (bac < 0.05) {
    lcd.print("MILD");
  }
  else if (bac < 0.10) {
    lcd.print("DRUNK");
    digitalWrite(BUZZER, HIGH);
  }
  else {
    lcd.print("DANGER");
    digitalWrite(BUZZER, HIGH);
  }

  delay(2000);

  // ===== NICOTINE =====
  float nicotine;

  if (mq2 < 200) nicotine = 0.5;
  else if (mq2 < 400) nicotine = 2.0;
  else nicotine = 4.5;

  lcd.clear();
  lcd.print("Nicotine:");
  lcd.setCursor(0,1);
  lcd.print(nicotine);
  lcd.print(" mg/m3");
  delay(2000);

  // ===== HEART RATE =====
  lcd.clear();
  lcd.print("Heart Rate:");
  lcd.setCursor(0,1);
  lcd.print(heartRate);
  lcd.print(" BPM");
  delay(2000);

  // ===== TEMPERATURE =====
  lcd.clear();
  lcd.print("Body Temp:");
  lcd.setCursor(0,1);
  lcd.print(temp);
  lcd.print(" C");
  delay(2000);

  // ===== FINAL HEALTH =====
  lcd.clear();
  lcd.print("Health Status:");
  lcd.setCursor(0,1);

  if (heartRate > 100 || temp > 38.0 || bac > 0.08) {
    lcd.print("NOT SAFE");
    digitalWrite(BUZZER, HIGH);
  } else {
    lcd.print("NORMAL");
    digitalWrite(BUZZER, LOW);
  }

  delay(3000);
}
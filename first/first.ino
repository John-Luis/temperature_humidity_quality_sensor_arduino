#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
#include "DHT.h"

// --- PIN DEFINITIONS ---
#define DHTPIN 2     
#define DHTTYPE DHT22 
#define GASPIN A0
#define BUZZER_PIN 11 // Connected to the Speaker/Buzzer

#define GREEN_LED 8
#define YELLOW_LED 9
#define RED_LED 10

LiquidCrystal_I2C lcd(0x27, 16, 2); 
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  
  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  dht.begin();
  lcd.print("NCST SIA2 PROJECT");
  delay(2000);
  lcd.clear();
}

void loop() {
  float h = dht.readHumidity();
  float t = dht.readTemperature(); 
  int rawGas = analogRead(GASPIN);
  float hi = dht.computeHeatIndex(t, h, false);
  int airQuality = map(rawGas, 0, 1023, 100, 0);

  if (isnan(h) || isnan(t)) return;

  // LCD DISPLAY
  lcd.setCursor(0, 0);
  lcd.print("T:"); lcd.print((int)t); lcd.print("C H:"); lcd.print((int)h); lcd.print("%");
  lcd.setCursor(0, 1);
  lcd.print("Feel:"); lcd.print((int)hi); lcd.print("C AQ:"); lcd.print(airQuality);

  // --- ALARM LOGIC ---

  // 1. DANGER (RED): High Pitch, Fast Beeping
  if (hi >= 42.0 || airQuality < 30) {
    digitalWrite(RED_LED, HIGH);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(GREEN_LED, LOW);
    
    // Aggressive Beeping
    tone(BUZZER_PIN, 1500); // High pitch (1500Hz)
    delay(200);
    noTone(BUZZER_PIN);
    delay(100);
    tone(BUZZER_PIN, 1500);
    delay(200);
    noTone(BUZZER_PIN);
  } 
  
  // 2. WARNING (YELLOW): Low Pitch, Slow Buzz
  else if (hi >= 33.0 || airQuality < 60) {
    digitalWrite(RED_LED, LOW);
    digitalWrite(YELLOW_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
    
    // Light Buzz
    tone(BUZZER_PIN, 500); // Lower pitch (500Hz)
    delay(100);
    noTone(BUZZER_PIN);
    // Longer silence between buzzes
  }
  
  // 3. SAFE (GREEN): No Sound
  else {
    digitalWrite(RED_LED, LOW);
    digitalWrite(YELLOW_LED, LOW); 
    digitalWrite(GREEN_LED, HIGH);
    noTone(BUZZER_PIN); // Ensure silence
  }

  delay(1000); // Reduced delay to make the buzzer more responsive
}
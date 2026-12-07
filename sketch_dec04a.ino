#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

constexpr uint8_t red = 2;       // D4
constexpr uint8_t yellow = 15;   // D8
constexpr uint8_t green = 14;    // D5
constexpr uint8_t sensorPin1 = A0; 
constexpr uint8_t sensorPin2 = 12; // D6
constexpr uint8_t resetBtn = 0;    // D3 

int threshold = 500; 
bool raceStarted = false;
bool raceFinished = false;
unsigned long startTime = 0;

float time1 = 0;
float time2 = 0;
bool player1Finished = false;
bool player2Finished = false;

void setup() {
  pinMode(red, OUTPUT);
  pinMode(yellow, OUTPUT);
  pinMode(green, OUTPUT);
  pinMode(sensorPin2, INPUT); 
  
 
  pinMode(resetBtn, INPUT_PULLUP); 
  
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.print("gotov");
  delay(2000); 
}

void loop() {
  
  // НОВОЕ: Проверка нажатия кнопки сброса
  if (digitalRead(resetBtn) == LOW) {
    raceStarted = false;
    raceFinished = false;
    player1Finished = false;
    player2Finished = false;
    time1 = 0;
    time2 = 0;
    
    digitalWrite(red, LOW);
    digitalWrite(yellow, LOW);
    digitalWrite(green, LOW);
    
    lcd.clear();
    lcd.print("gotov");
    delay(1000); // Задержка, чтобы не срабатывало 100 раз за секунду
  }

  // Основной цикл гонки
  if (!raceStarted && !raceFinished) {
    // Светофор
    digitalWrite(red, HIGH); digitalWrite(yellow, LOW); digitalWrite(green, LOW);
    lcd.clear(); lcd.print("Red 2s"); delay(2000);

    digitalWrite(red, LOW); digitalWrite(yellow, HIGH); digitalWrite(green, LOW);
    lcd.clear(); lcd.print("Yellow 1s"); delay(1000);

    digitalWrite(red, LOW); digitalWrite(yellow, LOW); digitalWrite(green, HIGH);
    lcd.clear(); lcd.print("START!");
    
    startTime = millis();
    raceStarted = true;
    player1Finished = false;
    player2Finished = false;
    
    delay(2000); 
  }

  if (raceStarted) {
  
    if (!player1Finished) {
      int sensorValue1 = analogRead(sensorPin1);
      if (sensorValue1 < threshold) {
        time1 = (millis() - startTime) / 1000.0;
        player1Finished = true;
        
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("P1: "); lcd.print(time1); lcd.print("s");
      }
    }

    if (!player2Finished) {
      int sensorValue2 = digitalRead(sensorPin2);
      if (sensorValue2 == HIGH) { 
        time2 = (millis() - startTime) / 1000.0;
        player2Finished = true;
        
        lcd.setCursor(0, 1);
        lcd.print("P2: "); lcd.print(time2); lcd.print("s");
      }
    }

    if (player1Finished && player2Finished) {
      raceStarted = false;
      raceFinished = true;
      digitalWrite(green, LOW);
    }
  }
}

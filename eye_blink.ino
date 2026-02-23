#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);  
const int alcoholSensorPin = A0;      
#define Buzzer 7

unsigned long startTime = 0;
const unsigned long displayDuration = 5000; 

void setup() {
  lcd.init();                     
  lcd.backlight();
  Serial.begin(9600);             
  lcd.begin(16, 2);              
  lcd.print("Alcohol:");          
  pinMode(Buzzer, OUTPUT);       
}

void loop() {
  int sensorValue = analogRead(alcoholSensorPin);  
  float alcoholLevel = (sensorValue * 5.0) / 1024.0; 

  lcd.setCursor(9, 0);           
  lcd.print("      ");            
  lcd.setCursor(9, 0);            
  lcd.print(alcoholLevel, 2);     

  Serial.print("Alcohol Level: ");
  Serial.println(alcoholLevel, 2); 

  if (alcoholLevel > 0.10 && alcoholLevel <= 0.20) {
    lcd.setCursor(0, 1);
    lcd.print("Drive Slowly.");
    digitalWrite(Buzzer, HIGH);   
    delay(200);
    digitalWrite(Buzzer, LOW);    
    delay(10);
    startTime = millis();         
  } 
  else if (alcoholLevel > 0.20 && alcoholLevel <= 0.30) {
     lcd.setCursor(0, 1);
    lcd.print("You Can't Drive.");
    digitalWrite(Buzzer, HIGH);   
    startTime = millis();         
  }
  else {
    if (millis() - startTime <= displayDuration) {
      lcd.setCursor(0, 1);
      lcd.print("You Can Drive.");
      digitalWrite(Buzzer, LOW);  
    } else {
      lcd.setCursor(0, 1);
      lcd.print("                ");  
      digitalWrite(Buzzer, LOW);  
    }
  }

  delay(1000); 
}

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);  // I2C address 0x27, 16 columns and 2 rows
const int alcoholSensorPin = A0;      // Analog pin A0 for MQ-3 sensor
const int ldrPin = A1;                 // Analog pin for LDR sensor
const int Buzzer = 7;
unsigned long startTime = 0;
const unsigned long blinkDuration = 5000; // 5 seconds in milliseconds
bool eyesClosed = false;

// L293D Motor Driver Module Pin Configuration
const int motorPin1 = 2;  // Input Pin 1 on L293D
const int motorPin2 = 3;  // Input Pin 2 on L293D
const int enablePin = 9;   // Enable Pin (PWM) on L293D

const int trig = 12;
const int echo = 13;


void setup() {
  lcd.init();                     // Initialize the LCD
  lcd.backlight();
  Serial.begin(9600);             // Initialize serial communication
  lcd.begin(16, 2);               // Initialize the LCD
        // Display initial message
  pinMode(Buzzer, OUTPUT);       // Set Buzzer pin as OUTPUT
  pinMode(motorPin1, OUTPUT);
  pinMode(motorPin2, OUTPUT);
  pinMode(enablePin, OUTPUT);
  pinMode(ldrPin, INPUT);
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
}

void loop() {
  ultrasonic();
   eyeblink();

  if (!eyesClosed) {
    int sensorValue = analogRead(alcoholSensorPin);  // Read analog value from sensor
    float alcoholLevel = (sensorValue * 5.0) / 1024.0; // Convert analog value to voltage (0-5V)
 
    lcd.setCursor(9, 0);            // Set cursor to the second row on LCD
    lcd.print("      ");            // Clear previous reading
    lcd.setCursor(9, 0);            // Set cursor to the second row on LCD
    lcd.print(alcoholLevel, 2);     // Display alcohol level on LCD with 2 decimal places

    Serial.print("Alcohol Level: ");
    Serial.println(alcoholLevel, 2); // Print alcohol level to Serial Monitor with 2 decimal places

    if (alcoholLevel < 0.50) {
      lcd.setCursor(0, 0);
      lcd.print("Alcohol:");    
      lcd.setCursor(0, 1);
      lcd.print("You Can Drive.");
      digitalWrite(Buzzer, LOW);  // Turn off the buzzer
      motorForward();
    }
    else if (alcoholLevel >= 0.50 && alcoholLevel <= 1.00) {
      lcd.setCursor(0, 0);
      lcd.print("Alcohol:");
      lcd.setCursor(0, 1);
      lcd.print("Drive Slowly.");
      digitalWrite(Buzzer, LOW);  // Turn off the buzzer
      motorForward_Slow();
    }
    else if (alcoholLevel >= 1.00) {
      lcd.setCursor(0, 0);
      lcd.print("Alcohol:");
      lcd.setCursor(0, 0);
      lcd.clear();
      lcd.print("Alcohol Level is ");
       lcd.setCursor(0, 1);
      lcd.print("very High.");
      digitalWrite(Buzzer, HIGH);   // Turn on the buzzer
      motorStop();
      lcd.init();
    }
  }

  // delay(1000); // Wait for a second before taking the next reading
}

void motorForward() {
  digitalWrite(motorPin1, HIGH);
  digitalWrite(motorPin2, LOW);
  analogWrite(enablePin, 200);  // Maximum speed, you can adjust this value (0 to 255) for desired speed
}

void motorForward_Slow() {
  digitalWrite(motorPin1, HIGH);
  digitalWrite(motorPin2, LOW);
  analogWrite(enablePin, 255);  // Speed adjusted for slow movement
}

void motorStop() {
  digitalWrite(motorPin1, LOW);
  digitalWrite(motorPin2, LOW);
  analogWrite(enablePin, 0);  // Motor is stopped (PWM duty cycle is 0)
}

void eyeblink() {
  int ldrValue = analogRead(ldrPin);
  Serial.println(ldrValue);

  if (ldrValue > 200) { // Adjust this threshold according to your LDR readings
    if (millis() - startTime >= blinkDuration) {
      eyesClosed = true;
      digitalWrite(Buzzer, HIGH); // Turn on the buzzer
      motorStop();
      lcd.setCursor(0, 0);
      lcd.clear();
      lcd.print("You are Sleeping");
       lcd.setCursor(0, 1);
       lcd.print("Don't Drive.");
      lcd.init();
    }
  } else {
    eyesClosed = false;
    startTime = millis();
    digitalWrite(Buzzer, LOW); // Turn off the buzzer
    motorForward();
  }
}
void ultrasonic()
{
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  // Read the pulse duration from the echo pin
  long duration = pulseIn(echo, HIGH);
  // Calculate the distance in centimeters
  int distance = duration * 0.034 / 2;


  Serial.print("Distance:");
  Serial.println(distance);
if(distance<=10)
{
   digitalWrite(Buzzer, HIGH); // Turn on the buzzer
   motorStop();
   lcd.setCursor(0, 0);
   lcd.clear();
   lcd.print("Object is Closer."); 
   delay(2000);
   lcd.init();
}
else
{
  digitalWrite(Buzzer, LOW); // Turn on the buzzer
   motorForward();
}
}

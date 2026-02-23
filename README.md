This README is designed to showcase your **IoT-Enhanced Advanced Driver Safety System** as a professional engineering project. It highlights the hardware-software integration, the real-time logic you've programmed, and the safety impact of the system.

---

# IoT-Enhanced Advanced Driver Safety System

### *Drowsiness, Alcohol, and Collision Detection*

##  Project Overview

Every year, thousands of traffic incidents occur due to driver fatigue and alcohol impairment. This project is an intelligent safety suite built on **Arduino** that actively monitors the driver’s physical state and the vehicle's surroundings to prevent accidents through real-time interventions.

---

##  Key Features
**Alcohol Detection:** Uses an **MQ3 sensor** to analyze breath; displays BAC levels on an LCD and prevents vehicle ignition if levels are unsafe.
* **Drowsiness Monitoring:** An **IR-based eye-blink sensor** tracks closure patterns. If eyes remain closed for **>10 seconds**, the system triggers a buzzer and initiates a gradual vehicle stop within 10 meters.
* **Collision Avoidance:** **Ultrasonic sensors** monitor front/rear distances. The system automatically stops the vehicle if an obstacle is detected within **10 meters**.
**Smart Speed Control:** Uses a **Motor Driver (L298N)** to dynamically adjust engine speed based on sensor input (e.g., slowing down when moderate alcohol is detected).



---

##  Technical Stack

**Microcontroller:** Arduino UNO (ATmega328P).
**Sensors:** MQ3 (Gas/Alcohol), HC-SR04 (Ultrasonic), IR (Eye-blink).
**Actuators:** L298N Motor Driver, BO Motors, Buzzer, LEDs.


* 
**Display:** 16x2 I2C LCD for real-time telemetry.


* 
**Language:** Embedded C++ (Arduino IDE).



---

## 📊 System Architecture

The system follows a **Sense-Process-Act** logic flow:

1. 
**Sense:** Continuous polling of alcohol concentration, blink rate, and obstacle distance.


2. 
**Process:** The Arduino compares real-time data against safety thresholds (e.g., BAC > 0.20 or Distance < 10m).


3. 
**Act:** Triggers immediate feedback via LCD/Buzzer and physical overrides via the Motor Driver.



---

## 🔧 Installation & Usage

1. 
**Hardware Setup:** Connect sensors to the Arduino Uno following the pin diagram provided in the documentation.


2. 
**Calibration:** Adjust the MQ3 sensitivity and IR threshold based on your environment.


3. **Upload Code:** Open `eye_blink.ino` in the Arduino IDE and upload it to your board.
4. **Monitor:** Use the Serial Monitor (9600 baud) to view live sensor data during testing.

---

## 📈 Future Enhancements

* 
**ADAS Integration:** Adding Lane Departure Warning systems.


* 
**Wireless Alerts:** Integrating a GSM/Wi-Fi module to alert authorities or family in case of an emergency.


* 
**AI Refinement:** Implementing Machine Learning for more personalized drowsiness detection patterns.



---

## 👥 Contributors

* 
**Ankit Kumar** - *System Architecture & Lead Developer* 


* Dr. Praveen Kumar Malik - *Project Supervisor* 



---



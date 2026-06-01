#include <Adafruit_LiquidCrystal.h>

Adafruit_LiquidCrystal lcd(0);

//ultrasonic pins
const int trigPin = 7;
const int echoPin = 6;

//LEDs
const int redLED = 5;
const int yellowLED = 4;
const int greenLED = 3;

//buzzer alarm
const int buzzer = 8;

unsigned long previousMillis = 0;
const long interval = 1000; //sensor refresh rate

long duration;
int distanceCm;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(redLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(greenLED, OUTPUT);

  pinMode(buzzer, OUTPUT);

  lcd.begin(16, 2);

  lcd.setCursor(0, 0);
  lcd.print("Distance:");
}

void loop() {

  unsigned long currentMillis = millis();

  //update every 1000ms
  if (currentMillis - previousMillis >= interval) {

    previousMillis = currentMillis;

    //trigger ultrasonic pulse
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);

    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);

    digitalWrite(trigPin, LOW);

    //read echo
    duration = pulseIn(echoPin, HIGH);

    //convert to cm
    distanceCm = duration * 0.034 / 2;

    //LCD display distance values.
    lcd.setCursor(10, 0);

    //clear previous text properly
    lcd.print("                  ");

    lcd.setCursor(10, 0);
    lcd.print(distanceCm);
    lcd.print(" cm");

    // Distance logic
    if (distanceCm <= 30) {

      //if TOO CLOSE
      digitalWrite(redLED, HIGH);
      digitalWrite(yellowLED, LOW);
      digitalWrite(greenLED, LOW);

      lcd.setCursor(0, 1);
      lcd.print("TOO CLOSE!    ");
      
      tone(buzzer,800);

    }
    else if (distanceCm <= 100) {

      // if MEDIUM distance
      digitalWrite(redLED, LOW);
      digitalWrite(yellowLED, HIGH);
      digitalWrite(greenLED, LOW);

      lcd.setCursor(0, 1);
      lcd.print("Distance Okay");
      
      noTone(buzzer);

    }
    else {

      //if SAFE
      digitalWrite(redLED, LOW);
      digitalWrite(yellowLED, LOW);
      digitalWrite(greenLED, HIGH);

      lcd.setCursor(0, 1);
      lcd.print("Distance Good");
      
      noTone(buzzer);
    }
  }
}
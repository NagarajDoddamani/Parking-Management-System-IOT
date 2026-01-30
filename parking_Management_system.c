#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// LCD (16 columns, 4 rows)
LiquidCrystal_I2C lcd(0x27, 16, 4);

// IR Sensors
#define IR_SLOT1 2
#define IR_SLOT2 3
#define IR_GATE  4

// LED & Servo
#define GREEN_LED 7
#define SERVO_PIN 9

Servo gateServo;

void setup() {

  lcd.init();
  lcd.backlight();

  pinMode(IR_SLOT1, INPUT_PULLUP);
  pinMode(IR_SLOT2, INPUT_PULLUP);
  pinMode(IR_GATE,  INPUT_PULLUP);

  pinMode(GREEN_LED, OUTPUT);

  gateServo.attach(SERVO_PIN);
  gateServo.write(0);   // Gate closed

  lcd.setCursor(0,0);
  lcd.print(" Smart Parking ");
  lcd.setCursor(0,1);
  lcd.print(" System Ready ");
  delay(1500);
  lcd.clear();
}

void loop() {

  int slot1 = digitalRead(IR_SLOT1);
  int slot2 = digitalRead(IR_SLOT2);
  int gate  = digitalRead(IR_GATE);

  int occupied = (slot1 == LOW) + (slot2 == LOW);
  int totalSlots = 2;
  int available = totalSlots - occupied;

  lcd.clear();

  // ---------------- GATE DETECTED ----------------
  if (gate == LOW) {

    lcd.setCursor(0,0);
    lcd.print("Car At Gate");

    if (available > 0) {

      digitalWrite(GREEN_LED, HIGH);
      gateServo.write(90);   // Open gate

      lcd.setCursor(0,1);
      lcd.print("Slots Free: ");
      lcd.print(available);

      lcd.setCursor(0,2);
      lcd.print("S1: ");
      lcd.print(slot1 == LOW ? "Full" : "Empty");

      lcd.setCursor(0,3);
      lcd.print("S2: ");
      lcd.print(slot2 == LOW ? "Full" : "Empty");

    } 
    else {

      digitalWrite(GREEN_LED, LOW);
      gateServo.write(0);   // Close gate

      lcd.setCursor(0,1);
      lcd.print("PARKING FULL");

      lcd.setCursor(0,2);
      lcd.print("No Space");

      lcd.setCursor(0,3);
      lcd.print("Gate Closed");
    }
  }

  // ---------------- NO CAR AT GATE ----------------
  else {

    digitalWrite(GREEN_LED, LOW);
    gateServo.write(0);

    lcd.setCursor(0,0);
    lcd.print("Smart Parking");

    lcd.setCursor(0,1);
    lcd.print("S1: ");
    lcd.print(slot1 == LOW ? "Full" : "Empty");

    lcd.setCursor(0,2);
    lcd.print("S2: ");
    lcd.print(slot2 == LOW ? "Full" : "Empty");

    lcd.setCursor(0,3);
    lcd.print("Free: ");
    lcd.print(available);
    lcd.print("/");
    lcd.print(totalSlots);
  }

  delay(500);
}

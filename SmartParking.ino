#include <ESP32Servo.h>
#include <LiquidCrystal.h>

// IR Sensors
#define ENTRY_SENSOR 15
#define EXIT_SENSOR 4

// Servo Motor
#define SERVO_PIN 18

// LCD: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(23, 22, 21, 19, 17, 16);

Servo gate;

// Parking settings
int occupied = 0;
const int TOTAL_SLOTS = 10;

const int CLOSED = 150;
const int OPEN = 80;

int gatePosition = CLOSED;
int targetPosition = CLOSED;

bool entryArmed = true;
bool exitArmed = true;
bool gateOpen = false;

unsigned long lastEntryTime = 0;
unsigned long lastExitTime = 0;
unsigned long clearTime = 0;
unsigned long lastServoMove = 0;
unsigned long lastScrollTime = 0;

const unsigned long SENSOR_INTERVAL = 5000;
const unsigned long GATE_WAIT = 6000;

// LCD scrolling
const char scrollMessage[] =
  "SMART PARKING     SMART PARKING     ";

const int MESSAGE_LENGTH = 36;
const int SCROLL_CYCLE = 18;

int scrollPosition = 0;

// Display occupied and available slots
void updateLCD() {
  lcd.setCursor(0, 1);

  if (occupied >= TOTAL_SLOTS) {
    lcd.print("PARKING IS FULL ");
  } else {
    lcd.print("Occ:");
    lcd.print(occupied);
    lcd.print(" Avail:");
    lcd.print(TOTAL_SLOTS - occupied);
    lcd.print("   ");
  }
}

// Moving SMART PARKING heading
void scrollLCD() {
  unsigned long now = millis();

  if (now - lastScrollTime >= 300) {
    lastScrollTime = now;
    lcd.setCursor(0, 0);

    for (int i = 0; i < 16; i++) {
      int position = (scrollPosition + i) % MESSAGE_LENGTH;
      lcd.write(scrollMessage[position]);
    }

    scrollPosition++;

    if (scrollPosition >= SCROLL_CYCLE) {
      scrollPosition = 0;
    }
  }
}

// Serial Monitor output
void showCount() {
  Serial.print("Occupied: ");
  Serial.print(occupied);
  Serial.print(" | Available: ");
  Serial.println(TOTAL_SLOTS - occupied);

  updateLCD();
}

void setup() {
  Serial.begin(115200);

  pinMode(ENTRY_SENSOR, INPUT);
  pinMode(EXIT_SENSOR, INPUT);

  // LCD setup
  lcd.begin(16, 2);
  updateLCD();

  // Servo setup
  gate.setPeriodHertz(50);
  gate.attach(SERVO_PIN, 500, 2400);
  gate.write(CLOSED);

  Serial.println("SMART PARKING SYSTEM READY");
  showCount();
}

void loop() {
  unsigned long now = millis();

  // Scroll LCD heading
  scrollLCD();

  int entry = digitalRead(ENTRY_SENSOR);
  int exitSensor = digitalRead(EXIT_SENSOR);

  // ENTRY SENSOR
  if (entry == LOW && entryArmed) {
    entryArmed = false;
    lastEntryTime = now;

    if (occupied < TOTAL_SLOTS) {
      occupied++;
      Serial.println("VEHICLE ENTERED");
      showCount();

      gateOpen = true;
      targetPosition = OPEN;
      clearTime = 0;
    } else {
      Serial.println("PARKING FULL");
      updateLCD();
    }
  }

  // Rearm entry sensor
  if (entry == HIGH && !entryArmed &&
      now - lastEntryTime >= SENSOR_INTERVAL) {
    entryArmed = true;
  }

  // Keep gate open while entry sensor detects vehicle
  if (gateOpen && entry == LOW) {
    targetPosition = OPEN;
    clearTime = 0;
  }

  // Close gate after vehicle passes
  if (gateOpen && entry == HIGH) {
    if (clearTime == 0) {
      clearTime = now;
    }

    if (now - clearTime >= GATE_WAIT) {
      targetPosition = CLOSED;
      gateOpen = false;
      clearTime = 0;
    }
  }

  // EXIT SENSOR
  if (exitSensor == LOW && exitArmed) {
    exitArmed = false;
    lastExitTime = now;

    if (occupied > 0) {
      occupied--;
      Serial.println("VEHICLE EXITED");
      showCount();
    } else {
      Serial.println("PARKING EMPTY");
    }
  }

  // Rearm exit sensor
  if (exitSensor == HIGH && !exitArmed &&
      now - lastExitTime >= SENSOR_INTERVAL) {
    exitArmed = true;
  }

  // Slow servo movement
  if (now - lastServoMove >= 20) {
    if (gatePosition < targetPosition) {
      gatePosition++;
      gate.write(gatePosition);
      lastServoMove = now;
    } else if (gatePosition > targetPosition) {
      gatePosition--;
      gate.write(gatePosition);
      lastServoMove = now;
    }
  }
}

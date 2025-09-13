#include <LiquidCrystal.h>
#include "uRTCLib.h"
#include <avr/wdt.h>

uRTCLib rtc(0x68);
char daysOfTheWeek[7][12] = { "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat" };
int hours;
bool alarm2 = false;
bool alarm = false;
int zero_On;
int latch = 0;
int buttonPin = 8;   // Button 1 (forward)
int buttonPin2 = 9;  // Button 2 (back)
int buttonState2 = 0;
int buttonState = 0;
int test = 0;
const int alarmhour = 0;
const int alarmminute = 15;
const int lcdPowerPin = 13;  // LCD Power Pin
byte customChar[] = {
  B00000,
  B00010,
  B00101,
  B00010,
  B00000,
  B00000,
  B00000,
  B00000
};

LiquidCrystal lcd(12, 11, 7, 6, 5, 4);

bool calendarMode = false;   // Initialize in clock mode
bool lastButtonState = LOW;  // Keep track of the button state
unsigned long lcdOnTime = 0;
const unsigned long lcdOffInterval = 600000;  // 10 minutes in milliseconds

void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);
  lcd.createChar(0, customChar);
  URTCLIB_WIRE.begin();
  pinMode(buttonPin, INPUT);
  pinMode(buttonPin2, INPUT);
  pinMode(lcdPowerPin, OUTPUT);
  digitalWrite(lcdPowerPin, HIGH);  // Initially, turn on the LCD
  lcdOnTime = millis();             // Record the time when the LCD was turned on
}

void updateClock() {
  lcd.clear();
  rtc.refresh();
  int currentDay = rtc.dayOfWeek();
  if (rtc.hour() > 12) {
    hours = rtc.hour() - 12;
    lcd.setCursor(9, 0);
    lcd.print("PM");
    zero_On == 1;
  } else {
    hours = rtc.hour();
    lcd.setCursor(9, 0);
    lcd.print("AM");
  }

  if (rtc.hour() == 0) {
    hours = 12;
  }
  if (hours == 0) {
    hours = 12;
  }

  if (hours < 10) {
    lcd.setCursor(0, 0);
    lcd.print(0);
  } else {
    lcd.setCursor(0, 0);
  }

  lcd.print(hours);
  lcd.print(":");

  if (rtc.minute() < 10) {
    lcd.setCursor(3, 0);
    lcd.print(0);
  }
  lcd.print(rtc.minute());
  lcd.print(":");

  if (rtc.second() < 10) {
    lcd.setCursor(6, 0);
    lcd.print(0);
  }
  lcd.print(rtc.second());

  lcd.setCursor(0, 1);
  if (rtc.day() < 10) {
    lcd.setCursor(0, 1);
    lcd.print(0);
  }
  lcd.print(rtc.day());
  lcd.print("/");
  if (rtc.month() < 10) {
    lcd.setCursor(3, 1);
    lcd.print(0);
  }
  lcd.print(rtc.month());
  lcd.print("/");
  lcd.print(23);

  lcd.setCursor(12, 0);
  lcd.print(daysOfTheWeek[rtc.dayOfWeek() - 1]);

  lcd.setCursor(12, 1);
  lcd.print(rtc.temp() / 100);
  lcd.write((uint8_t)0);
  lcd.print("C");
  if (currentDay < 6) {
    lcd.setCursor(9, 1);
    lcd.print("Sch");
  }
}

void displayCalendar() {
  lcd.clear();
  int currentDay = rtc.dayOfWeek();
  int currentDate = rtc.day();
  int currentMonth = rtc.month();
  int currentYear = rtc.year();

  lcd.setCursor(0, 0);
  lcd.print(currentYear);
  lcd.print("/");
  if (currentMonth < 10) {
    lcd.print("0");
  }
  lcd.print(currentMonth);
  lcd.print("/");
  if (currentDate < 10) {
    lcd.print("0");
  }
  lcd.print(currentDate);
  if ((currentDay == 1) || (currentDay == 5)) {
    lcd.setCursor(9, 0);
    lcd.print("Math-5:30");

  } else {
    lcd.setCursor(9, 0);
    lcd.print("Free");
  }

  lcd.setCursor(0, 1);
  lcd.print("Today is ");
  lcd.print(daysOfTheWeek[currentDay - 1]);
  if (currentDay == 3) {
    lcd.print("sday");
  } else if (currentDay == 4) {
    lcd.print("nesday");
  } else if (currentDay == 5) {
    lcd.print("rsday");
  } else if (currentDay == 7) {
    lcd.print("urday");
  } else {
    lcd.print("day");
  }
}
void timer() {
  unsigned long startTime;
  unsigned long startMinute = 0;
  unsigned long startHour = 0;
  unsigned long elapsedTime;
  startTime = (millis() / 1000);
  if (startTime == 60) {
    startTime = 0;
    startMinute += 1;
  }
  if (startMinute == 60) {
    startMinute = 0;
    startHour += 1;
  }
  lcd.setCursor(0, 0);
  lcd.print("Timer");
  lcd.setCursor(0, 0);
  lcd.print(startHour);
  lcd.print(":");
  lcd.print(startMinute);
  lcd.print(":");
  lcd.print(startTime);
}










void loop() {
  rtc.refresh();
  Serial.print("latch = ");
  Serial.println(latch);
  buttonState = digitalRead(buttonPin);
  buttonState2 = digitalRead(buttonPin2);

  if (buttonState2 == HIGH) {
    latch -=1;
  }

  if (buttonState == HIGH) {
    latch += 1;
  }

  if (latch == 1) {
    displayCalendar();
  } else {
    lcd.setCursor(11, 0);
    lcd.print(" ");  // for LCD glitches
    lcd.setCursor(9, 1);
    lcd.print("    ");  // for LCD glitches
    updateClock();
  }

  if (latch == 2) {
    lcd.clear();
    lcd.print("hello there Yazan");
    lcd.setCursor(0, 1);
    lcd.print("get Ready");
  }

  if ((latch < 0) || (latch > 2)) {
    latch = 0;
  }

  // Check if it's time to turn off the LCD

  delay(1000);
}

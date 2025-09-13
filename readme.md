# ⏰ Arduino Clock with Calendar and Alarm Features

A fully functional **Arduino-based clock** with a **16x2 LCD display**.  
Features include time display, day of the week, date, temperature, a simple calendar, and multiple modes.  
Built using `LiquidCrystal` and `uRTCLib` for real-time clock functionality.

---

## ✨ Features

- **Digital Clock Display**
  - 12-hour format with AM/PM
  - Seconds, minutes, and hours displayed
- **Date & Calendar**
  - Day, month, year display
  - Day of the week shown on the LCD
  - Simple weekly calendar events
- **Temperature Display**
  - Shows current temperature from the RTC sensor
- **Multiple Modes**
  - Clock mode
  - Calendar mode
  - Custom message mode
- **Button Controls**
  - Button 1: Increment mode or value
  - Button 2: Decrement mode or value
- **LCD Power Management**
  - Automatic LCD on/off timer
- **Timer Function**
  - Simple timer display

---

## 📦 Hardware Requirements

- Arduino Uno (or compatible board)
- 16x2 LCD display
- RTC module (DS3231 compatible)
- 2 push buttons
- Wires, breadboard, and power source

---

## ⚙️ Software Libraries

- [`LiquidCrystal`](https://www.arduino.cc/en/Reference/LiquidCrystal) — for LCD control
- [`uRTCLib`](https://github.com/JChristensen/uRTCLib) — for real-time clock
- `<avr/wdt.h>` — optional watchdog timer (included in standard Arduino AVR libraries)

---

## 🖥️ How to Upload

1. Connect your Arduino to your PC via USB.
2. Open Arduino IDE.
3. Install required libraries (`LiquidCrystal` and `uRTCLib`) via Library Manager.
4. Open `main.ino` (or your sketch file) in Arduino IDE.
5. Select your board and port:
   - Tools → Board → Arduino Uno
   - Tools → Port → Your Arduino Port
6. Click **Upload**.

---


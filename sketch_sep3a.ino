#include <LiquidCrystal.h>
#include <IRremote.h>

// Pin definitions for the IR receiver and LCD
const int RECV_PIN = 4;  // Pin connected to the IR receiver
const int RS_PIN = 2;    // Register select pin of the LCD
const int EN_PIN = 3;    // Enable pin of the LCD
const int D4_PIN = 6;    // Data pin 4 of the LCD
const int D5_PIN = 7;    // Data pin 5 of the LCD
const int D6_PIN = 8;    // Data pin 6 of the LCD
const int D7_PIN = 9;    // Data pin 7 of the LCD

// Define the LCD dimensions
const int LCD_COLUMNS = 16;
const int LCD_ROWS = 2;

// Create an instance of the LiquidCrystal library
LiquidCrystal lcd(RS_PIN, EN_PIN, D4_PIN, D5_PIN, D6_PIN, D7_PIN);

// Create an instance of the IRremote library
IRrecv irrecv(RECV_PIN);
decode_results results;

String print1 = "";         // Current text to display
String lastSerialMsg = "";  // Store the last message received from Serial

void setup() {
  lcd.begin(LCD_COLUMNS, LCD_ROWS);
  irrecv.enableIRIn();
  Serial.begin(9600);
  Serial.println("Type a message and press Enter. It will show on LCD.");
}

void loop() {
  if (irrecv.decode(&results)) {
    unsigned long value = results.value;

    // IR button codes
    unsigned long ignored = 0xFFFFFFFF;
    unsigned long code1 = 0xFF6897;  //1
    unsigned long code2 = 0xFF9867;  //2
    unsigned long code3 = 0xFFB04F;  //3
    unsigned long code4 = 0xFF30CF;  //4
    unsigned long code5 = 0xFF18E7;  //5
    unsigned long code6 = 0xFF7A85;  //6
    unsigned long code7 = 0xFF10EF;  //7
    unsigned long code8 = 0xFF38C7;  //8
    unsigned long code9 = 0xFF5AA5;  //9
    unsigned long code10 = 0xFF4AB5; //0
    unsigned long code11 = 0xFF02FD; //ok
    unsigned long code12 = 0xFF22DD; //left arrow
    unsigned long code13 = 0xFFC23D; //right arrow
    unsigned long code14 = 0xFF629D; //up arrow
    unsigned long code15 = 0xFFA857; //down arrow
    unsigned long code16 = 0xFF42BD; // * button
    unsigned long code17 = 0xFF52AD; // # button

    // Display handling
    if (value == code1) print1 += "1";
    else if (value == code2) print1 += "2";
    else if (value == code3) print1 += "3";
    else if (value == code4) print1 += "4";
    else if (value == code5) print1 += "5";
    else if (value == code6) print1 += "6";
    else if (value == code7) print1 += "7";
    else if (value == code8) print1 += "8";
    else if (value == code9) print1 += "9";
    else if (value == code10) print1 += "0";
      else if (value == code11) {
      // OK button → clear screen
      print1 = "";
      lcd.clear();
    }
    else if (value == code12) print1 += "L";
    else if (value == code13) print1 += "R";
    else if (value == code14) print1 += "U";
    else if (value == code15) print1 += "D";
    else if (value == code16) {
      // * pressed → send LCD text to Serial
      Serial.println(print1);
      lastSerialMsg = print1;
    }
    else if (value == code17) {
      // # pressed → show last serial message on LCD
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print(lastSerialMsg);
      print1 = lastSerialMsg;
    }
    else if (value == ignored) {
      // repeat last, do nothing
    } else {
      print1 += "?";  // unknown button
    }

    // Update LCD
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(print1);

    irrecv.resume();
  }

  // Check if user typed something in Serial Monitor
  if (Serial.available()) {
    lastSerialMsg = Serial.readStringUntil('\n');
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(lastSerialMsg);
    print1 = lastSerialMsg;  // Update LCD variable
  }
}

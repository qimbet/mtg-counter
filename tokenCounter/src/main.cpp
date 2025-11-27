#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

//Pinouts:
// SDA: data line
// SDK: clock line

// Screen uses SDA/SCK -- esp32 can handle arbitrarily large numbers from the same board pins
// Reqs. a unique address (digital) for each

// --------------------- OLED SETTINGS ---------------------

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1); // pins are initialized in setup()

// ------------------ ROTARY ENCODER PINS ------------------
const int pinCLK = 32; // channel A
const int pinDT  = 33; // channel B
const int pinSW  = 25; // push button

volatile int counter = 0;
volatile int lastStateCLK;

// --------------------- DEBOUNCE --------------------------
unsigned long lastButtonPress = 0;

// --------------- INTERRUPT HANDLER FOR ENCODER -----------
void IRAM_ATTR readEncoder() {
  int currentStateCLK = digitalRead(pinCLK);

  if (currentStateCLK != lastStateCLK) {
    if (digitalRead(pinDT) != currentStateCLK) {
      counter++;    // clockwise
    } else {
      counter--;    // counter–clockwise
    }
  }

  lastStateCLK = currentStateCLK;
}

void setup() {
  Serial.begin(115200);
  Wire.begin(4, 15);  // SDA = GPIO 4, SCL = GPIO 15


  // ---------------- OLED INIT ----------------
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 allocation failed");
    while (true);
  }
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(WHITE);

  // ---------------- ROTARY ENCODER INIT ----------------
  pinMode(pinCLK, INPUT_PULLUP);
  pinMode(pinDT, INPUT_PULLUP);
  pinMode(pinSW, INPUT_PULLUP);

  lastStateCLK = digitalRead(pinCLK);
  attachInterrupt(digitalPinToInterrupt(pinCLK), readEncoder, CHANGE);

  // Initial screen
  display.clearDisplay();
  display.setCursor(0, 20); //px from (top, leftt)
  display.print("Count: ");
  display.print(counter);
  display.display(); //pushes internal buffer to display
}

void flashNotification() {
  // Flash message
  display.clearDisplay();
  display.setCursor(10, 20);
  display.setTextSize(2);
  display.println("Button!");
  display.display();

  delay(400);

  // Return to counter
  display.clearDisplay();
  display.setCursor(0, 20);
  display.setTextSize(2);
  display.print("Count: ");
  display.print(counter);
  display.display();
}

void loop() {
  // ------------------- BUTTON CHECK -------------------
  if (digitalRead(pinSW) == LOW) {
    if (millis() - lastButtonPress > 300) {
      flashNotification();
      lastButtonPress = millis();
    }
  }

  // ------------------- UPDATE DISPLAY -----------------
  static int lastDisplayed = 999999;

  if (counter != lastDisplayed) {
    display.clearDisplay();
    display.setCursor(0, 20);
    display.setTextSize(2);
    display.print("Count: ");
    display.print(counter);
    display.display();

    lastDisplayed = counter;
  }

  delay(10);
}

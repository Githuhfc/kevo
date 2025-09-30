#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ===== OLED CONFIG =====
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ===== PINS =====
const int pirPin = 23;       // PIR sensor digital output
const int ldrPin = 34;       // LDR analog input
const int ledPin = 18;       // LED output
const int buzzerPin = 22;    // Active buzzer output

// ===== VARIABLES =====
bool armed = true;            // System starts armed
int motionCount = 0;          // Number of motions detected
int dayNightThreshold = 1500; // Adjust this after testing (0-4095)

void setup() {
  Serial.begin(9600);

  pinMode(pirPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  // I2C pins chosen manually: SDA=21, SCL=19
  Wire.begin(21, 19);

  // Init OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found!");
    for (;;); // Stop if OLED not detected
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);
  display.println("Midega's NightGUARD");
  display.display();
  delay(2000);
  display.clearDisplay();
}

void loop() {
  int ldrValue = analogRead(ldrPin);
  int pirValue = digitalRead(pirPin);

  bool isNight = (ldrValue < dayNightThreshold);

  // ===== Display current status =====
  display.clearDisplay();
  display.setCursor(0,0);
  display.print("Mode: ");
  display.println(isNight ? "NIGHT" : "DAY");
  display.setCursor(0,16);
  display.print("Armed: ");
  display.println(armed ? "YES" : "NO");
  display.setCursor(0,32);
  display.print("Motion: ");
  display.println(motionCount);
  display.display();

  // ===== Motion detected =====
  if (armed && pirValue == HIGH) {
    motionCount++;
    Serial.println("Motion detected!");

    // Show alarm on OLED
    display.clearDisplay();
    display.setCursor(0,0);
    display.println("ALARM TRIGGERED!");
    display.setCursor(0,16);
    display.print("Mode: ");
    display.println(isNight ? "NIGHT" : "DAY");
    display.setCursor(0,32);
    display.print("Motion: ");
    display.println(motionCount);
    display.display();

    if (isNight) {
      // Night mode → continuous alarm
      digitalWrite(ledPin, HIGH);
      digitalWrite(buzzerPin, HIGH);
      delay(2000); // 2 sec alarm
      digitalWrite(ledPin, LOW);
      digitalWrite(buzzerPin, LOW);
    } else {
      // Day mode → 4 short signals
      for (int i=0; i<4; i++) {
        digitalWrite(buzzerPin, HIGH);
        digitalWrite(ledPin, HIGH);
        delay(200);
        digitalWrite(buzzerPin, LOW);
        digitalWrite(ledPin, LOW);
        delay(200);
      }
    }
  }

  delay(200); // Small loop delay
}
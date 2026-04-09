#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_GFX.h>
#include <WiFi.h>

#define SCREEN_WIDTH 128  
#define SCREEN_HEIGHT 64 
#define OLED_RESET    -1

// ==========================================
// TWOJE WYMAGANE PINY
// ==========================================
const int PIN_RED = 1;
const int PIN_BLUE = 0;
const int PIN_GREEN = 2;
const int PIN_SENSOR = 3; 
const int PIN_SDA = 20;   // Wymuszone SDA na RX
const int PIN_SCL = 21;   // Wymuszone SCL na TX

// ==========================================
// KALIBRACJA
// ==========================================
const int R_MIN = 260;   
const int G_MIN = 207;
const int B_MIN = 240;

const int R_MAX = 2254; 
const int G_MAX = 1418;
const int B_MAX = 1370;


Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
int currentValue = 0;


void setup() {
  WiFi.mode(WIFI_OFF); 
  analogReadResolution(12);

  pinMode(PIN_GREEN, OUTPUT);
  pinMode(PIN_BLUE, OUTPUT);
  pinMode(PIN_RED, OUTPUT);
  pinMode(PIN_SENSOR, INPUT); 

  // Wymuszenie komunikacji I2C na nietypowych pinach
  Wire.begin(PIN_SDA, PIN_SCL);

  // Próba uruchomienia ekranu
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    // TRYB AWARYJNY: Jeśli ekran nie odpowiada, migamy na czerwono!
    while(true) {
      digitalWrite(PIN_RED, HIGH);
      digitalWrite(PIN_GREEN, LOW);
      digitalWrite(PIN_BLUE, LOW);
      delay(300);
      digitalWrite(PIN_RED, LOW);
      delay(300);
    }
  }

  display.setRotation(2);
  display.clearDisplay();
  display.display();
}

void loop() {

  digitalWrite(PIN_RED, HIGH);
  digitalWrite(PIN_GREEN, LOW);
  digitalWrite(PIN_BLUE, LOW);
  delay(200); 
  int r_raw = analogRead(PIN_SENSOR);

  digitalWrite(PIN_RED, LOW);
  digitalWrite(PIN_GREEN, HIGH);
  digitalWrite(PIN_BLUE, LOW);
  delay(200);
  int g_raw = analogRead(PIN_SENSOR);

  digitalWrite(PIN_RED, LOW);
  digitalWrite(PIN_GREEN, LOW);
  digitalWrite(PIN_BLUE, HIGH);
  delay(200);
  int b_raw = analogRead(PIN_SENSOR);

  digitalWrite(PIN_BLUE, LOW);





  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.print("R:"); display.print(r_raw);

  display.setCursor(0, 12);
  display.print("G:"); display.print(g_raw);

  display.setCursor(0, 24);
  display.print("B:"); display.print(b_raw);

  display.drawLine(0, 36, 128, 36, SSD1306_WHITE);

  display.setCursor(0, 46);
  display.setTextSize(2); 
  display.print("Calibration");

  display.display();
  delay(20); 
}
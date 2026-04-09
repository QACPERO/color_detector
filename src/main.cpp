#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_GFX.h>

// Konfiguracja ekranu OLED
#define SCREEN_WIDTH 128  
#define SCREEN_HEIGHT 64 
#define OLED_RESET    -1

// Definicje pinów
const int PIN_RED = 1;
const int PIN_BLUE = 0;
const int PIN_GREEN = 2;
const int PIN_SENSOR = 9;
const int PIN_SDA = 20;
const int PIN_SCL = 21; 

// ==========================================
// 🛠️ KALIBRACJA - PODMIEŃ NA SWOJE ZMIERZONE WARTOŚCI!
// ==========================================
const int R_MIN = 0;   
const int G_MIN = 0;
const int B_MIN = 0;

const int R_MAX = 400; 
const int G_MAX = 204;
const int B_MAX = 98;
// ==========================================

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  pinMode(PIN_GREEN, OUTPUT);
  pinMode(PIN_BLUE, OUTPUT);
  pinMode(PIN_RED, OUTPUT);
  pinMode(PIN_SENSOR, INPUT); 

  Wire.begin(PIN_SDA, PIN_SCL);

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }

  display.setRotation(2); // Obrót ekranu
  display.clearDisplay();
  display.display();
}

void loop() {
  // ------------------------------------------------
  // KROK 1: SEKWENCYJNY POMIAR KOLORÓW
  // ------------------------------------------------
  digitalWrite(PIN_RED, HIGH);
  digitalWrite(PIN_GREEN, LOW);
  digitalWrite(PIN_BLUE, LOW);
  delay(60); 
  int r_raw = analogRead(PIN_SENSOR);

  digitalWrite(PIN_RED, LOW);
  digitalWrite(PIN_GREEN, HIGH);
  digitalWrite(PIN_BLUE, LOW);
  delay(60);
  int g_raw = analogRead(PIN_SENSOR);

  digitalWrite(PIN_RED, LOW);
  digitalWrite(PIN_GREEN, LOW);
  digitalWrite(PIN_BLUE, HIGH);
  delay(60);
  int b_raw = analogRead(PIN_SENSOR);

  digitalWrite(PIN_BLUE, LOW); // Wyłączamy po pomiarach

  // ------------------------------------------------
  // KROK 2: NORMALIZACJA JASNOŚCI
  // ------------------------------------------------
  int r_norm = map(r_raw, R_MIN, R_MAX, 0, 255);
  int g_norm = map(g_raw, G_MIN, G_MAX, 0, 255);
  int b_norm = map(b_raw, B_MIN, B_MAX, 0, 255);

  r_norm = constrain(r_norm, 0, 255);
  g_norm = constrain(g_norm, 0, 255);
  b_norm = constrain(b_norm, 0, 255);

  int max_kolor = max(r_norm, max(g_norm, b_norm));
  if (max_kolor > 0) {
    float mnoznik = 255.0 / max_kolor;
    r_norm = (int)(r_norm * mnoznik);
    g_norm = (int)(g_norm * mnoznik);
    b_norm = (int)(b_norm * mnoznik);
  }

  // ------------------------------------------------
  // KROK 3: ROZPOZNAWANIE
  // ------------------------------------------------
  String nazwaKoloru = "NIEZNANY";

  if (r_norm > 200 && g_norm < 180 && b_norm < 180) { nazwaKoloru = "CZERWONY"; } 
  else if (r_norm < 180 && g_norm > 200 && b_norm < 180) { nazwaKoloru = "ZIELONY"; } 
  else if (r_norm < 180 && g_norm < 180 && b_norm > 200) { nazwaKoloru = "NIEBIESKI"; } 
  else if (r_norm > 200 && g_norm > 200 && b_norm < 180) { nazwaKoloru = "ZOLTY"; } 
  else if (r_norm > 200 && g_norm < 180 && b_norm > 200) { nazwaKoloru = "MAGENTA"; } 
  else if (r_norm < 180 && g_norm > 200 && b_norm > 200) { nazwaKoloru = "CYJAN"; } 
  else if (r_norm > 200 && g_norm > 200 && b_norm > 200) { nazwaKoloru = "BIALY"; }
  
  if (r_raw < R_MIN + 30 && g_raw < G_MIN + 30 && b_raw < B_MIN + 30) {
    nazwaKoloru = "CZARNY";
  }

  // ------------------------------------------------
  // KROK 4: INTERFEJS GRAFICZNY NA OLED
  // ------------------------------------------------
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  // --- PASEK R ---
  display.setCursor(0, 0);
  display.print("R:"); display.print(r_norm);
  display.drawRect(35, 0, 93, 8, SSD1306_WHITE); // Ramka zewnętrzna
  display.fillRect(35, 0, map(r_norm, 0, 255, 0, 93), 8, SSD1306_WHITE); // Wypełnienie paska

  // --- PASEK G ---
  display.setCursor(0, 12);
  display.print("G:"); display.print(g_norm);
  display.drawRect(35, 12, 93, 8, SSD1306_WHITE);
  display.fillRect(35, 12, map(g_norm, 0, 255, 0, 93), 8, SSD1306_WHITE);

  // --- PASEK B ---
  display.setCursor(0, 24);
  display.print("B:"); display.print(b_norm);
  display.drawRect(35, 24, 93, 8, SSD1306_WHITE);
  display.fillRect(35, 24, map(b_norm, 0, 255, 0, 93), 8, SSD1306_WHITE);

  // --- LINIA ODDZIELAJĄCA ---
  display.drawLine(0, 36, 128, 36, SSD1306_WHITE);

  // --- DUŻY NAPIS KOLORU NA DOLE ---
  display.setCursor(0, 44);
  display.setTextSize(2); 
  display.print(nazwaKoloru);

  // Wyświetlenie całości
  display.display();

  delay(20); 
}
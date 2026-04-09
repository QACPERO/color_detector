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
const int PIN_SDA = 20;   
const int PIN_SCL = 21;   

// ==========================================
// KALIBRACJA
// ==========================================
const int R_MIN = 470;   
const int G_MIN = 255;
const int B_MIN = 275;

const int R_MAX = 2488; 
const int G_MAX = 1370;
const int B_MAX = 1325;


Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
int currentValue = 0;

//wartosci kolorow
int red[3] = {238, 60, 52};
int green[3] = {75, 142, 72};
int blue[3] = {96, 172, 227};
int orange[3] = {255, 98, 49};
int yellow[3] = {255, 230, 222};
int black[3] = {0, 0, 0};
int white[3] = {255, 255, 255};


void setup() {
  WiFi.mode(WIFI_OFF); 
  analogReadResolution(12);

  pinMode(PIN_GREEN, OUTPUT);
  pinMode(PIN_BLUE, OUTPUT);
  pinMode(PIN_RED, OUTPUT);
  pinMode(PIN_SENSOR, INPUT); 

  Wire.begin(PIN_SDA, PIN_SCL);

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }

  display.setRotation(2); //ekran jest zamontwiony do gory nogami
  display.clearDisplay();
  display.display();
}

void loop() {
  //odczyt wartosci z czujnika dla kazdego koloru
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

  // mapowanei kolorow do zakresu 0-255
  int r_mapped = map(r_raw, R_MIN, R_MAX, 0, 255);
  int g_mapped = map(g_raw, G_MIN, G_MAX, 0, 255);
  int b_mapped = map(b_raw, B_MIN, B_MAX, 0, 255);

  if (r_mapped < 0) r_mapped = 0;
  if (r_mapped > 255) r_mapped = 255;
  if (g_mapped < 0) g_mapped = 0;
  if (g_mapped > 255) g_mapped = 255;
  if (b_mapped < 0) b_mapped = 0;
  if (b_mapped > 255) b_mapped = 255;




  //obliczanie odległości do kolorów
  int distance_red = sqrt(pow(r_mapped - red[0], 2) + pow(g_mapped - red[1], 2) + pow(b_mapped - red[2], 2));
  int distance_green = sqrt(pow(r_mapped - green[0], 2) + pow(g_mapped - green[1], 2) + pow(b_mapped - green[2], 2));
  int distance_blue = sqrt(pow(r_mapped - blue[0], 2) + pow(g_mapped - blue[1], 2) + pow(b_mapped - blue[2], 2));
  int distance_orange = sqrt(pow(r_mapped - orange[0], 2) + pow(g_mapped - orange[1], 2) + pow(b_mapped - orange[2], 2));
  int distance_yellow = sqrt(pow(r_mapped - yellow[0], 2) + pow(g_mapped - yellow[1], 2) + pow(b_mapped - yellow[2], 2));
  int distance_black = sqrt(pow(r_mapped - black[0], 2) + pow(g_mapped - black[1], 2) + pow(b_mapped - black[2], 2));
  int distance_white = sqrt(pow(r_mapped - white[0], 2) + pow(g_mapped - white[1], 2) + pow(b_mapped - white[2], 2));

  //znajdowanie najmniejszej odległości
  int min_distance = min(min(min(min(min(min(distance_red, distance_green), distance_blue), distance_orange), distance_yellow), distance_black), distance_white);
  String color_name;
  if (min_distance == distance_red) {
    color_name = "RED";
  } else if (min_distance == distance_green) {
    color_name = "GREEN";
  } else if (min_distance == distance_blue) {
    color_name = "BLUE";
  } else if (min_distance == distance_orange) {
    color_name = "ORANGE";
  } else if (min_distance == distance_yellow) {
    color_name = "YELLOW";
  } else if (min_distance == distance_black) {
    color_name = "BLACK";
  } else if (min_distance == distance_white) {
    color_name = "WHITE";
  } else {
    color_name = "UNKNOWN";
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  // red
  display.setCursor(0, 0);
  display.print("R:"); display.print(r_mapped);
  display.drawRect(35, 0, 93, 8, SSD1306_WHITE); // Ramka zewnętrzna
  display.fillRect(35, 0, map(r_mapped, 0, 255, 0, 93), 8, SSD1306_WHITE); // Wypełnienie paska

  // green
  display.setCursor(0, 12);
  display.print("G:"); display.print(g_mapped);
  display.drawRect(35, 12, 93, 8, SSD1306_WHITE);
  display.fillRect(35, 12, map(g_mapped, 0, 255, 0, 93), 8, SSD1306_WHITE);

  // blue 
  display.setCursor(0, 24);
  display.print("B:"); display.print(b_mapped);
  display.drawRect(35, 24, 93, 8, SSD1306_WHITE);
  display.fillRect(35, 24, map(b_mapped, 0, 255, 0, 93), 8, SSD1306_WHITE);

  display.drawLine(0, 36, 128, 36, SSD1306_WHITE);


  display.setCursor(0, 48);
  display.setTextSize(2); 
  display.print(color_name);

  display.display();

  delay(20);
}
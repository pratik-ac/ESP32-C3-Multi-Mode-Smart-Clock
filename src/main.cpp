#include <WiFi.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <time.h>

// ---------- OLED SETTINGS ----------
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ---------- WIFI SETTINGS ----------
const char* ssid = "OnePlus8T";      
const char* password = "12345678"; 

// ---------- NTP SETTINGS ----------
const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 20700;      // Nepal GMT +5:45 = 5*3600 + 45*60
const int daylightOffset_sec = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);

  // I2C init
  Wire.begin(8, 9); // SDA=8, SCL=9

  // OLED init
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found!");
    while (1);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // Connect WiFi
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Connecting WiFi...");
  display.display();

  WiFi.begin(ssid, password);

  int counter = 0;
  while(WiFi.status() != WL_CONNECTED && counter < 60){ 
    delay(500);
    Serial.print(".");
    counter++;
  }


  Serial.println("\nWiFi Connected!");
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("WiFi Connected!");
  display.display();
  delay(1000);

  // Init NTP
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
}

void loop() {
  struct tm timeinfo;

  if (!getLocalTime(&timeinfo)) {
    Serial.println("Failed to get time");
    delay(1000);
    return;
  }

  // Format time & date
  char timeStr[16];
  char dateStr[16];
  strftime(timeStr, sizeof(timeStr), "%H:%M:%S", &timeinfo);
  strftime(dateStr, sizeof(dateStr), "%d-%m-%Y", &timeinfo);

  // Display on OLED
  display.clearDisplay();

  // Date
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(dateStr);

  // Time big
  display.setTextSize(2);
  display.setCursor(10, 25);
  display.println(timeStr);

  display.display();

  delay(1000); // update every second
}


ino_content = """#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
#define SOIL_PIN A3
#define DHT_PIN 2
#define DHT_TYPE DHT11
#define TRIG_PIN 4
#define ECHO_PIN 5
#define PUMP_PIN 3
DHT dht(DHT_PIN, DHT_TYPE);
const int DRY_THRESHOLD = 600;
const int TANK_LOW_CM = 25;
void setup() {
Serial.begin(9600);
pinMode(TRIG_PIN, OUTPUT);
pinMode(ECHO_PIN, INPUT);
pinMode(PUMP_PIN, OUTPUT);
digitalWrite(PUMP_PIN, LOW);
dht.begin();
if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
for (;;);
}
display.clearDisplay();
display.setTextSize(1);
display.setTextColor(SSD1306_WHITE);
display.setCursor(0, 20);
display.println(F("Green Pulse Tech"));
display.println(F("Smart Watering Sys"));
display.display();
delay(2000);
}
long readWaterDistanceCm() {
digitalWrite(TRIG_PIN, LOW);
delayMicroseconds(2);
digitalWrite(TRIG_PIN, HIGH);
delayMicroseconds(10);
digitalWrite(TRIG_PIN, LOW);
long duration = pulseIn(ECHO_PIN, HIGH, 30000);
if (duration == 0) return -1;
return duration * 0.034 / 2;
}
void loop() {
int soilValue = analogRead(SOIL_PIN);
float humidity = dht.readHumidity();
float temp = dht.readTemperature();
long distanceCm = readWaterDistanceCm();
bool tankLow = (distanceCm > TANK_LOW_CM || distanceCm < 0);
bool soilDry = (soilValue > DRY_THRESHOLD);
bool pumpOn = soilDry && !tankLow;
digitalWrite(PUMP_PIN, pumpOn ? HIGH : LOW);
display.clearDisplay();
display.setCursor(0, 0);
display.print(F("Soil: "));
display.println(soilDry ? F("DRY") : F("WET"));
display.print(F("Val : "));
display.println(soilValue);
display.print(F("Temp: "));
display.print(isnan(temp) ? 0 : temp, 1);
display.println(F(" C"));
display.print(F("Hum : "));
display.print(isnan(humidity) ? 0 : humidity, 0);
display.println(F(" %"));
display.print(F("Tank: "));
if (distanceCm < 0) {
display.println(F("ERR"));
} else {
display.print(distanceCm);
display.println(tankLow ? F("cm LOW") : F("cm OK"));
}
display.print(F("Pump: "));
display.println(pumpOn ? F("ON") : F("OFF"));
display.display();
delay(1000);
}
"""
with open(os.path.join(base_dir, "code", "smart_watering_system.ino"), "w", encoding="utf-8") as f:
f.write(ino_content)
Generate placeholder/summary PDF for hardware/schematic_easyeda.pdf
from reportlab.lib.pagesizes import letter
from reportlab.pdfgen import canvas
pdf_path = os.path.join(base_dir, "hardware", "schematic_easyeda.pdf")
c = canvas.Canvas(pdf_path, pagesize=letter)
c.setFont("Helvetica-Bold", 16)
c.drawString(72, 740, "Smart Automatic Plant Watering System - EasyEDA Schematic")
c.setFont("Helvetica", 11)
c.drawString(72, 710, "Project: Green Pulse Technologies | Rev: 1.0 | Date: 2026-06-01")
c.drawString(72, 680, "Components:")
items = [
"- U1: Battery (9V power supply)",
"- U2: 2-pin connector terminal (DC Water Pump)",
"- U3: Soil Moisture Sensor (+, S -> A3, -)",
"- U4: TIP122 NPN Darlington Transistor (Base <- D3, Collector/Emitter driving pump)",
"- U5: OLED 0.96" SSD1306 (VCC, GND, SCL, SDA)",
"- P1: Arduino UNO R3",
"- P2: JSN-SR04T Waterproof Ultrasonic Sensor (TRIG -> D4, ECHO -> D5)",
"- DHT11: Temperature & Humidity Sensor (DAT -> D2)",
]
y = 660
for item in items:
c.drawString(90, y, item)
y -= 20
c.save()

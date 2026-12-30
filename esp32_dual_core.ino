// 10 Sensors + OLED - ESP32 Dual Core Parallel Processing
// Core 0: Read sensors continuously
// Core 1: Update OLED display
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

#define DHTPIN 4
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

#define GAS_PIN 34
#define LDR_PIN 35
#define POT1 32
#define POT2 33
#define POT3 25
#define POT4 26
#define POT5 27
#define TRIG_PIN 5
#define ECHO_PIN 18
#define PIR_PIN 19

// Shared data between cores
struct SensorData {
  float temp, hum, distance;
  int gas, light, pressure, flow, level, vibration, current, motion;
};
SensorData data;
SemaphoreHandle_t mutex;

float readDistance() {
  digitalWrite(TRIG_PIN, LOW); delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH);
  return duration * 0.034 / 2;
}

// CORE 0 TASK: Read all sensors
void sensorTask(void *parameter) {
  for (;;) {
    SensorData local;
    local.temp = dht.readTemperature();
    local.hum = dht.readHumidity();
    local.gas = analogRead(GAS_PIN);
    local.light = analogRead(LDR_PIN);
    local.pressure = analogRead(POT1);
    local.flow = analogRead(POT2);
    local.level = analogRead(POT3);
    local.vibration = analogRead(POT4);
    local.current = analogRead(POT5);
    local.distance = readDistance();
    local.motion = digitalRead(PIR_PIN);

    if (xSemaphoreTake(mutex, portMAX_DELAY)) {
      data = local;
      xSemaphoreGive(mutex);
    }
    vTaskDelay(100 / portTICK_PERIOD_MS); // 10 times per second
  }
}

// CORE 1 TASK: Update OLED + Serial
void displayTask(void *parameter) {
  for (;;) {
    SensorData local;
    if (xSemaphoreTake(mutex, portMAX_DELAY)) {
      local = data;
      xSemaphoreGive(mutex);
    }
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0, 0);
    display.printf("T:%.1fC H:%.0f%%\n", local.temp, local.hum);
    display.printf("Gas:%d Lgt:%d\n", local.gas, local.light);
    display.printf("Prs:%d Flw:%d\n", local.pressure, local.flow);
    display.printf("Lvl:%d Vib:%d\n", local.level, local.vibration);
    display.printf("Cur:%d Dst:%.0fcm\n", local.current, local.distance);
    display.printf("Motion:%s", local.motion ? "YES" : "NO");
    display.display();
    vTaskDelay(500 / portTICK_PERIOD_MS); // update 2 times per second
  }
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  dht.begin();
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(PIR_PIN, INPUT);
  mutex = xSemaphoreCreateMutex();

  xTaskCreatePinnedToCore(sensorTask, "Sensors", 4096, NULL, 1, NULL, 0);
  xTaskCreatePinnedToCore(displayTask, "Display", 4096, NULL, 1, NULL, 1);
  Serial.println("Dual core started: Core0=Sensors, Core1=Display");
}

void loop() {
  // Empty - both cores working in parallel
  vTaskDelay(1000 / portTICK_PERIOD_MS);
}

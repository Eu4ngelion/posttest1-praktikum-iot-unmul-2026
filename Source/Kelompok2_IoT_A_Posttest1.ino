// == BLYNK
#define BLYNK_TEMPLATE_ID "TMPL6OLCWV6lg"
#define BLYNK_TEMPLATE_NAME "Posttest1 ESP8266"
#define BLYNK_AUTH_TOKEN "WT0Xj4oT0RQ4WhJB6EOYnQr0BBbdOuam"

// == Library
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// == WiFi
const char* ssid = "Universitas Mulawarman";
const char* pass = "";

// == Pin ESP32
#define MQ_PIN 1
#define LED1 5
#define LED2 7
#define LED3 8

// == Variabel
int gasValue = 0;
int gasMode = 1;  // 1 = AUTO, 0 = MANUAL

int led1_manual, led2_manual, led3_manual;

// Timer millis
unsigned long previousMillis = 0;
unsigned long startMillis = 0;
const int interval = 250;

bool ledState = LOW;
bool blinking = false;
bool isPause = false;

int activeLED = 0;
unsigned long duration = 0;

BlynkTimer timer;

// VIRTUAL PIN BLYNK 
BLYNK_WRITE(V1) { // Slider gas manual
  if (gasMode == 0) {
    gasValue = param.asInt();
  }
}

BLYNK_WRITE(V2) { // Mode switch
  gasMode = param.asInt();
}

BLYNK_WRITE(V6) { led1_manual = param.asInt(); }
BLYNK_WRITE(V7) { led2_manual = param.asInt(); }
BLYNK_WRITE(V8) { led3_manual = param.asInt(); }

// SENSOR
void sendMQSensorData() {
  int mqValue = map(analogRead(MQ_PIN), 0, 4095, 0, 1000);

  Blynk.virtualWrite(V0, mqValue);

  if (gasMode == 1) {
    gasValue = mqValue;
  }
}
 
void setup() {
  Serial.begin(115200);

  pinMode(MQ_PIN, INPUT);
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(1000L, sendMQSensorData);
}

void loop() {
  Blynk.run();
  timer.run();

  unsigned long currentMillis = millis();


  // Mode Gas Manual
  if (gasMode == 0) {

    // Jika Gas = 0, Kontrol LED Manual
    if (gasValue == 0) {
      blinking = false;
      activeLED = 0;

      digitalWrite(LED1, led1_manual);
      Blynk.virtualWrite(V3, led1_manual);
      digitalWrite(LED2, led2_manual);
      Blynk.virtualWrite(V4, led2_manual);
      digitalWrite(LED3, led3_manual);
      Blynk.virtualWrite(V5, led3_manual);
    } 
    else {
      // Kontrol Level Gas dengan Slider
      handleAuto(currentMillis);
    }
  }

  // == Mode Gas Sensor MQ
  else {
    handleAuto(currentMillis);
  }
}

// == Fungsi Mode Sensor
void handleAuto(unsigned long currentMillis) {

  int newMode = 0;

  if (gasValue > 0 && gasValue <= 200) {
    newMode = 1;
  } 
  else if (gasValue > 200 && gasValue <= 500) {
    newMode = 2;
  } 
  else if (gasValue > 500) {
    newMode = 3;
  }

  // Jika mode led berubah, transisi
  if (newMode != 0 && newMode != activeLED) {

    activeLED = newMode;

    if (newMode == 1) duration = 3000;
    else if (newMode == 2) duration = 5000;
    else duration = 7000;

    startMillis = currentMillis;
    previousMillis = currentMillis;

    blinking = true;
    isPause = false;
    ledState = LOW;

    digitalWrite(LED1, LOW);
    digitalWrite(LED2, LOW);
    digitalWrite(LED3, LOW);
    Blynk.virtualWrite(V3, 0);
    Blynk.virtualWrite(V4, 0);
    Blynk.virtualWrite(V5, 0);
  }

  int ledPin = (activeLED == 1) ? LED1 :
               (activeLED == 2) ? LED2 : LED3;

  if (blinking) {

    // Berkediip
    if (!isPause) {

      if (currentMillis - previousMillis >= interval) {
        previousMillis = currentMillis;
        ledState = !ledState;
        digitalWrite(ledPin, ledState);
      }

      //  durasi selesai, pause
      if (currentMillis - startMillis >= duration) {
        digitalWrite(ledPin, LOW);
        isPause = true;
        startMillis = currentMillis;
      }
    }

    // jeda 2 detik
    else {

      if (currentMillis - startMillis >= 2000) {
        isPause = false;
        startMillis = currentMillis;
      }
    }
  }
}

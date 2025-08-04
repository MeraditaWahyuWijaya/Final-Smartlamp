#include <Arduino.h>
#define BLYNK_TEMPLATE_ID "TMPL6VMRGnx8I"
#define BLYNK_TEMPLATE_NAME "ESP32 Project"
#define BLYNK_AUTH_TOKEN "V3DQn6Q1O69nd67JiuJp8Ul63WhitR2S"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

#define sensorPin 34
#define ledPin 17
#define switchPin 12

char ssid[] = "minimal modal";
char pass[] = "JAKEEE05";

int mode = 1;
int lastSwitch = HIGH;

BlynkTimer timer;

const int pwmChannel = 0;
const int freq = 5000;
const int resolution = 8;

void sendLDR()
{
  int sensorValue = analogRead(sensorPin);
  Blynk.virtualWrite(V1, sensorValue);
  Blynk.virtualWrite(V2, mode);

  if (mode == 1)
    Blynk.virtualWrite(V3, "Tidur");
  else if (mode == 2)
    Blynk.virtualWrite(V3, "Santai");
  else if (mode == 3)
    Blynk.virtualWrite(V3, "Kerja");
}

BLYNK_WRITE(V0)
{
  mode = param.asInt();
  sendLDR();
}

void setup()
{
  Serial.begin(115200);

  pinMode(sensorPin, INPUT);
  pinMode(switchPin, INPUT_PULLUP);

  ledcSetup(pwmChannel, freq, resolution);
  ledcAttachPin(ledPin, pwmChannel);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  timer.setInterval(1000L, sendLDR);
}

void loop()
{
  Blynk.run();
  timer.run();

  int sensorValue = analogRead(sensorPin);
  Serial.println(sensorValue);
  int switchState = digitalRead(switchPin);

  if (switchState == LOW && lastSwitch == HIGH)
  {
    mode++;
    if (mode > 3)
      mode = 1;

    Serial.print("Mode Sekarang: ");
    Serial.println(mode);

    Blynk.virtualWrite(V0, mode);
    sendLDR();

    delay(300);
  }
  lastSwitch = switchState;

  if (mode == 1)
  {
    // Mode 1: LED selalu mati
    ledcWrite(pwmChannel, 0);
  }
  else if (mode == 2)
  {
    // Mode 2: remang jika < 751, mati jika >= 751
    if (sensorValue < 751)
    {
      ledcWrite(pwmChannel, 100); // remang
    }
    else
    {
      ledcWrite(pwmChannel, 0); // mati
    }
  }
  else if (mode == 3)
  {
    // Mode 3: LED selalu nyala penuh
    ledcWrite(pwmChannel, 255);
  }

  delay(200);
}
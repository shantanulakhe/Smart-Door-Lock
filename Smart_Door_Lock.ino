#define BLYNK_PRINT Serial
#define BLYNK_TEMPLATE_ID "TMPL38DmguWsQ"
#define BLYNK_TEMPLATE_NAME "Smart Door Lock"
#define BLYNK_AUTH_TOKEN "your token"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <ESP32Servo.h>

char ssid[] = "Wokwi-GUEST";
char pass[] = "";

Servo doorLock;
int servoPin = 32;

BLYNK_WRITE(V1) {
  int buttonState = param.asInt();
  if (buttonState == 1) {
    doorLock.write(90);
    Serial.println("Door Unlocked!");
  } else {
    doorLock.write(0);
    Serial.println("Door Locked!");
  }
}

void setup() {
  Serial.begin(115200);
  delay(500);

  ESP32PWM::allocateTimer(0);
  doorLock.setPeriodHertz(50);
  doorLock.attach(servoPin, 500, 2400);
  doorLock.write(0);

  Serial.print("WiFi connecting");
  WiFi.begin(ssid, pass, 6);
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");

  Blynk.config(BLYNK_AUTH_TOKEN);
  Blynk.connect();
}

void loop() {
  Blynk.run();
}

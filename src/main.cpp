#define BLYNK_TEMPLATE_ID "TMPL6P7LLt7A5"
#define BLYNK_TEMPLATE_NAME "SmartDoorbell"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN_HERE"
#define BLYNK_PRINT Serial
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
char ssid[] = "Wokwi-GUEST";
char pass[] = "";
#define BUTTON_PIN 18
#define LED_PIN 19
int ringCount = 0;
bool lastButtonState = HIGH;
bool currentButtonState = HIGH;
BlynkTimer timer;
void checkButton() {
  currentButtonState = digitalRead(BUTTON_PIN);
  if (currentButtonState == LOW && lastButtonState == HIGH) {
    ringCount++;
    digitalWrite(LED_PIN, HIGH);
    Blynk.virtualWrite(V0, 1);
    Blynk.virtualWrite(V1, ringCount);
    Serial.print("Doorbell pressed! Count: ");
    Serial.println(ringCount);
    delay(500);
  }
  if (currentButtonState == HIGH && lastButtonState == LOW) {
    digitalWrite(LED_PIN, LOW);
    Blynk.virtualWrite(V0, 0);
  }
  lastButtonState = currentButtonState;
}
void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  timer.setInterval(100L, checkButton);
  Serial.println("Smart Doorbell - Roll No: 2207007");
}
void loop() {
  Blynk.run();
  timer.run();
}
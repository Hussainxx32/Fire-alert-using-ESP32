#define BLYNK_TEMPLATE_ID "TMPL6Mlv6iGdZ"
#define BLYNK_TEMPLATE_NAME "fire alert using ESP32"
#define BLYNK_AUTH_TOKEN "" //hidden for privacy reasons

#include <WiFi.h>            // to connect WIFI to ESP32
#include <WiFiClient.h>      // to manage WIFI connection
#include <BlynkSimpleEsp32.h>

char ssid[] = "";  //hidden for privacy reasons
char pass[] = "";   //hidden for privacy reasons

#define flamedata 18  // connect the flame sensor to ESP32
#define led 2         // connect the LED to ESP32
#define buzzer 5      // connect a passive Buzzer to ESP32

int value = LOW;
bool alertsent = false;

void setup() {
  Serial.begin(115200);

  pinMode(buzzer, OUTPUT);
  pinMode(led, OUTPUT);
  pinMode(flamedata, INPUT);

  digitalWrite(buzzer, LOW);
  digitalWrite(led, LOW);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass); // connect to WIFI and Blynk cloud
}

void loop() {
  Blynk.run(); // this command keeps the app working

  int value = digitalRead(flamedata);  // this variable stores the sensor reading (HIGH or LOW)

  if (value == LOW && alertsent == false) {   // inverted logic "flame sensor"
    digitalWrite(led, HIGH);        // turn the LED on
    tone(buzzer, 1000);
    delay(500);
    tone(buzzer, 1500);
    delay(500);
    noTone(buzzer);
    Blynk.logEvent("alert_fire");   // send the notification to the Blynk app
    Serial.println("Fire detected!");
    alertsent = true;               // avoid spamming notifications
  }

  if (value == HIGH) {
    digitalWrite(led, LOW);
    noTone(buzzer);
    alertsent = false;
  }

  delay(500);
}


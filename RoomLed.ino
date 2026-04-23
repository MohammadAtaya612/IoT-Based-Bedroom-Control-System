#include "WiFi.h"
#include "Adafruit_MQTT.h"
#include "Adafruit_MQTT_Client.h"

// WiFi credentials
#define WLAN_SSID       "-"
#define WLAN_PASS       "-"

// Adafruit IO credentials
#define AIO_SERVER      "-"
#define AIO_SERVERPORT  -
#define AIO_USERNAME    "-"


// LED pin
#define RELAY_START_PIN_Room    2

WiFiClient client;
Adafruit_MQTT_Client mqtt(&client, AIO_SERVER, AIO_SERVERPORT, AIO_USERNAME, AIO_KEY);

// Feed for MQTT
Adafruit_MQTT_Subscribe room_On_Off = Adafruit_MQTT_Subscribe(&mqtt, AIO_USERNAME "/feeds/roomled");

void setup() {
  pinMode(RELAY_START_PIN_Room, OUTPUT);

  // LED OFF at boot (active LOW relay)
  digitalWrite(RELAY_START_PIN_Room, HIGH);

  Serial.begin(115200);
  delay(200);
  Serial.println("Starting Room LED Control...");

  WiFi.begin(WLAN_SSID, WLAN_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("WiFi connected");

  mqtt.subscribe(&room_On_Off);
}

void loop() {
  MQTT_connect();

  Adafruit_MQTT_Subscribe *subscription;
  while ((subscription = mqtt.readSubscription(50))) {
    if (subscription == &room_On_Off) {
      String cmd = (char *)room_On_Off.lastread;
      Serial.print("Room LED cmd: "); Serial.println(cmd);
      if (cmd == "ON") {
        digitalWrite(RELAY_START_PIN_Room, LOW);   // LED ON
      } else if (cmd == "OFF") {
        digitalWrite(RELAY_START_PIN_Room, HIGH);  // LED OFF
      }
    }
  }
}

void MQTT_connect() {
  int8_t ret;
  if (mqtt.connected()) {
    return;
  }
  while ((ret = mqtt.connect()) != 0) {
    mqtt.disconnect();
    delay(1000);
  }
}

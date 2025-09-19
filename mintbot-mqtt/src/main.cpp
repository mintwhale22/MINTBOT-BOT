#include <WiFi.h>
#include <PubSubClient.h>
#include <Arduino.h>

String ssid = "MINTWHALE-2G";
String password = "3432123456";

// RabbitMQ MQTT 브로커 설정
const char* mqtt_server = "mintwhale.biz";
const int mqtt_port = 1883;
const char* mqtt_user = "mintbot:mintbot";
const char* mqtt_pass = "mint1234!Q";

// 토픽
const char* pub_topic = "plant-exchange";

WiFiClient espClient;
PubSubClient client(espClient);

void callback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Message arrived [");
  Serial.print(topic);
  Serial.print("] ");
  String message;
  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }
  Serial.println(message);

  //이후 제어 처리
}

void reconnect() {
  while (!client.connected()) {
    String mac = WiFi.macAddress();
    mac.replace(":", "");
    String clientId = "ESP32MintBot-" + mac;
    String conntext = "\nAttempting MQTT connection... >> " + mac;
    Serial.print(conntext);
    if (client.connect(clientId.c_str(), mqtt_user, mqtt_pass)) {
      Serial.println("connected");
      String sub_topic = "plant.device." + mac;

      client.subscribe(sub_topic.c_str());
    } else {
      Serial.print("\nfailed, rc=");
      Serial.print(client.state());
      delay(2000);
    }
  }
}

void setup() {
  pinMode(2, OUTPUT);
  Serial.begin(115200);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("WiFi connected");

  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
}
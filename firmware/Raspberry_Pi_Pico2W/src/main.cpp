#include <Arduino.h>
#include <PubSubClient.h>
#include <WiFi.h>

#include "config.h"

WiFiClient wifi_client;
PubSubClient mqtt_client(wifi_client);

void connectWiFi() {
    if (WiFi.status() == WL_CONNECTED) return;

    WiFi.mode(WIFI_STA);
    WiFi.begin(config::WIFI_SSID, config::WIFI_PASSWORD);
    Serial.print("Connecting to Wi-Fi");

    // TODO(JACKAR710): Might need a timeout to prevent it from looping indefinitely.
    while (WiFi.status() != WL_CONNECTED) {
        Serial.print(".");
        delay(500);
    }

    Serial.println("\nWiFi connected, IP: " + WiFi.localIP());
}

void onMqttMessage(char* topic, uint8_t* payload, unsigned int length) {
    String message;
    message.reserve(length);

    for (unsigned int i = 0; i < length; i++)
        message += (char)payload[i];

    message.trim();

    Serial.print("RX [");
    Serial.print(topic);
    Serial.print("]: ");
    Serial.println(message);

    // TODO(JACKAR710): Do something with the message..
}

void connectMqtt() {
    if (mqtt_client.connected()) return;

    mqtt_client.setServer(config::MQTT_IP, config::MQTT_PORT);
    mqtt_client.setCallback(onMqttMessage);

    // Should check for SUBACK response from broker
    while (!mqtt_client.connected()) {
        Serial.print("Connecting to MQTT broker");
        Serial.print(".");

        if (mqtt_client.connect(config::MQTT_CLIENT_ID)) {
            Serial.println("connected!");
            mqtt_client.subscribe(config::MQTT_TOPIC_CMD);
            Serial.print("Subscribed to ");
            Serial.println(config::MQTT_TOPIC_CMD);
        } else {
            Serial.print("failed (rc=");
            Serial.print(mqtt_client.state());
            Serial.println("), retrying in 2s");

            delay(2000);
        }
    }
}

void setup() {
    Serial.begin(115200);
    delay(1000);
}

void loop() {
    connectWiFi();
    connectMqtt();

    mqtt_client.loop();  // Checks for incoming messages

    String payload = "some_event/some_value";
    if (mqtt_client.publish(config::MQTT_TOPIC_STATE, payload.c_str())) {
        Serial.print("TX [");
        Serial.print(config::MQTT_TOPIC_STATE);
        Serial.print("]: ");
        Serial.println(payload);
    }
}
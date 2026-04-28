#include "Arduino.h"
#include <ESP8266WiFi.h>
#include <ArtnetWifi.h>
#include "Constants.h"

WiFiClient wifiClient;
ArtnetWifi artnet;
bool currentStatus = false;

void connectWifi() {
  delay(10);
  Serial.printf("Connecting to %s\n", WIFI_SSID);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.print("\nWiFi connected with IP address: ");
  Serial.println(WiFi.localIP());
  WiFi.setAutoReconnect(true);
  WiFi.persistent(true);
}

void onDmxFrame(uint16_t universe, uint16_t length, uint8_t sequence, uint8_t* data)
{ 
  if (length < DMX_CHAN) {
    return;
  }
  bool newStatus = data[DMX_CHAN - 1] >= 128;
  if(currentStatus != newStatus)
  {
    Serial.println("Receive a new status from DMX");
    currentStatus = newStatus;
    digitalWrite(RELAY_PIN, newStatus);
  }
}

void setup()
{
  Serial.begin(115200);
  while (!Serial)
  {
    delay(1);
  }
  Serial.println();
  pinMode(RELAY_PIN, OUTPUT);
  
  connectWifi();
  
  artnet.setArtDmxCallback(onDmxFrame);
  artnet.begin();

  Serial.println("Device setuped");
}

void loop()
{
  artnet.read();
}
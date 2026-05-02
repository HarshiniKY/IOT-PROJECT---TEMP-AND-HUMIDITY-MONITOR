// Channel ID: 3360123
// channel api key:YSO5GRQCZHDQYR5X
#include <DHT.h>
#include <WiFi.h>
#include <ThingSpeak.h>

// Use GPIO number (NOT D3)
#define DHTPIN 4          
#define DHTTYPE DHT22     

// Wokwi WiFi (IMPORTANT)
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// Replace with your actual details
unsigned long channelID =3360123 ;
const char* apiKey = "YSO5GRQCZHDQYR5X";

WiFiClient client;
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);

  dht.begin();

  Serial.print("Connecting to WiFi");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected!");

  ThingSpeak.begin(client);
}

void loop() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("Failed to read from DHT sensor!");
    delay(2000);
    return;
  }

  Serial.print("Temp: ");
  Serial.print(t);
  Serial.print(" °C | Humidity: ");
  Serial.print(h);
  Serial.println(" %");

  ThingSpeak.setField(1, t);
  ThingSpeak.setField(2, h);

  int result = ThingSpeak.writeFields(channelID, apiKey);

  if (result == 200) {
    Serial.println("Data sent to ThingSpeak ✅");
  } else {
    Serial.print("Error sending data ❌ Code: ");
    Serial.println(result);
  }

  delay(15000); // Mandatory delay
}
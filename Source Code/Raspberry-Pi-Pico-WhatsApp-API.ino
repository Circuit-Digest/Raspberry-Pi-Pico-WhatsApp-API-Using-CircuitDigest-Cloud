#include <WiFi.h>
#include <WiFiClientSecure.h>

#define RAIN_PIN 2
#define COOLDOWN_MS 15000   // 15 seconds

const char* ssid     = "YOUR_WiFi_SSID";
const char* password = "YOUR_WiFi_PASSWORD";
const char* apiKey   = "YOUR_API_KEY";

const char* host = "www.circuitdigest.cloud";
const int httpsPort = 443;

WiFiClientSecure client;

unsigned long lastSentTime = 0;

void sendAlert()
{
  if (!client.connect(host, httpsPort)) {
    Serial.println("TLS failed");
    return;
  }

  String payload =
    "{"
      "\"phone_number\":\"919876543210\","  //Replace with your registered Number
      "\"template_id\":\"threshold_violation_alert\","
      "\"variables\":{"
        "\"device_name\":\"Rain Monitoring Node\","
        "\"parameter\":\"Rain Status\","
        "\"measured_value\":\"Rain Detected\","
        "\"limit\":\"Dry Condition\","
        "\"location\":\"Terrace\""
      "}"
    "}";

  client.println("POST /api/v1/whatsapp/send HTTP/1.1");
  client.println("Host: www.circuitdigest.cloud");
  client.println("Authorization: " + String(apiKey));
  client.println("Content-Type: application/json");
  client.print("Content-Length: ");
  client.println(payload.length());
  client.println();
  client.println(payload);

  while (client.connected()) {
    String line = client.readStringUntil('\n');
    if (line == "\r") break;
  }

  Serial.println(client.readString());
  client.stop();
}

void setup()
{
  Serial.begin(115200);

  pinMode(RAIN_PIN, INPUT);

  WiFi.begin(ssid, password);

  Serial.print("Connecting WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }

  Serial.println("\nWiFi OK");

  client.setInsecure();   // testing only
}

void loop()
{
  int state = digitalRead(RAIN_PIN);
  unsigned long now = millis();

  // LOW = Rain detected
  if (state == LOW)
  {
    if (now - lastSentTime > COOLDOWN_MS)
    {
      Serial.println("Rain detected → sending alert");
      sendAlert();
      lastSentTime = now;
    }
  }

  delay(100);
}
#include <ESP8266WiFi.h>

const char* ssid = "Redmi9";
const char* password = "asdfghjkl123";

WiFiServer server(54321);

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\n✅ Connected to WiFi");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  server.begin();
  Serial.println("🚀 Server started, waiting for client...");
}

void loop() {
  WiFiClient client = server.available();
  if (client) {
    Serial.println("🖥️ Client connected!");

    while (client.connected()) {
      // Simulate sending audio data: replace with real mic reading logic
      int sample = analogRead(A0);  // mic input
      client.write(highByte(sample));
      client.write(lowByte(sample));

      delayMicroseconds(80); // Adjust for desired sample rate
    }

    Serial.println("❌ Client disconnected");
    client.stop();
  }
}

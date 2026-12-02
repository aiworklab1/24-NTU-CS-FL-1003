#include <WiFi.h>

// ---- Wi-Fi credentials (Wokwi's simulated network) ----
const char* ssid     = "Wokwi-GUEST";
const char* password = "";            // open network

// ---- Static network settings ----
IPAddress staticIP(10, 13, 37, 200);  // device address
IPAddress gateway(10, 13, 37, 1);     // router address
IPAddress subnetMask(255, 255, 255, 0);
IPAddress primaryDNS(8, 8, 8, 8);
IPAddress secondaryDNS(8, 8, 4, 4);   // optional

void setup() {
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);                // Station mode

  // MUST come before WiFi.begin()
  if (!WiFi.config(staticIP, gateway, subnetMask, primaryDNS, secondaryDNS)) {
    Serial.println("Static IP configuration failed!");
  }

  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, password, 6);      // channel 6 = faster connect in Wokwi

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected Successfully!");
  Serial.println("Network Configuration:");
  Serial.print("IP Address: ");   Serial.println(WiFi.localIP());
  Serial.print("Gateway: ");      Serial.println(WiFi.gatewayIP());
  Serial.print("Subnet Mask: ");  Serial.println(WiFi.subnetMask());
  Serial.print("Primary DNS: ");  Serial.println(WiFi.dnsIP(0));
  Serial.print("Secondary DNS: ");Serial.println(WiFi.dnsIP(1));
}

void loop() {}
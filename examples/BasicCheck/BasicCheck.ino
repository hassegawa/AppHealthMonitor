#include <ESP8266WiFi.h>
#include <AppHealthMonitor.h>

AppHealthMonitor monitor("192.168.1.100", 80, "servidor.com");

void setup() {
  Serial.begin(115200);
  WiFi.begin("SSID", "SENHA");
}

void loop() {
  if (monitor.tick()) {
    Serial.println("App Online no IP: " + monitor.getIpAtual());
  } else {
    Serial.println("Aguardando ou em erro...");
  }
  delay(30000); // Verifica a cada 30 seg
}

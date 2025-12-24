#include "AppHealthMonitor.h"

#if defined(ESP8266)
  #include <ESP8266WiFi.h>
  #include <ESP8266HTTPClient.h>
  #include <WiFiClient.h>
#else
  #include <WiFi.h>
  #include <HTTPClient.h>
#endif

AppHealthMonitor::AppHealthMonitor(String ipInicial, int porta, String urlTxtRemoto) {
  _ipAtual = ipInicial;
  _porta = porta;
  _urlTxt = urlTxtRemoto;
  _ultimoTimestamp = 0;
  _emEspera = false;
}

int AppHealthMonitor::performGet(String url) {
  #if defined(ESP8266)
    WiFiClient client;
    HTTPClient http;
    if (http.begin(client, url)) {
  #else
    HTTPClient http;
    if (http.begin(url)) {
  #endif
      int code = http.GET();
      http.end();
      return code;
    }
  return -1;
}

bool AppHealthMonitor::tick() {
  if (_emEspera) {
    if (millis() - _ultimoTimestamp < _tempoEspera) return false;
    _emEspera = false;
  }

  String urlHealth = "http://" + _ipAtual + ":" + String(_porta) + "/health";
  
  // Tenta 3 vezes
  for (int i = 0; i < 3; i++) {
    if (performGet(urlHealth) == 200) return true;
    delay(1000);
  }

  // Falha total: busca novo IP
  #if defined(ESP8266)
    WiFiClient client;
    HTTPClient http;
    http.begin(client, _urlTxt);
  #else
    HTTPClient http;
    http.begin(_urlTxt);
  #endif

  if (http.GET() == 200) {
    _ipAtual = http.getString();
    _ipAtual.trim();
  }
  http.end();

  _emEspera = true;
  _ultimoTimestamp = millis();
  return false;
}

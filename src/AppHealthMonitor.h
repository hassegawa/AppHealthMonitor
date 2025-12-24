#ifndef APP_HEALTH_MONITOR_H
#define APP_HEALTH_MONITOR_H

#include <Arduino.h>

class AppHealthMonitor {
  private:
    String _ipAtual;
    String _urlTxt;
    int _porta;
    unsigned long _ultimoTimestamp;
    bool _emEspera;
    const unsigned long _tempoEspera = 15 * 60 * 1000; // 15 min

    int performGet(String url); // Helper interno

  public:
    AppHealthMonitor(String ipInicial, int porta, String urlTxtRemoto);
    
    // Processa a lógica principal. Retorna true se estiver tudo OK.
    bool tick(); 
    
    String getIpAtual() { return _ipAtual; }
};

#endif

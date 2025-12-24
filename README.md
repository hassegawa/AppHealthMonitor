# AppHealthMonitor

## AppHealthMonitor é uma biblioteca leve para ESP8266 e ESP32 projetada para garantir a conectividade contínua com aplicações IoT ou servidores que possuem IPs dinâmicos.

### 🚀 Funcionalidades

  * Health Check Automático: Valida se a sua aplicação está respondendo com o status 200 OK.
  * Lógica de Retry: Realiza até 3 tentativas automáticas em caso de falha de conexão.
  * Failover de IP: Se a aplicação estiver offline após as tentativas, a biblioteca busca automaticamente o novo IP em um arquivo .txt remoto via HTTP.
  * Modo de Segurança (Cooldown): Implementa uma espera de 15 minutos após falhas críticas para evitar sobrecarga na rede e economizar energia.
  * Não Bloqueante: Utiliza controle de tempo baseado em millis(), permitindo que o seu código principal continue rodando durante o intervalo de espera.

### 📁 Estrutura da Biblioteca

```text

AppHealthMonitor/
├── src/
│   ├── AppHealthMonitor.h     # Definições da classe
│   └── AppHealthMonitor.cpp   # Lógica de implementação
├── examples/
│   └── BasicCheck/            # Exemplo básico de uso
├── library.properties         # Metadados para a IDE Arduino
└── README.md                  # Documentação
Use o código com cuidado.

```

### 🛠️ Como Instalar

  * Faça o download desta pasta como um arquivo .zip.
  * Na IDE do Arduino, vá em Sketch -> Incluir Biblioteca -> Adicionar Biblioteca .ZIP.
  * Selecione o arquivo baixado.

### 💻 Exemplo de Uso

``` cpp
#include <ESP8266WiFi.h>
#include <AppHealthMonitor.h>

// Configurações: IP Inicial, Porta da App, URL do arquivo de emergência
AppHealthMonitor health("192.168.1.50", 8080, "meu-servidor.com");

void setup() {
  Serial.begin(115200);
  WiFi.begin("Seu_SSID", "Sua_Senha");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConectado ao WiFi!");
}

void loop() {
  // A função tick() gerencia tudo: validação, retentativas e atualização de IP
  if (health.tick()) {
    Serial.print("Aplicação Saudável no IP: ");
    Serial.println(health.getIpAtual());
  } else {
    Serial.println("Aplicação Offline ou em período de espera (15 min).");
  }

  // O loop continua livre para outras tarefas
  delay(10000); 
}
Use o código com cuidado.

```

### exemplo de arquivo

   [no repo](https://github.com/hassegawa/AppHealthMonitor/blob/main/newip.txt)

   [raw newip.txt](https://raw.githubusercontent.com/hassegawa/AppHealthMonitor/refs/heads/main/newip.txt)

### ⚙️ Funcionamento da Lógica

  * Monitoramento: Ao chamar tick(), a lib testa a URL http://{IP}:{PORTA}/health.
  * Retentativa: Se não retornar 200 OK, ela aguarda 2 segundos e tenta novamente (até 3 vezes).
  * Recuperação: Persistindo o erro, ela acessa a URL do arquivo .txt fornecida, lê o novo endereço de IP e atualiza sua memória interna.
  * Intervalo: Após uma falha e tentativa de recuperação, a lib entra em modo de espera por 15 minutos antes de permitir uma nova checagem, retornando false durante este período.

### 📋 Requisitos

  * Hardware: ESP8266 (NodeMCU, Wemos D1 Mini, etc) ou ESP32.
  * Servidor: A aplicação monitorada deve expor um endpoint /health que retorne código HTTP 200.
  * Arquivo de IP: O arquivo remoto deve ser um .txt simples contendo apenas o endereço IP (ex: 192.168.1.101).

### 📄 Licença
  * Este projeto está sob a licença MIT - sinta-se livre para usar e modificar.
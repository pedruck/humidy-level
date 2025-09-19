# Sistema de Monitoramento de Planta 🌱

Sistema que oferece uma API REST para ESP32 postar estados da planta (seco, bom, inundado) e uma interface web para visualização.

## 🏗️ Arquitetura

- **FastAPI**: API REST para receber dados do ESP32
- **Flask**: Interface web com templates
- **JSON**: Armazenamento simples em arquivo

## 📦 Instalação

1. Clone o repositório
2. Instale as dependências:
```bash
pip install -r requirements.txt
```

## 🚀 Execução

```bash
python run.py
```

A aplicação estará disponível em: http://localhost:8000

## 📡 API Endpoints

### Health Check
```
GET /api/health
```
Resposta:
```json
{
  "status": "ok",
  "timestamp": "2024-01-01T12:00:00.000000+00:00"
}
```

### Enviar Estado (ESP32)
```
POST /api/sensor
Content-Type: application/json

{
  "state": "seco"  // "seco" | "bom" | "inundado"
}
```

Resposta:
```json
{
  "ok": true,
  "saved": {
    "state": "seco",
    "timestamp": "2024-01-01T12:00:00.000000+00:00"
  }
}
```

### Obter Último Estado
```
GET /api/sensor/latest
```

Resposta:
```json
{
  "state": "seco",
  "timestamp": "2024-01-01T12:00:00.000000+00:00"
}
```

## 🌐 Interface Web

Acesse `http://localhost:8000` para ver a interface web que mostra:
- Estado atual da planta com cores visuais
- Botão para atualizar
- Link para ver dados em JSON

## 🔧 Teste

Execute o script de teste:
```bash
python test_app.py
```

## 📋 Código para ESP32

Exemplo de código Arduino para o ESP32:

```cpp
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

const char* ssid = "SEU_WIFI";
const char* password = "SUA_SENHA";
const char* serverURL = "http://SEU_SERVER:8000/api/sensor";

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Conectando ao WiFi...");
  }
  Serial.println("WiFi conectado!");
}

void sendState(String state) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(serverURL);
    http.addHeader("Content-Type", "application/json");
    
    String payload = "{\\"state\\": \\"" + state + "\\"}";
    
    int httpResponseCode = http.POST(payload);
    
    if (httpResponseCode > 0) {
      String response = http.getString();
      Serial.println("Resposta: " + response);
    } else {
      Serial.println("Erro na requisição");
    }
    
    http.end();
  }
}

void loop() {
  // Sua lógica do sensor aqui
  int sensorValue = analogRead(A0); // exemplo
  
  String state;
  if (sensorValue < 300) {
    state = "seco";
  } else if (sensorValue > 700) {
    state = "inundado";
  } else {
    state = "bom";
  }
  
  sendState(state);
  delay(30000); // Enviar a cada 30 segundos
}
```

## 📁 Estrutura do Projeto

```
├── src/
│   ├── api.py           # Endpoints FastAPI
│   ├── flask_app.py     # Aplicação Flask
│   ├── init.py          # Configuração principal
│   ├── storage.py       # Funções de armazenamento
│   ├── main.py          # Módulo principal
│   ├── data.json        # Dados persistidos
│   └── templates/
│       └── index.html   # Template da interface web
├── requirements.txt     # Dependências
├── run.py              # Script de execução
├── test_app.py         # Script de teste
└── README.md           # Este arquivo
```

## 🎨 Estados Visuais

- 🔴 **Seco**: Vermelho - Precisa regar
- 🟢 **Bom**: Verde - Estado ideal
- 🔵 **Inundado**: Azul - Excesso de água


#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

#define LED_BUILTIN 2
#define INPUT_SIGNAL 5

const char* ssid = "DW Corp LTDA";
const char* password = "zAKXhLztxT";


const char* serverURL = "http://127.0.0.1:8000/api/sensor";
  
bool lastState = false;
unsigned long lastReadTime = 0;
const unsigned long READ_INTERVAL = 1000;  
const unsigned long POST_INTERVAL = 30000; 
unsigned long lastPostTime = 0;

void setup()
{
  pinMode(INPUT_SIGNAL, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);

  Serial.println("Conectando ao WiFi...");
  WiFi.begin(ssid, password);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  
  Serial.println("WiFi conectado!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
  
  // Teste inicial de conectividade
  testConnection();
}

void loop()
{

  if (digitalRead(INPUT_SIGNAL) == HIGH)
  {
    digitalWrite(LED_BUILTIN, HIGH);
    sendSensorData("seco");
   // Serial.println("Sinal Alto em D5");
  }
  else
  {
    digitalWrite(LED_BUILTIN, LOW);
    sendSensorData("bom");
    //Serial.println("Sinal Baixo em D5");
  }

  delay(1000);
  
}

String determineState(bool pinHigh) {
  if (pinHigh) {
    return "seco";  // Quando pino está HIGH, considera como seco
  } else {
    return "bom";   // Quando pino está LOW, considera como bom
  }
  
  // Se você quiser usar 3 estados (seco, bom, inundado), 
  // pode usar sensor analógico ou múltiplos pinos digitais
}

void sendSensorData(String state) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(serverURL);
    http.addHeader("Content-Type", "application/json");
    
    // Criar JSON payload
    DynamicJsonDocument doc(200);
    doc["state"] = state;
    
    String jsonString;
    serializeJson(doc, jsonString);
    
    Serial.println("Enviando: " + jsonString);
    
    int httpResponseCode = http.POST(jsonString);
    
    if (httpResponseCode > 0) {
      String response = http.getString();
      Serial.println("Resposta do servidor (" + String(httpResponseCode) + "): " + response);
      
      if (httpResponseCode == 200) {
        Serial.println("✅ Dados enviados com sucesso!");
      } else {
        Serial.println("⚠️ Servidor respondeu com código: " + String(httpResponseCode));
      }
    } else {
      Serial.println("❌ Erro na requisição HTTP: " + String(httpResponseCode));
    }
    
    http.end();
  } else {
    Serial.println("❌ WiFi desconectado! Tentando reconectar...");
    reconnectWiFi();
  }
}

void testConnection() {
  Serial.println("Testando conexão com o servidor...");
  
  HTTPClient http;
  http.begin("http://SEU_IP:8000/api/health");  // Substitua SEU_IP
  
  int httpResponseCode = http.GET();
  
  if (httpResponseCode > 0) {
    String response = http.getString();
    Serial.println("✅ Servidor respondendo: " + response);
  } else {
    Serial.println("❌ Servidor não responde. Verifique IP e porta.");
  }
  
  http.end();
}

void reconnectWiFi() {
  WiFi.disconnect();
  WiFi.begin(ssid, password);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("WiFi reconectado!");
  } else {
    Serial.println("Falha ao reconectar WiFi");
  }
}

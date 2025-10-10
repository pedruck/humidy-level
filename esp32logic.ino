
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

#define LED_BUILTIN 2
#define INPUT_SIGNAL 32
#define MODULE_VCC 25

const char* ssid = "---";
const char* password = "----";


const char* serverURL = "http://----:8000/api/sensor";
  
bool lastState = false;
unsigned long lastReadTime = 0;
const unsigned long READ_INTERVAL = 1000;  
const unsigned long POST_INTERVAL = 30000; 
unsigned long lastPostTime = 0;
int sum = 0;
int LastCalculatedValue = 0;
int MoisturePercentage = 0;

void setup()
{
  Serial.begin(9600);
  analogReadResolution(12);
  analogSetPinAttenuation(INPUT_SIGNAL, ADC_11db);
 // pinMode(INPUT_SIGNAL, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(MODULE_VCC, OUTPUT);


  digitalWrite(MODULE_VCC, HIGH);
  delay(100);
  LastCalculatedValue = analogRead(INPUT_SIGNAL);
  delay(100);
  digitalWrite(MODULE_VCC, LOW);



  

  Serial.println("Conectando ao WiFi...");
  WiFi.begin(ssid, password);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  
  Serial.println("WiFi conectado!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
  
  
  testConnection();
}

void loop()
{
  sum = 0;
  for (int i = 0; i < 10; i++)
  {
    digitalWrite(MODULE_VCC, HIGH);
    delay(100);
    sum += analogRead(INPUT_SIGNAL);
    delay(100);
    digitalWrite(MODULE_VCC, LOW);
    delay(60000);
    Serial.println(sum);
    Serial.println(LastCalculatedValue);
  }
  LastCalculatedValue = sum/10;

  MoisturePercentage = map(LastCalculatedValue, 1880, 4096, 100, 0);
  if (MoisturePercentage > 100)
  {
    MoisturePercentage = 100;
  }

  
      if (LastCalculatedValue > 3900)
      {
        digitalWrite(LED_BUILTIN, HIGH);
        sendSensorData("seco", MoisturePercentage);
      }
      else if (LastCalculatedValue > 1800)
      {
        digitalWrite(LED_BUILTIN, LOW);
        sendSensorData("bom", MoisturePercentage);
      }
      else
      {
        digitalWrite(LED_BUILTIN, LOW);
        sendSensorData("inundado", MoisturePercentage);
      }
 


  

 // if (analogRead(INPUT_SIGNAL) >= 4000)
//  {
 //   digitalWrite(LED_BUILTIN, HIGH);
 //   sendSensorData("seco", analogRead(INPUT_SIGNAL));
 //   Serial.println(analogRead(INPUT_SIGNAL));
 // }
 // else
 // {
//    digitalWrite(LED_BUILTIN, LOW);
 //   sendSensorData("bom", analogRead(INPUT_SIGNAL));
 //   Serial.println(analogRead(INPUT_SIGNAL));
 // }


  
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

void sendSensorData(String state, int moisture_level) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(serverURL);
    http.addHeader("Content-Type", "application/json");
    
    // Criar JSON payload
    DynamicJsonDocument doc(200);
    doc["state"] = state;
    doc["moisture_level"] = moisture_level;
    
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
  http.begin("http://----:8000/api/health");  // Substitua SEU_IP
  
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


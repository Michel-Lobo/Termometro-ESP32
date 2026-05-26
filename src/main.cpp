#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <AHT10.h>
 //Definição dos pinos para o sensor AHT10
#define AHT10_SDA_PIN 21
#define AHT10_SCL_PIN 22

// Definição do pino para led indicador de conexão
#define LED_PIN 2 //Amarelo
#define LED_CONNECTED 4 //Verde;

// Definição dos parâmetros para conexão MQTT
#define MQTT_BROKER "iot.domusnexus.com.br"
#define MQTT_PORT 8883
#define MQTT_TOPIC "sensores/temperatura"

WiFiClient espClient;
PubSubClient client(espClient);
AHT10 aht10;

void connectToWiFi(const char* ssid, const char* password);
void blinkLedConexao();
void setupMQTT();




void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);

  // Estados dos leds indicadores de conexão
  digitalWrite(LED_PIN, LOW); // Garante que o LED de conexão esteja apagado inicialmente
  digitalWrite(LED_CONNECTED, LOW); // Garante que o LED de conexão
  pinMode(LED_PIN, OUTPUT); // Configura o pino do LED como saída
  pinMode(LED_CONNECTED, OUTPUT); // Configura o pino do LED de conexão como saída

  // Conecta ao WiFi
  connectToWiFi("LoboVisitante", "71993444844");
  setupMQTT(); 
}

void loop() {
  // put your main code here, to run repeatedly:
}

void blinkLedConexao(){
  digitalWrite(LED_PIN, HIGH); // Acende o LED
  delay(500); // Aguarda por 500 milissegundos
  digitalWrite(LED_PIN, LOW); // Apaga o LED
  delay(500); // Aguarda por mais 500 milissegundos
}


// Função para conexão com o wifi
void connectToWiFi(const char* ssid, const char* password) {

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    blinkLedConexao();
    Serial.println("Conectando ao WiFi..."); 
  }
  if(WiFi.status() == WL_CONNECTED){
    Serial.println("Conectado ao WiFi!");
    digitalWrite(LED_PIN, LOW); // Acende o LED para indicar conexão bem-sucedida
    digitalWrite(LED_CONNECTED, HIGH); // Acende o LED de conexão
  }
  
}

void setupMQTT() {
  client.setServer(MQTT_BROKER, MQTT_PORT);
  
  while (!client.connected()) {
    Serial.println("Conectando ao MQTT...");
    if (client.connect("ESP32Client")) {
      Serial.println("Conectado ao MQTT!");
    } else {
      Serial.print("Falha na conexão, rc=");
      Serial.print(client.state());
      Serial.println(" Tentando novamente em 5 segundos");
      delay(5000);
    }
  }
}
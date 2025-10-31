#include <WiFi.h>
#include <WebServer.h>

// Configurações de Rede
const char* ssid = "SUA_REDE_WIFI";
const char* password = "SUA_SENHA_WIFI";

// Configurações do Web Server
WebServer server(80);

// --- Funções ---
void setupWiFi();
void handleRoot();
void handleDispense();
void handleSensorData();

void setup() {
  Serial.begin(115200);
  setupWiFi();

  // Configuração das rotas do Web Server
  server.on("/", handleRoot);
  server.on("/dispense", HTTP_POST, handleDispense);
  server.on("/data", handleSensorData);
  
  server.begin();
  Serial.println("Web Server iniciado.");
}

void loop() {
  server.handleClient();
}

// --- Funções de Controle ---

void setupWiFi() {
  Serial.print("Conectando-se a ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("WiFi conectado!");
  Serial.print("Endereço IP: ");
  Serial.println(WiFi.localIP());
}

// Função de Simulação de Dispensa
void dispenseFood(int grams) {
  Serial.printf("DISPENSA SIMULADA: %d gramas de comida.\n", grams);
  // código para acionar o Servo Motor
}

// --- Funções do Web Server ---

void handleRoot() {
  // HTML Básico (Placeholder)
  String html = "<html><body><h1>Smart Pet Feeder - Protótipo Web</h1>";
  html += "<p>Conexão OK. Implemente a interface web e a lógica dos sensores.</p>";
  html += "<form method='POST' action='/dispense'><button type='submit'>Dispensar Manualmente (50g)</button></form>";
  html += "<p>Acesse /data para ver o JSON de sensores.</p>";
  html += "</body></html>";
  server.send(200, "text/html", html);
}

void handleDispense() {
  // Lógica para dispensa manual
  dispenseFood(50); 
  server.sendHeader("Location", "/");
  server.send(303); // Redireciona para a página principal
}

void handleSensorData() {
  // JSON de Sensores
  String json = "{";
  json += "\"weight\": 0.0,";
  json += "\"temperature\": 0.0,";
  json += "\"humidity\": 0.0";
  json += "}";
  
  server.send(200, "application/json", json);
}

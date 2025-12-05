#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>
#include <ESP32Servo.h> 
#include <NTPClient.h> 
#include <WiFiUdp.h>
#include <LittleFS.h> // Biblioteca para ler os arquivos separados

// --- HARDWARE ---
#define PINO_DHT 4       
#define TIPO_DHT DHT11   
#define PINO_SERVO 2     

// --- CALIBRAÇÃO MECÂNICA ---
#define POSICAO_FECHADO 80   
#define POSICAO_ABERTO 20    
#define TEMPO_POR_GRAMA 40 

// --- REDE ---
const char* ssid = "Ludmila_2.4";
const char* password = "991339151";
const long utcOffsetInSeconds = -10800; // UTC -3 (Brasil)

// --- ESTRUTURA DE DADOS ---
struct Agendamento {
  int hora;
  int minuto;
  int gramas;
};
Agendamento agenda[10]; 
int qtdAgendamentos = 0;

// --- OBJETOS ---
WebServer server(80);
DHT dht(PINO_DHT, TIPO_DHT);
Servo meuServo;
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", utcOffsetInSeconds);

// --- AUXILIARES ---
int getJsonValue(String json, String key) {
  int index = json.indexOf("\"" + key + "\"");
  if (index == -1) return -1;
  int dp = json.indexOf(":", index);
  int cm = json.indexOf(",", dp);
  int end = json.indexOf("}", dp);
  int limit = (cm == -1) ? end : (cm < end ? cm : end);
  String val = json.substring(dp + 1, limit);
  val.replace("\"", ""); val.replace(" ", ""); 
  return val.toInt();
}

String getJsonString(String json, String key) {
  int index = json.indexOf("\"" + key + "\"");
  if (index == -1) return "";
  int dp = json.indexOf(":", index);
  int q1 = json.indexOf("\"", dp);
  int q2 = json.indexOf("\"", q1 + 1);
  return json.substring(q1 + 1, q2);
}

// --- LÓGICA DO MOTOR ---
void acionarMotor(int gramas) {
    Serial.printf("[MOTOR] Dispensando %d gramas...\n", gramas);
    meuServo.attach(PINO_SERVO, 500, 2400);     
    meuServo.write(POSICAO_ABERTO);  // Abre (20 graus)
    delay(500); 
    meuServo.detach(); // Pausa silenciosa
    
    delay(gramas * TEMPO_POR_GRAMA); 
    
    meuServo.attach(PINO_SERVO, 500, 2400); 
    meuServo.write(POSICAO_FECHADO); // Fecha (80 graus)
    delay(1000);                     
    meuServo.detach();               
    Serial.println("[MOTOR] Finalizado.");
}

void setup() {
  delay(3000);
  Serial.begin(115200);

  // Inicializa LittleFS (Sistema de Arquivos)
  if(!LittleFS.begin()){
    Serial.println("Erro ao montar LittleFS");
    return;
  }

  // Configuração Inicial
  agenda[0] = {8, 0, 50}; 
  qtdAgendamentos = 1;

  pinMode(PINO_DHT, INPUT_PULLUP);
  dht.begin();
  
  // Posicionar Motor Fechado
  meuServo.attach(PINO_SERVO, 500, 2400);
  meuServo.write(POSICAO_FECHADO);
  delay(1000);
  meuServo.detach(); 
  
  // WiFi
  Serial.print("[WIFI] Conectando a "); Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println("\n[WIFI] IP: " + WiFi.localIP().toString());

  timeClient.begin();
  
  // --- ROTAS DE ARQUIVOS ESTÁTICOS ---
  // O ESP32 busca esses arquivos na memória flash
  server.serveStatic("/", LittleFS, "/index.html");
  server.serveStatic("/style.css", LittleFS, "/style.css");
  server.serveStatic("/script.js", LittleFS, "/script.js");
  
  // --- ROTAS DA API (Lógica) ---
  server.on("/get-schedules", HTTP_GET, []() {
    String json = "[";
    for(int i=0; i<qtdAgendamentos; i++) {
        if(i > 0) json += ",";
        json += "{\"h\":" + String(agenda[i].hora) + ",";
        json += "\"m\":" + String(agenda[i].minuto) + ",";
        json += "\"p\":" + String(agenda[i].gramas) + "}";
    }
    json += "]";
    server.send(200, "application/json", json);
  });

  server.on("/add-schedule", HTTP_POST, []() {
    if(qtdAgendamentos >= 10) { server.send(500, "text/plain", "Cheio"); return; }
    String body = server.arg("plain");
    String t = getJsonString(body, "time"); 
    int p = getJsonValue(body, "portion");
    int dp = t.indexOf(":");
    if(dp != -1 && p > 0) {
        agenda[qtdAgendamentos].hora = t.substring(0, dp).toInt();
        agenda[qtdAgendamentos].minuto = t.substring(dp+1).toInt();
        agenda[qtdAgendamentos].gramas = p;
        qtdAgendamentos++;
        server.send(200, "text/plain", "OK");
    } else server.send(400, "text/plain", "Erro");
  });

  server.on("/del-schedule", HTTP_POST, []() {
    String body = server.arg("plain");
    int idx = getJsonValue(body, "index");
    if(idx >= 0 && idx < qtdAgendamentos) {
        for(int i=idx; i < qtdAgendamentos - 1; i++) agenda[i] = agenda[i+1];
        qtdAgendamentos--;
        server.send(200, "text/plain", "OK");
    } else server.send(400, "text/plain", "Erro");
  });

  server.on("/data", HTTP_GET, []() {
    float t = dht.readTemperature(); if(isnan(t)) t=0;
    float h = dht.readHumidity(); if(isnan(h)) h=0;
    String json = "{\"temperature\":" + String(t) + ",";
    json += "\"humidity\":" + String(h) + ",";
    json += "\"time\":\"" + timeClient.getFormattedTime() + "\"}";
    server.send(200, "application/json", json);
  });

  server.on("/dispense", HTTP_POST, []() {
    String body = server.arg("plain");
    int porcao = getJsonValue(body, "portion");
    acionarMotor(porcao <= 0 ? 50 : porcao);
    server.send(200, "text/plain", "OK");
  });

  server.begin();
}

int ultimoMinutoVerificado = -1;

void loop() {
  server.handleClient();
  timeClient.update();
  
  int h = timeClient.getHours();
  int m = timeClient.getMinutes();
  
  if(m != ultimoMinutoVerificado) {
      for(int i=0; i < qtdAgendamentos; i++) {
          if(agenda[i].hora == h && agenda[i].minuto == m) {
              Serial.printf("[AGENDA] Hora de comer! %02d:%02d\n", h, m);
              acionarMotor(agenda[i].gramas);
          }
      }
      ultimoMinutoVerificado = m;
  }
}
/*
Actividad 1: Adquisicion de datos 
Bautista De Jesús Héctor Eduardo 
UnamMotorsport 
*/

#include <Arduino.h>

#include <WiFi.h>   //Libreria base del esp32 para gestionar la conectividad de red 
#include <ESPAsyncWebServer.h> //Crea un servidor web asincrono 
#include <SPIFFS.h>       //Guardar archivos dentro de la placa 
#include <WebSocketsServer.h>    //Comunicacion WebSockets 



const int potPin= 35;
int potValor = 0; 
int porcentaje = 0; //Guardaremos el valor traducido de 0 - 100
const uint16_t dataTxTimeInterval = 500;   // Es la frecuencia para transmitir los datos
AsyncWebServer server(80);    //Este objeto servirá a la página web, cuando entre a la IP del ESP32 
WebSocketsServer websockets(81);  //Por aquí enviará el ESP32 los datos en tiempo real hacia la página web


void setup() {
  pinMode(potPin, INPUT);
  Serial.begin(115200);
  // Configurar el ESP32 en modo Punto de Acceso (Access Point)
  WiFi.softAP("EduardoBautista", "");
  Serial.println("\nlisto");
  Serial.println(WiFi.softAPIP());

  // Inicializar el sistema de archivos SPIFFS
  if (!SPIFFS.begin(true)) {
    Serial.println("Error al montar SPIFFS!");
    return;
  }

  // Configurar la ruta raíz para servir el archivo index.html desde SPIFFS
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
    request->send(SPIFFS, "/index.html", "text/html");
  });


  // Iniciar el servidor web
  server.begin();

  // Iniciar el servidor WebSocket
  websockets.begin();
}

void loop() {
// Mantener vivas las conexiones WebSocket
  websockets.loop();
  // Temporizador no bloqueante cada 500 ms
  static uint32_t prevMillis = 0;
  if (millis() - prevMillis >= dataTxTimeInterval) {
    prevMillis = millis();

    // 1. Leer potenciometro 
    int potValue = analogRead(potPin);
    potValue = map(potValue, 0, 4095, 0, 100); // Escalar a porcentaje (0-100%)

    // 2. Crear la variable 'data' en formato JSON
    String data = "{\"potentiometer\": " + String(potValue) + "}";

    // 3. Transmitir por WebSocket a la página web
    websockets.broadcastTXT(data);

    // 4. Mostrar en la consola serie
    Serial.println(data);
  }
}

// --- CALLBACK DE WEBSOCKETS ---
void webSocketEvent(uint8_t num, WStype_t type, uint8_t *payload, size_t length) {
  switch (type) {
    case WStype_DISCONNECTED:
      Serial.printf("[%u] Desconectado!\n", num);
      break;

    case WStype_CONNECTED: {
      IPAddress ip = websockets.remoteIP(num);
      Serial.printf("[%u] Conectado en %d.%d.%d.%d url: %s\n", num, ip[0], ip[1], ip[2], ip[3], payload);
      
      // Enviar mensaje de confirmación ya esta conectado
      websockets.sendTXT(num, "Conectado en servidor:");
      break;
    }
  }
  









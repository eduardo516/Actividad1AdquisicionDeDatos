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

unsigned long inicioFalla = 0;
bool fallaDetectada = false;
const int potPin= 35;
const int potPin2 = 32;
int potValor = 0; 
int potValor2 = 0;
const uint16_t dataTxTimeInterval = 500;   // Es la frecuencia para transmitir los datos
AsyncWebServer server(80);    //Crea un servidor web
WebSocketsServer websockets(81);  //Por aquí enviará el ESP32 los datos en tiempo real hacia la página web

// --- CALLBACK DE WEBSOCKETS ---
void webSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length){
  switch (type) 
  {
    case WStype_DISCONNECTED:
      Serial.printf("[%u] Desconectado!\n", num);
      break;

    case WStype_CONNECTED: {
      IPAddress ip = websockets.remoteIP(num);
      Serial.printf("[%u] Conectado en %d.%d.%d.%d url: %s\n", num, ip[0], ip[1], ip[2], ip[3], payload);
      
      // Enviar mensaje de confirmación ya esta conectado
      websockets.sendTXT(num, "Conectado en servidor:");
    }
    break;
  }
  
}

void notFound(AsyncWebServerRequest *request) {
  Serial.print("404 -> ");
  Serial.println(request->url());

  request->send(404, "text/plain", "Pagina No encontrada");
}


void setup() {
  pinMode(potPin, INPUT);
  pinMode(potPin2, INPUT);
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

  File file = SPIFFS.open("/index.html");

if (!file) {
    Serial.println("NO EXISTE index.html");
} else {
    Serial.println("index.html encontrado");
    file.close();
}

  // Configurar la ruta raíz para servir el archivo index.html desde SPIFFS
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {

  if (SPIFFS.exists("/index.html")) {
    Serial.println("index.html SI existe");
    request->send(SPIFFS, "/index.html", "text/html");
  } else {
    Serial.println("index.html NO existe");
    request->send(200, "text/plain", "No existe index.html");
  }

});

server.serveStatic("/", SPIFFS, "/");

  server.onNotFound(notFound);
  // Iniciar el servidor web
  server.begin();
  Serial.println("Servidor HTTP iniciado");
   //Iniciar el servidor WebSocket
  websockets.begin();
  websockets.onEvent(webSocketEvent);
}

void loop() {
// Mantener vivas las conexiones WebSocket
  websockets.loop();
  // Temporizador no bloqueante cada 500 ms
  static uint32_t prevMillis = 0;
  if (millis() - prevMillis >= dataTxTimeInterval) {
    prevMillis = millis();

    // 1. Leer potenciometros
    potValor = analogRead(potPin);
    potValor = map(potValor, 0, 4095, 0, 100); // Escalar a porcentaje (0-100%)

    potValor2 = analogRead(potPin2);
    potValor2 = map(potValor2, 0, 4095, 0, 50); // Escalar a porcentaje (0-100%)

    // 2. Crear la variable 'data' en formato JSON
    String data = "{\"potentiometer\": " + String(potValor) + ",\"potentiometer2\":" + String(potValor2) + "}";

    // 3. Transmitir por WebSocket a la página web
    websockets.broadcastTXT(data);

    // 4. Mostrar en la consola serie
    Serial.println("");
    Serial.println(data);

 int esperado = potValor / 2;

if (abs(potValor2 - esperado) > 5)
{
    if (!fallaDetectada)
    {
        fallaDetectada = true;
        inicioFalla = millis();
    }

    if (millis() - inicioFalla >= 100)
    {
        
        Serial.println("FALLA CONFIRMADA, Apaga el motor");
        
    }
}
else
{
   
    Serial.println("Sistema funcionando correctamente");
    fallaDetectada = false;
}
  }
}






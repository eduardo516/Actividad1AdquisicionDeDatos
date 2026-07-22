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


void setup() {
  Serial.begin(9600);
  delay(1000);
}

void loop() {
  potValor = analogRead(potPin);
  porcentaje = map(potValor,0,4095,0,100);
  
  Serial.print("Porcentaje: ");
  Serial.print(porcentaje);
  Serial.println("%");
  
  delay(600);
  
}







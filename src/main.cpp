#include <Arduino.h>

const int potPin= 35;
int potValor = 0; 


void setup() {
  Serial.begin(9600);
  delay(1000);
}

void loop() {
  potValor = analogRead(potPin);
  Serial.println(potValor);
  delay(600);
  
}







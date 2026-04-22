#include <ESP32Servo.h>

Servo miESC;
const int pinESC = 13;

void setup() {
  Serial.begin(115200);
  miESC.attach(pinESC, 1000, 2000);

  Serial.println("=== PASO 1: DESCONECTA LA BATERÍA (LIPO/FUENTE) ===");
  Serial.println("Presiona cualquier tecla cuando la batería esté desconectada...");
  while (!Serial.available()); Serial.read();

  Serial.println("Enviando señal MÁXIMA (2000us)...");
  miESC.writeMicroseconds(2000);

  Serial.println("=== PASO 2: CONECTA LA BATERÍA AHORA ===");
  Serial.println("Escucharás dos bips rápidos. En cuanto los oigas, presiona una tecla...");
  while (!Serial.available()); Serial.read();

  Serial.println("Enviando señal MÍNIMA (1000us)...");
  miESC.writeMicroseconds(1000);

  Serial.println("=== PASO 3: CALIBRACIÓN COMPLETADA ===");
  Serial.println("Escucharás un bip largo de confirmación. Tu ESC ya conoce el rango.");
  delay(2000);
}

void loop() {
  // Después de calibrar, el motor debería responder desde valores bajos
  if (Serial.available()) {
    int val = Serial.parseInt();
    if (val >= 1000 && val <= 2000) {
      miESC.writeMicroseconds(val);
      Serial.print("Enviando: "); Serial.println(val);
    }
  }
}
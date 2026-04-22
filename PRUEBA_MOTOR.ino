#include <ESP32Servo.h>



Servo miESC;

int pinESC = 13; // Pin GPIO donde conectaste el cable de señal (blanco/amarillo)



void setup() {

  Serial.begin(115200);

  

  // Configurar el periodo de PWM para el ESC (frecuencia estándar de 50Hz)

  ESP32PWM::allocateTimer(0);

  miESC.setPeriodHertz(50);

  

  // El ESC espera señales entre 1000us (min) y 2000us (max)

  miESC.attach(pinESC, 1000, 2000); 



  Serial.println("Iniciando secuencia de armado del ESC...");

  Serial.println("Enviando señal de aceleración mínima (1000us)...");

  

  // Paso 1: Enviar señal mínima para desbloquear el ESC

  miESC.writeMicroseconds(1000);

  delay(3000); // Esperar 3 segundos para que el ESC pite confirmando el armado

  

  Serial.println("¡ESC Armado! Iniciando prueba de motor.");

}



void loop() {

  // Prueba de incremento gradual de velocidad

  Serial.println("Acelerando...");

  for (int valor = 1000; valor <= 1200; valor += 5) { // Solo subimos un poco (20%)

    miESC.writeMicroseconds(valor);

    delay(100);

  }



  delay(2000); // Mantener velocidad 2 segundos



  Serial.println("Desacelerando...");

  for (int valor = 1200; valor >= 1000; valor -= 5) {

    miESC.writeMicroseconds(valor);

    delay(100);

  }



  Serial.println("Motor detenido. Reiniciando en 5 segundos...");

  delay(5000);

}
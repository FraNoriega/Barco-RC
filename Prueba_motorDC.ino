//Prueba de motor en una dirección
const int pinENA = 14;
const int pinIN1 = 27;
const int pinIN2 = 26;

void setup() {
  pinMode(pinIN1, OUTPUT);
  pinMode(pinIN2, OUTPUT);
  // Configuración para Core 3.x
  ledcAttach(pinENA, 3000, 8);
}

void loop() {
  digitalWrite(pinIN1, HIGH);
  digitalWrite(pinIN2, LOW);
  ledcWrite(pinENA, 150); // Prueba con un valor alto
}
//Prueba de motor en dos direcciones
#include <Arduino.h>

// Definición de pines (Asegúrate de que ENA no tenga el jumper puesto)
const int pinENA = 14; // Control de velocidad (PWM) 
const int pinIN1 = 27; // Dirección A 
const int pinIN2 = 26; // Dirección B 

// Parámetros PWM
const int freq = 3000;    // Frecuencia equilibrada para evitar silbidos 
const int resolucion = 8; // Resolución de 0 a 255 

void setup() {
  Serial.begin(115200);
  
  // Configuración de salidas
  pinMode(pinIN1, OUTPUT);
  pinMode(pinIN2, OUTPUT);
  
  // Configuración nativa para ESP32 Core 3.x [cite: 442, 549]
  ledcAttach(pinENA, freq, resolucion);
  
  Serial.println("Sistema listo. Iniciando prueba de dirección...");
}

void loop() {
  // --- SENTIDO 1 (AVANZAR) ---
  Serial.println("Moviendo: Hacia adelante");
  digitalWrite(pinIN1, HIGH); // [cite: 1264]
  digitalWrite(pinIN2, LOW);  // [cite: 1264]
  ledcWrite(pinENA, 180);     // Velocidad al 70% aprox. [cite: 1235]
  delay(3000);                // Espera 3 segundos

  // --- PARADA INTERMEDIA (IMPORTANTE) ---
  Serial.println("Pausa para proteger el motor...");
  ledcWrite(pinENA, 0);       // Velocidad cero [cite: 1241]
  delay(1000);                // Pausa de 1 segundo para evitar picos de corriente

  // --- SENTIDO 2 (RETROCEDER) ---
  Serial.println("Moviendo: Hacia atrás");
  digitalWrite(pinIN1, LOW);  // Invertimos el estado de IN1 [cite: 1267]
  digitalWrite(pinIN2, HIGH); // Invertimos el estado de IN2 [cite: 1267]
  ledcWrite(pinENA, 180);     // Mantenemos la velocidad [cite: 1239]
  delay(3000);                // Espera 3 segundos

  // --- PARADA ---
  ledcWrite(pinENA, 0);
  delay(1000);
}
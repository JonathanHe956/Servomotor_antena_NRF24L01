/*
 * Este código fusiona tu primer código (Receptor de Radio)
 * con la configuración específica de tu segundo código (Servo Test).
 */

// Bibliotecas necesarias
#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <Servo.h> 

// --- Configuración de Servo (de tu segundo código) ---
Servo servo1;             // Objeto de tu segundo código
const int PINSERVO = 2;   // Pin 2, de tu segundo código
const int PULSOMIN = 1000;  // Pulso mínimo, de tu segundo código
const int PULSOMAX = 2000;  // Pulso máximo, de tu segundo código
// ---------------------------------------------------

// --- Posiciones (de tu segundo código) ---
const int posCerrado = 0;   // 0 grados
const int posAbierto = 180; // 180 grados (en lugar de 90)
// -----------------------------------------

// Configuración de la Radio (de tu primer código)
RF24 radio(9, 10); // Pines CE, CSN
const uint64_t address = 0xE8E8F0F0E1LL; // ¡Misma dirección que el emisor!

// Variable de estado (de tu primer código)
bool puertaAbierta = false; 

void setup() {
  // Iniciar Monitor Serial
  Serial.begin(9600); 
  Serial.println("--- RECEPTOR INICIADO (Configuración Fusionada) ---");

  // Configurar Servo (Usando tus valores)
  servo1.attach(PINSERVO, PULSOMIN, PULSOMAX); // Usar los parámetros específicos
  servo1.write(posCerrado); // Empezar en posición "Cerrado"
  
  Serial.println("Servo inicializado en CERRADO (0 grados)");
  Serial.print("Pin: "); Serial.println(PINSERVO);
  Serial.print("Pulsos: "); Serial.print(PULSOMIN); Serial.print("-"); Serial.println(PULSOMAX);

  
  // Configurar Radio (de tu primer código)
  radio.begin();
  radio.openReadingPipe(1, address);
  radio.setPALevel(RF24_PA_LOW);
  radio.startListening(); // Modo receptor
  Serial.println("Escuchando radio...");
}

void loop() {
  // Lógica de Radio (de tu primer código)
  // ¡ESTE ES EL LOOP CORRECTO!
  
  if (radio.available()) {
    
    Serial.println("-------------------------");
    Serial.println("¡PAQUETE DE RADIO RECIBIDO!"); 

    bool receivedSignal;
    while (radio.available()) {
      radio.read(&receivedSignal, sizeof(receivedSignal));
    }

    // Invertir el estado de la puerta
    puertaAbierta = !puertaAbierta; 

    // Mover el servo usando tus posiciones
    if (puertaAbierta) {
      servo1.write(posAbierto); // Mover a 180 grados
      Serial.println("Moviendo servo a ABIERTO (180 grados)");
    } else {
      servo1.write(posCerrado); // Mover a 0 grados
      Serial.println("Moviendo servo a CERRADO (0 grados)");
    }
  }
}

#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

RF24 radio(9, 10); // CE, CSN
const uint64_t address = 0xE8E8F0F0E1LL;
const int buttonPin = 2;

int lastButtonState = HIGH; 

void setup() {
  // --- DEBUG ---
  Serial.begin(9600); // 1. Iniciar comunicación serial
  Serial.println("--- EMISOR INICIADO ---");
  // -------------

  pinMode(buttonPin, INPUT_PULLUP);
  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_LOW);
  radio.stopListening();
}

void loop() {
  int currentButtonState = digitalRead(buttonPin);

  if (currentButtonState == LOW && lastButtonState == HIGH) {
    
    // --- DEBUG ---
    Serial.println("¡Botón presionado! Enviando señal..."); // 2. Imprimir en el monitor
    // -------------

    bool signal = true; 
    radio.write(&signal, sizeof(signal));
    
    delay(50); 
  }

  lastButtonState = currentButtonState;
  delay(10);
}
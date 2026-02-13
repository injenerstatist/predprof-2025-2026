#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

#define CE_PIN 9
#define CSN_PIN 10

RF24 radio(CE_PIN, CSN_PIN);
const byte address[6] = "00001";


float targetX = 50; 
float targetY = 50;

void setup() {
  Serial.begin(9600);
  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_HIGH);
  radio.stopListening();
}

void loop() {
  float coords[2] = {targetX, targetY};

  bool success = radio.write(&coords, sizeof(coords));
  if (success) {
    Serial.println("Координаты отправлены");
  } else {
    Serial.println("Ошибка отправки");
  }

  delay(500); 
}
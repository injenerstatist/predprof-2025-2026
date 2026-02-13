#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <Servo.h>

#define CE_PIN 9
#define CSN_PIN 10

RF24 radio(CE_PIN, CSN_PIN);

// Канал и адрес
const byte address[6] = "00001";

Servo servoVertical;

const int laserPin = 1;


float targetX = 0;
float targetY = 0;

void setup() {
  Serial.begin(9600);
  
  servoVertical.attach(1); 
  pinMode(laserPin, OUTPUT);
  digitalWrite(laserPin, LOW); 

  radio.begin();
  radio.openReadingPipe(0, address);
  radio.setPALevel(RF24_PA_HIGH);
  radio.startListening();
}

void loop() {
  if (radio.available()) {
    float coords[2];
    radio.read(&coords, sizeof(coords));
    targetX = coords[0];
    targetY = coords[1];

    int angleVertical = map(targetY, 0, 100, 0, 180);
    servoVertical.write(angleVertical);
    

    digitalWrite(laserPin, HIGH); 
  } else {
    digitalWrite(laserPin, LOW);
  }

  delay(100);
}
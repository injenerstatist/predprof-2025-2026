#include <SPI.h>
#include <RF24.h>
#include <Servo.h>

RF24 radio(9, 10);
const byte address[6] = "00001";

struct Packet {
  uint8_t a;
  uint8_t b;
} pkt;

Servo s1, s2;
const byte laserPin = 4;

void setup() {
  s1.attach(3);
  s2.attach(5);
  pinMode(laserPin, OUTPUT);
  digitalWrite(laserPin, LOW);
  radio.begin();
  radio.setChannel(100);
  radio.setPALevel(RF24_PA_LOW);
  radio.setDataRate(RF24_250KBPS);
  radio.openReadingPipe(1, address);
  radio.startListening();
}

void loop() {
  if (radio.available()) {
    radio.read(&pkt, sizeof(pkt));
    s1.write(pkt.a);
    s2.write(pkt.b);
    delay(800);
    digitalWrite(laserPin, HIGH);
    delay(1000);
    digitalWrite(laserPin, LOW);
    radio.stopListening();
    uint8_t ack = 1;
    radio.write(&ack, sizeof(ack));
    radio.startListening();
  }
}

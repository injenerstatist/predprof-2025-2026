#include <SPI.h>
#include <RF24.h>

RF24 radio(9, 10);
const byte address[6] = "00001";

struct Packet {
  uint8_t a;
  uint8_t b;
} pkt;

void setup() {
  Serial.begin(9600);
  radio.begin();
  radio.setChannel(100);
  radio.setPALevel(RF24_PA_LOW);
  radio.setDataRate(RF24_250KBPS);
  radio.openWritingPipe(address);
  radio.openReadingPipe(1, address);
  radio.startListening();
  randomSeed(analogRead(0));
}

void loop() {
  pkt.a = random(40, 141);
  pkt.b = random(40, 141);

  radio.stopListening();
  radio.write(&pkt, sizeof(pkt));
  radio.startListening();

  unsigned long t = millis();
  bool got = false;
  while (millis() - t < 1000) {
    if (radio.available()) {
      uint8_t dummy;
      radio.read(&dummy, sizeof(dummy));
      got = true;
      break;
    }
  }
  delay(500);
}

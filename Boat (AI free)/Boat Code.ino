#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <Servo.h>

const int CE_PIN = 9;
const int CSN_PIN = 10;
const int LESC_PIN = 5;
const int RESC_PIN = 6;
const int LED_PIN = 3;
const int HORN_PIN = A0;

int HORN_FREQ = 500;
const byte address[6] = "80085";
struct PacketData {
  int motorLeftSpeed;
  int motorRightSpeed;
  bool leftButton;
  bool rightButton;
};

RF24 radio(CE_PIN, CSN_PIN);
Servo LESC;
Servo RESC;

bool lightOn = false;
bool prevLight = false;
PacketData txData;

void setup() {
  Serial.begin(9600);

  pinMode(LED_PIN, OUTPUT);
  pinMode(HORN_PIN, OUTPUT);

  if (!radio.begin()) {
    Serial.println("Radio hardware error!");
    while (1);
  }  
  radio.openReadingPipe(0, address);
  radio.setPALevel(RF24_PA_LOW);
  radio.setPayloadSize(sizeof(PacketData));
  radio.startListening();

  LESC.attach(LESC_PIN, 1000, 2000);
  RESC.attach(RESC_PIN, 1000, 2000);

  digitalWrite(LED_PIN, LOW);
}

void loop() {
  if (radio.available()) {
    radio.read(&txData, sizeof(PacketData));
    int leftPower = txData.motorLeftSpeed;
    int rightPower = txData.motorRightSpeed;
    bool lightButton = txData.leftButton;
    bool hornButton = txData.rightButton;

    LESC.write(leftPower);
    RESC.write(rightPower);

    if ((lightButton == true) && (prevLight == false)){
      lightOn = true;
      digitalWrite(LED_PIN, HIGH);
    }
    if ((lightOn == true) && (lightButton == false)){
      prevLight = true;
    }
    if ((lightButton == true) && (prevLight == true)){
      lightOn = false;
      digitalWrite(LED_PIN, LOW);
    }
    if ((lightButton == false) && (lightOn == false)){
      prevLight = false;
    }

    if (hornButton == true) {
      tone(HORN_PIN, HORN_FREQ);
    
    }else noTone(HORN_PIN);
    
    Serial.print("Left power: ");
    Serial.println(leftPower);
    delay(50);
  } else {
      LESC.write(90);
      RESC.write(90);
      digitalWrite(LED_PIN, HIGH);
      tone(HORN_PIN, HORN_FREQ);
      lightOn = true;
      delay(500);
      if (lightOn == true) {
        lightOn = false;
        digitalWrite(LED_PIN, LOW);
        noTone(HORN_PIN);
      }
      delay(500);
    }
}

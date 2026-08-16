#include <SPI.h>
#include "RF24.h"
#include "rfmessage.hpp"

////////////// Radio setup //////////////
#define PIN_CE      9
#define PIN_CSN     10
#define PIN_IRQ     8

// instantiate an object for the nRF24L01 transceiver
RF24 radio(PIN_CE, PIN_CSN);

// Let these addresses be used for the pair
uint8_t address[6] = { "1Node" };

RfMessage* mess = new RfMessage();

///////////// ADC config ////////////////
#define JOYSTICK_1_X  A4
#define JOYSTICK_1_Y  A5
#define JOYSTICK_2_X  A6
#define JOYSTICK_2_Y  A7

#define REVERT_CHN_AIL  A1
#define REVERT_CHN_ELE  A2
#define REVERT_CHN_RUD  A3

#define SW_1          6
#define SW_2          A0

#define PIN_BEEPER    5

#define ADC_MIN 0
#define ADC_MAX 1023


unsigned long previousMillis = 0;
const long interval = 10;  //ms

///////////// BEEPER ////////////////
#include "simplebeeper.hpp"

SimpleBeeper beeper(PIN_BEEPER);
uint8_t lostCount = 0;

#define LOST_MAX    20

/////////////////////////////////////
void setup() {

  // // Initialize the transceiver on the SPI bus
  Serial.begin(115200);
  beeper.setup();

  while (!radio.begin()) {
    beeper.notifRunning();
  }

  // Serial.println("Radio ok");
  digitalWrite(LED_BUILTIN, HIGH);
  radio.setPALevel(RF24_PA_HIGH);           // RF24_PA_MAX is default.
  radio.setPayloadSize(sizeof(RfMessage));  // float datatype occupies 4 bytes
  radio.setDataRate(RF24_1MBPS);
  radio.stopListening(address);  // put radio in TX mode

  // Analog Config
  pinMode(JOYSTICK_1_X, INPUT);
  pinMode(JOYSTICK_1_Y, INPUT);
  pinMode(JOYSTICK_2_X, INPUT);
  pinMode(JOYSTICK_2_Y, INPUT);
  pinMode(SW_1, INPUT_PULLUP);
  pinMode(SW_2, INPUT_PULLUP);

  // Notify ready
  beeper.notifReady();
}  // setup

void loop() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    mess->channels[CHN_AILERON] = map(analogRead(JOYSTICK_2_Y), ADC_MIN, ADC_MAX, PPM_MIN, PPM_MAX);
    mess->channels[CHN_ELEVATOR] = map(analogRead(JOYSTICK_2_X), ADC_MIN, ADC_MAX, PPM_MIN, PPM_MAX);
    mess->channels[CHN_THRUST] = map(analogRead(JOYSTICK_1_X), ADC_MIN, ADC_MAX, PPM_MIN, PPM_MAX);
    // mess->channels[CHN_VAR_1] = map(analogRead(POT_1), ADC_MIN, ADC_MAX, PPM_MIN, PPM_MAX);
    // mess->channels[CHN_VAR_2] = map(analogRead(POT_2), ADC_MIN, ADC_MAX, PPM_MIN, PPM_MAX);
    mess->channels[CHN_RUDDER] = map(analogRead(JOYSTICK_1_Y), ADC_MIN, ADC_MAX, PPM_MIN, PPM_MAX);
    mess->channels[CHN_ARM] = digitalRead(SW_1) ? PPM_MAX : PPM_MIN;
    mess->channels[CHN_MODE] = digitalRead(SW_2) ? PPM_MAX : PPM_MIN;

    bool _succ = radio.write(mess, sizeof(RfMessage));  // transmit & save the report
    if (_succ) lostCount = 0;
    else {
      lostCount ++;
      if (lostCount > LOST_MAX) beeper.beep(1, 50);
    }
  }
}  // loop

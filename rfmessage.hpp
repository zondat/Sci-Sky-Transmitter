#pragma once

#define NB_CHANNELS             16
#define PPM_MAX                 2000
#define PPM_MIN                 1000
#define CHN_AILERON             1
#define CHN_ELEVATOR            2
#define CHN_THRUST              3
#define CHN_RUDDER              4
#define CHN_VAR_1								5	
#define CHN_VAR_2								7
#define CHN_ARM                 9
#define CHN_MODE                6

class RfMessage {
public:
  uint16_t channels[NB_CHANNELS];
  
  RfMessage() {
	for (int i=0; i<NB_CHANNELS; i++) {
		channels[i] = 1500;
	}
	channels[CHN_THRUST] = PPM_MIN;
	channels[CHN_ARM] = PPM_MIN;	
	channels[CHN_MODE] = PPM_MIN;	
  }
};
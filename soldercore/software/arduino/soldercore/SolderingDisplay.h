#ifndef SOLDERINGDISPLAY_H
#define SOLDERINGDISPLAY_H

typedef struct tIronState
{
  uint16_t setpointTemperature;
  uint16_t currentTemperature;
  uint8_t power;
  bool isConnected;  
};

// abstract class SolderingDisplay
class SolderingDisplay 
{
    public:
        virtual void begin (void) = 0; 
        virtual void update (tIronState state) = 0; 
};
#endif

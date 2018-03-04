#ifndef SOLDERINGDISPLAY1306_H
#define SOLDERINGDISPLAY1306_H

#include <Arduino.h>

#include "SolderingDisplay.h"
#include "DisplaySettings.h"

#include <Adafruit_GFX.h>
#include "Adafruit_SSD1306.h"

class SolderingDisplaySSD1306 : public SolderingDisplay 
{  
    public:
        inline SolderingDisplaySSD1306 (void) { Adafruit_SSD1306 display(OLED_RESET); }

        Adafruit_SSD1306 display;

        // override functions
        virtual void begin (void);
        virtual void update (tIronState state);
        
    private:
        void drawSetpointTemperature (int temperature);
        void drawCurrentTemperature (int temperature);
        void drawNotConnected (void);
        void drawPowerBar (int power);
};
#endif

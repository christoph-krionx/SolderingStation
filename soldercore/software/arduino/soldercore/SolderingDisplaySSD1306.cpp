#include "SolderingDisplaySSD1306.h"

void SolderingDisplaySSD1306::begin(void)
{
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);  // initialize with the I2C addr 0x3D (for the 128x64)
  display.clearDisplay();
}

void SolderingDisplaySSD1306::update(tIronState state)
{
  display.clearDisplay();
  display.setTextColor(WHITE);
  
  this->drawSetpointTemperature(state.setpointTemperature);
  
  if(state.isConnected)
    this->drawCurrentTemperature(state.currentTemperature);
  else
    this->drawNotConnected();
  
  this->drawPowerBar(state.power);

  // refresh display
  display.display();
}

void SolderingDisplaySSD1306::drawSetpointTemperature(int temperature)
{
  display.setTextSize(FONTSIZE_SETPOINT);
  display.setCursor(0,0);
  display.print(temperature, DEC);
  display.print((char)247);display.println("C");
}

void SolderingDisplaySSD1306::drawCurrentTemperature(int temperature)
{
  display.setTextSize(FONTSIZE_CURRENT);  
  display.print(temperature, DEC);
  display.setTextSize(FONTSIZE_UNIT);
  display.print((char)247);display.print("C");
}

void SolderingDisplaySSD1306::drawNotConnected(void)
{
  display.setTextSize(FONTSIZE_CURRENT);  
  display.print("---");
  display.setTextSize(FONTSIZE_UNIT);
  display.print((char)247);display.print("C");
}

void SolderingDisplaySSD1306::drawPowerBar(int power)
{
  display.fillRect(0,55,power,8,1);
}

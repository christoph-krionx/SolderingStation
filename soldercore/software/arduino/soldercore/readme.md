# SolderCore
###### DisplayInterface
To use the status display uncomment this line at the top of soldercore.ino.
```
#define USE_DISPLAY
```

Interface to another display type by creating your own class inherited by SolderingDisplay.

SolderingDisplaySSD1306 requires **Adafruit_GFX library**.

###### EncoderInterface
To use an Encoder to change Tip Temperature in 10° Steps uncomment this line at the top of soldercore.ino.
```
#define USE_ENCODER
```

Shitty Internal Pullups are activated for the Encoder Interface Pins. Better add real ones!
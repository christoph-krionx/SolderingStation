#define FET_ON PORTB |= (1 << PD4)
#define FET_OFF PORTB &= ~(1 << PD4)

#define INIT            0
#define FALLING_EDGE    1
#define START_OF_PULSE  2
#define END_OF_PULSE    3
#define FAILSAVE        4

#define TRUE            1
#define FALSE           0

#define PWM_MAX         30

// ADC channels
#define POTI            7
#define THERMOCOUPLE    0
#define AMBIENT         1

// Thermocouple parameters
#define THERMO_K        0.65
#define THERMO_D        70

// 0,5ms = 8xCLKFREQ/1024 -> prescaler for timer0 is 1024; preloadvalue = 255 - 8 = 247
#define CNT0_preload_pause_duration 245
#define CNT0_prescaler_pause_duration (1 << CS02) | (1 << CS00)

// 8ms = 125xCLKFREQ/1024 -> prescaler for timer0 is 1024; preloadvalue = 255 - 125 = 130
#define CNT0_preload_pulse_duration 130
#define CNT0_prescaler_pulse_duration (1 << CS02) | (1 << CS00)

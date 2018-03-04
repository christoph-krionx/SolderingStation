#define FET_ON PORTD |= (1 << PD4)
#define FET_OFF PORTD &= ~(1 << PD4)

#define LED_ON PORTD |= (1 << PD5)
#define LED_OFF PORTD &= ~(1 << PD5)

#define INIT            0
#define FALLING_EDGE    1
#define START_OF_PULSE  2
#define END_OF_PULSE    3
#define FAILSAVE        4

#define TRUE            1
#define FALSE           0

#define PWM_MAX         60

#define HIBERNATION_PIN  6

// temperature settings / limits
#define MIN_TEMP          200
#define MAX_TEMP          400
#define HIBERNATION_TEMP  100
#define DEFAULT_TEMP      210

#define IRON_CONNECTED_TRHD 600

// ADC channels
#define POTI            2
#define THERMOCOUPLE    0
#define AMBIENT         1

// Thermocouple parameters
#define THERMO_K        0.65
#define THERMO_D        70

// 0,5ms = 8xCLKFREQ/1024 -> prescaler for timer0 is 1024; preloadvalue = 255 - 8 = 247    //245
#define CNT0_preload_pause_duration 235
#define CNT0_prescaler_pause_duration (1 << CS02) | (1 << CS00)

// 8ms = 125xCLKFREQ/1024 -> prescaler for timer0 is 1024; preloadvalue = 255 - 125 = 130
#define CNT0_preload_pulse_duration 130
#define CNT0_prescaler_pulse_duration (1 << CS02) | (1 << CS00)

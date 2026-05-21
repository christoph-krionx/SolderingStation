#include <avr/io.h>
#include <avr/interrupt.h>

#include "defines.h"
#include "PID_v1.h"


//#define USE_DISPLAY
//#define USE_ENCODER


#ifdef USE_DISPLAY
//#include "SolderingDisplaySSD1306.h"
//SolderingDisplaySSD1306 ironDisplay;
tIronState ironState;
#endif

#ifdef USE_ENCODER
#include "Encoder.h"
#define ENCODER_STEP_SIZE 4
//Connect Encoder to Pins 11 and 12
Encoder rotEncoder(11, 12);
int32_t rotVal = -999;
#endif

static volatile uint8_t busy;
static volatile uint8_t state;
static volatile uint8_t pwm_cnt;
static volatile uint8_t mains_cnt;
volatile uint8_t send_vals;

// heater power 0 - 100
static volatile uint8_t pwm_val;

static volatile uint16_t poti_adc_val;
static volatile uint16_t thermo_adc_val;
static volatile int16_t thermo_adc_fil;
static volatile uint16_t thermo_temp;
static volatile uint8_t ambient_temp;

//Define Variables for PID
double Setpoint, Input, Output;

//Specify the links and initial tuning parameters
double Kp=2, Ki=1, Kd=0; //p=50
PID myPID(&Input, &Output, &Setpoint, Kp, Ki, Kd, DIRECT);

void setup(void);
void loop(void);
void mainsCounter(void);
void mainsTrigger(void);
void zeroCrossing(void);
void ADC_Init(void);
uint16_t ADC_Read(uint8_t);
uint16_t ADC_Read_Avg(uint8_t, uint8_t);

void mainsTrigger()
{
  
  FET_OFF;
  LED_OFF;

  if(!digitalRead(HIBERNATION_PIN))
  {
    #ifdef USE_ENCODER
    poti_adc_val = DEFAULT_TEMP + (rotVal/ENCODER_STEP_SIZE) * 10;
    #else
    // poti defines setpoint for pid
    poti_adc_val = ADC_Read_Avg(POTI, 128); 
    poti_adc_val = map(poti_adc_val, 0, 1023, MIN_TEMP, MAX_TEMP);
    #endif
    
    if (poti_adc_val > MAX_TEMP)
    {
      poti_adc_val = MAX_TEMP;
    }
  
    if (poti_adc_val < MIN_TEMP)
    {
      poti_adc_val = MIN_TEMP;
    }
  }
  else
  {
    poti_adc_val = HIBERNATION_TEMP;
  }
  
  Setpoint = poti_adc_val;
  
  /*
  pwm_val = poti_adc_val/8;
  if (pwm_val > 100)
  {
    pwm_val = 100;
  }
  */
}


void zeroCrossing()
{
  // read thermocouple right before switching on the fet
  thermo_adc_val = ADC_Read_Avg(THERMOCOUPLE, 16);

/*
  if(thermo_adc_val > IRON_CONNECTED_TRHD)
    ironState.isConnected = false;
  else
    ironState.isConnected = true;

*/
  // switch fet depending on requested pwm value
  pwm_cnt = pwm_cnt + pwm_val;
  if (pwm_cnt > 100)
  {
    pwm_cnt = pwm_cnt - 100;
    FET_ON;
    LED_ON;
  }

  // fet is activated - following code has to be finished (=set busy to zero)
  // until the next mains trigger signal otherwise the system changes to failsave mode
  busy = 1;
  {
    int16_t tmp;
    
    // filter input signal
    tmp = (thermo_adc_val - thermo_adc_fil);
    thermo_adc_fil = thermo_adc_fil + tmp/8;

    // convert adc value to temp and feed to pid
    thermo_temp = THERMO_K * thermo_adc_fil + THERMO_D - ambient_temp;
    Input = thermo_temp;
    myPID.Compute();

    // push pid result to heater pwm
    pwm_val = Output;

    if (pwm_val > PWM_MAX)
    {
      pwm_val = PWM_MAX;
    }

  }
  busy = 0;
  
}


void loop() {
  // put your main code here, to run repeatedly:
  #ifdef USE_ENCODER
  int32_t rotValNew;
  rotValNew = rotEncoder.read();
  
  if ( rotValNew != rotVal)
  {
    rotVal = rotValNew;
  }
  #endif
  
  if (send_vals == 1)
  {
    send_vals = 0;
    Serial.print("{TIMEPLOT:Thermo|D|Thermo|T|");
    Serial.print(thermo_temp);
    Serial.print("}\n");
   
    Serial.print("{TIMEPLOT:Thermo|D|PWM|T|");
    Serial.print(pwm_val);
    Serial.print("}\n");

    //Serial.print("{TIMEPLOT:Thermo|D|Thermo_ADC|T|");
    //Serial.print(thermo_adc_val);
    //Serial.print("}\n");

    Serial.print("{TIMEPLOT:Thermo|D|Setpoint|T|");
    Serial.print(poti_adc_val);
    Serial.print("}\n");

    //ironState.setpointTemperature = poti_adc_val;
    //ironState.currentTemperature = thermo_temp;
    //ironState.power = pwm_val;

    #ifdef USE_DISPLAY
    ironDisplay.update(ironState);
    #endif
    
    /*
    Serial.print("\npwm_val:");
    Serial.print(pwm_val);

    Serial.print(" poti_adc_val:");
    Serial.print(poti_adc_val);

    Serial.print(" thermo_adc_val:");
    Serial.print(thermo_adc_val);
    */
  }

}

// use own main function to prevent arduino
// core to initialize any cpu modules
int main( void )
{
  setup();
  while ( true ) {
    loop();
  }
}

void setup() {
  // set clock prescaler to 1
  CLKPR = 0x80;    
  CLKPR = 0x00;    

  // configure error LED as output signal
  PORTB &= ~(1 << PB5);
  DDRB |= (1 << PB5);

  // zero cross signal is connected to INT0 (PD2, D2)
  DDRD &= ~(1 << PD2);     

  // configure fet out signal as output (PD4, D4)
  PORTD &= ~(1 << PD4);
  DDRD |= (1 << PD4);

  // configure led out signal as output (PD5, D5)
  PORTD &= ~(1 << PD5);
  DDRD |= (1 << PD5);

  // configure INT0 to react to the falling edge
  EICRA = (1 << ISC01);

  // enable INT0 interrupt request
  EIMSK = (1 << INT0);

  // set timer0 to normal mode
  TCCR0A = 0;
  
  // enable timer0 overflow interrupt
  TIMSK0 |= (1 << TOIE0);

  busy = false;
  send_vals = 0;
  mains_cnt = 0;
  pwm_cnt = 0;
  pwm_val = 35;
  state = INIT;
  thermo_adc_fil = 0;
  thermo_temp = 0;
  ambient_temp = 21;

  ADC_init();
  Serial.begin(57600);
  
  pinMode(HIBERNATION_PIN, INPUT);
  digitalWrite(HIBERNATION_PIN, HIGH);

  #ifdef USE_DISPLAY
  ironDisplay.begin();
  #endif

  // init PID
  Input = 25;
  Setpoint = 100;

  //turn the PID on
  myPID.SetMode(AUTOMATIC);

  sei();                    // turn on interrupts

}



/* ADC initialisieren */
void ADC_init(void)
{
  // die Versorgungsspannung AVcc als Referenz wählen:
  ADMUX = (1<<REFS0);    
  // oder interne Referenzspannung als Referenz für den ADC wählen:
  // ADMUX = (1<<REFS1) | (1<<REFS0);

  // Bit ADFR ("free running") in ADCSRA steht beim Einschalten
  // schon auf 0, also single conversion
  ADCSRA = (1<<ADPS1) | (1<<ADPS0);     // Frequenzvorteiler
  ADCSRA |= (1<<ADEN);                  // ADC aktivieren

  /* nach Aktivieren des ADC wird ein "Dummy-Readout" empfohlen, man liest
     also einen Wert und verwirft diesen, um den ADC "warmlaufen zu lassen" */

  ADCSRA |= (1<<ADSC);                  // eine ADC-Wandlung 
  while (ADCSRA & (1<<ADSC) ) {         // auf Abschluss der Konvertierung warten
  }
  /* ADCW muss einmal gelesen werden, sonst wird Ergebnis der nächsten
     Wandlung nicht übernommen. */
  (void) ADCW;
}


/* ADC Einzelmessung */
uint16_t ADC_Read( uint8_t channel )
{
  // Kanal waehlen, ohne andere Bits zu beeinflußen
  ADMUX = (ADMUX & ~(0x1F)) | (channel & 0x1F);
  ADCSRA |= (1<<ADSC);            // eine Wandlung "single conversion"
  while (ADCSRA & (1<<ADSC) ) {   // auf Abschluss der Konvertierung warten
  }
  return ADCW;                    // ADC auslesen und zurückgeben
}

/* ADC Mehrfachmessung mit Mittelwertbbildung */
uint16_t ADC_Read_Avg( uint8_t channel, uint8_t nsamples)
{
  uint32_t sum = 0;

  for (uint8_t i = 0; i < nsamples; ++i ) {
    sum += ADC_Read( channel );
  }

  return (uint16_t)( sum / nsamples );
}

void mainsCounter()
{
  mains_cnt++;
  if (mains_cnt >= 10)
  {
    mains_cnt = 0;
    send_vals = 1;
  }
  
}

// this function is called on the falling edge of the zero cross signal
ISR (INT0_vect)
{
  if (busy) 
  {
    // data processing has to be finished until this trigger!
    state = FAILSAVE;
    return;
  }

  if (state == FAILSAVE)
  {
    return;
  }
 
  // set next state
  state = START_OF_PULSE;

  // load and start counter with trigger to zero crossing delay
  TCNT0 = CNT0_preload_pause_duration; // Reload Timer0 counter
  TCCR0B = CNT0_prescaler_pause_duration; // Begin Timer0.
  sei();

  mainsTrigger();
}


ISR(TIMER0_OVF_vect)
{
  TCCR0B = 0; // Disable Timer1 to prevent re-entering this interrupt when it's not needed.
  cli();
  
  switch (state) {
    case START_OF_PULSE:
      // voltage of the mains should be zero now
      zeroCrossing();

      // set next state
      state = END_OF_PULSE;
      
      // load and start counter with pulse duration time
      TCNT0 = CNT0_preload_pulse_duration; 
      TCCR0B = CNT0_prescaler_pulse_duration; 
      
      // count mains cycles and trigger serial info
      mainsCounter();
      
      sei();
      break;
      
    case END_OF_PULSE:
      // this could be used to limit the pulse duration

      // set next state
      state = FALLING_EDGE; 
      break;
      
    default:
      // if state is init, failsave or something unknown -> do nothing
      break;
      }

}

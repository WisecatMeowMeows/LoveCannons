#include "FastLED.h"
#include "PinChangeInt.h"
#include "TimerOne.h"


#define NUM_LEDS 38 //60 Leds/meter   How many leds in your strip?
#define NUMBTNS  4  //no buttons on this version
#define NUM_COLORGAPJUMP 10
#define NUMOFREPEATS 136
#define RAINBOWPATTERNREPEAT 12
#define PATTERNREPEAT 3
//#define LIGHTNINGCHASEDELAY 1
#define SPARKLEDELAY 10
#define CYLON1STEP 100
#define CYLON2STEP 12
#define CYLON1DELAY 10  //in milliseconds
#define CYLON2DELAY 20   //in milliseconds
#define SHUTTERDELAY 10
#define LASERPULSEDELAY 0 //subtracted from global delay/speed


//now define map patterns to numbers
#define STARTWAIT       0
#define RAINBOWCHASE    1
#define SOLIDCOLORCHASE 2
#define SPARKLE1        3
#define SPARKLE2        4
#define LASERPULSE      5
#define CYLON1          6
#define CYLON2          7
#define PULSING         8
#define STROBE          9
#define SHUTTERCOLOR    10
#define PAUSEPATTERN    99 //this one doesn't count in the queue

#define MAXNUMPATTERNS  11




// For led chips like Neopixels, which have a data line, ground, and power, you just
// need to define DATA_PIN.  For led chipsets that are SPI based (four wires - data, clock,
// ground, and power), like the LPD8806 define both DATA_PIN and CLOCK_PIN
#define DATA_PIN 12
#define LED_RED   A3
#define LED_GREEN A4
#define LED_BLUE  A5

#define BTN0    7  //D7
#define LEDCMN0 6  //D6
#define BTN1    11  //D11
#define LEDCMN1 10  //D10
#define BTN2    5  //D5
#define LEDCMN2 4  //D4
#define BTN3    9  //D9
#define LEDCMN3 8  //D8

// Define the array of leds
//CRGB leds1[NUM_LEDS_small], leds2[NUM_LEDS],leds3[NUM_LEDS], leds4[NUM_LEDS_small],leds5[NUM_LEDS],leds6[NUM_LEDS];
CRGB leds1[NUM_LEDS];

uint8_t j = 0;
volatile uint8_t gBrite = 127; //brightness level
volatile uint16_t gSpeed = 60;      //inverse of speed. the delay between color cycles
volatile uint8_t gHue = 0;

volatile uint8_t gPatternSel = SOLIDCOLORCHASE;
volatile uint8_t gPatternResume = 99;
uint8_t gButtonPins[] = {5,7,9,11};
uint8_t gButtonLEDs[] = {4,6,8,10};


  
void setup() { 
  Serial.begin(115200);
  //setup buttons
  pinMode(LED_RED,OUTPUT);
  digitalWrite(LED_RED,LOW);
  pinMode(LED_GREEN,OUTPUT);
  digitalWrite(LED_GREEN,LOW);
  pinMode(LED_BLUE,OUTPUT);
  digitalWrite(LED_BLUE,LOW);
  //setup the 4-button grid
  for (int i=0; i<4; i++) {
    pinMode(gButtonPins[i], INPUT);
    digitalWrite(gButtonPins[i],HIGH); //enable pull-up resistor
    //attachPinChangeInterrupt(gButtonPins[i], readButtons, FALLING);

    pinMode(gButtonLEDs[i],OUTPUT);// setup btnLEDs
    digitalWrite(gButtonLEDs[i],HIGH);
  }
  
  digitalWrite(gButtonLEDs[2],LOW); //turn off button 2
//  attachPinChangeInterrupt(gButtonPins[0], btnIncBrite, FALLING);
//  attachPinChangeInterrupt(gButtonPins[1], btnDecBrite, FALLING);
//  attachPinChangeInterrupt(gButtonPins[2], pausePattern, FALLING);
//  attachPinChangeInterrupt(gButtonPins[3], btnChangePattern, FALLING);
  
  // Uncomment/edit one of the following lines for your leds arrangement.
  // FastLED.addLeds<WS2812, DATA_PIN, RGB>(leds, NUM_LEDS);
  // FastLED.addLeds<WS2812B, DATA_PIN, RGB>(leds, NUM_LEDS);
  FastLED.addLeds<NEOPIXEL, DATA_PIN>(leds1, NUM_LEDS); 
  
  strobe();
}

void loop() { 
  
 //Serial.println("loop");
 //if (gHue == 255) gHue = 0;  //gHue is a uint8 , so it will naturally roll over

//switch (gPatternSel) {

// case STARTWAIT:
//      all_leds_off();
//      blinkAllBtns();
// case LASERPULSE:
      //laserpulse(gHue);
      //laserpulse(gHue); //do it twice!
      //gHue+=40;
//      break;
// case RAINBOWCHASE:
      rainbow_chase();
//      break;
// case SOLIDCOLORCHASE:
      solid_color_chase();
//      break;
// case PULSING:
      pulsing(255,0);  //white
//      break;
// case STROBE:
      strobe(); //white
 //     break;
// case SPARKLE1:
      sparkle1(random(0,5),200);  //sparkle turns on every 6th LED, so a number from 0to5 to start is needed
 //     break;
 //case SPARKLE2:
      sparkle1(random(0,5), gHue); //sparkle with color cycle
//    gHue+=30;
//    break;
// case CYLON1:
      //Serial.println("cylon");
      cylon1(gHue);
//      gHue+=30;
//      break;
// case CYLON2:
      cylon2(gHue);
//     gHue+=30;
//      break;
// case SHUTTERCOLOR:
      shuttercolor(gHue);
      gHue+=40;
//      break;
//  case PAUSEPATTERN:
//      delay(20);
//      break;
 }
//}

//=========ISRs

/*void readButtons() {
  //Serial.println("readButtons");
  //buttons 0 & 1 are brightness up & down
  if (digitalRead(gButtonPins[0]) == HIGH && gBrite < 246) gBrite+=10;
  if (digitalRead(gButtonPins[1]) == HIGH && gBrite > 9  ) gBrite-=10;
  
  //buttons 2 & 3 are speed up & down
  //if (digitalRead(gButtonPins[2]) == HIGH  && gSpeed > 0   ) gSpeed-=10;  //gSpeed is actually a delay :)
  //if (digitalRead(gButtonPins[3]) == HIGH  && gSpeed < 1000) gSpeed+=10;
  
  //buttons 3 is change pattern
  //if (digitalRead(gButtonPins[3]) == LOW ) {
  //  gPatternSel++;
  //}
  //if (digitalRead(gButtonPins[5]) == HIGH && gPatternSel > 0                  ) gPatternSel--;
  /*
    for (int i=0; i<6; i++) {
      if (digitalRead(gButtonPins[i]) == HIGH) Serial.print(i);
    }*/

  //strobe(); //flash all LEDs to indicate a button was pressed
  //blinkAllBtns();
  //debug
  /*Serial.print(gBrite);
  Serial.print(" ");
  Serial.print(gSpeed);
  Serial.print(" ");
  Serial.println(gPatternSel);*/
  //} */

void btnIncBrite() {
  if (gBrite < 246) gBrite+=10;
  digitalWrite(gButtonLEDs[0],LOW);
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  digitalWrite(gButtonLEDs[0],HIGH);
}
void btnDecBrite(){
  if (gBrite > 9  ) gBrite-=10;
  digitalWrite(gButtonLEDs[1],LOW);
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  digitalWrite(gButtonLEDs[1],HIGH);
}
void pausePattern(){
  uint8_t temp;

  //swap out two values of gPatternResume and gPatternSel
  temp = gPatternResume;
  gPatternResume = gPatternSel;
  gPatternSel = temp;
  
  //gPatternSel = 0;
  digitalWrite(gButtonLEDs[2],LOW);
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  digitalWrite(gButtonLEDs[2],HIGH);
}
void btnChangePattern() {
  gPatternSel++;
  if (gPatternSel > MAXNUMPATTERNS) gPatternSel=0;
  digitalWrite(gButtonLEDs[3],LOW);
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  delayMicroseconds(16383);  //only the us delay works in ISR's
  digitalWrite(gButtonLEDs[3],HIGH);
}



//----patterns-----------------------------------

void solid_color_chase() {
  
  uint8_t thisBrite;
  uint8_t tempInc;
  uint8_t j = 0;
  
  for (int hue=0; hue<256; hue+=20) {
      for (int repeat = 0; repeat < NUMOFREPEATS; repeat++) {
        if (j == 255) j = 0;
        for (int i=0;i<NUM_LEDS;i++) {
          if (gPatternSel != SOLIDCOLORCHASE) return;
          //now must 'scale' the brightness, remap 
          tempInc = 255 - (j+i*20);
          thisBrite = map(tempInc,0,255,0,gBrite);
          leds1[i] = CHSV(hue,255,thisBrite); //brightness is complicated here
          //FastLED.showColor(CHSV(j+i*1,255,100));
          //FastLED.show();
        }
        FastLED.show();
        delay(gSpeed);
        j+=NUM_COLORGAPJUMP;
       }
      }
}

void rainbow_chase() {
      for (uint8_t repeat = 0; repeat < NUMOFREPEATS; repeat++) {
        //if (j == 255) j = 0;  //not needed when j is a uint8, as it will naturally roll over
        for (int i=0;i<NUM_LEDS;i++) {
          if (gPatternSel != RAINBOWCHASE) return;
          // Turn the LED on, then pause
          leds1[i] =  CHSV(j+i*5,255,gBrite);
        }
        FastLED.show();
        delay(gSpeed);
        j+=NUM_COLORGAPJUMP;
       }
}

/*
void single_led_chase() {
        for (int i=0;i<NUM_LEDS;i++) {
          // Turn the LED on, then pause
          leds1[i] =  CHSV(255,0,gBrite);
          FastLED.show(); 
          delay(LIGHTNINGCHASEDELAY);
          leds1[i] =  CHSV(255,0,0); //off
          delay(LIGHTNINGCHASEDELAY);
        }
}*/

void sparkle1(int startLED, uint8_t iHue) {
    //turn on every 6th light, then down brightness
  uint8_t iBrite[] = {255,40,200,100,255,120};
  for (uint8_t j = 0; j<6; j++) {
    if ((gPatternSel < SPARKLE1) && (gPatternSel > SPARKLE2)) return;
    for (int i = startLED; i<NUM_LEDS; i+=6) {
      leds1[i] = CHSV(iHue,255,iBrite[j]);
    }
    FastLED.show();
    delay(SPARKLEDELAY);
  }
  all_leds_off();
}
/*
void simpleCycle() {
  uint8_t stepsize = abs(256/NUM_LEDS);
  for (int i=0;i<NUM_LEDS;i++) {
    if (gPatternSel != SIMPLECYCLE) return;
    leds1[i] = CHSV(i*4*stepsize,255,gBrite); 
    FastLED.show();
    delay(abs(gSpeed/10));
  }
}*/

void laserpulse(int ihue) {
   for (int i=0;i<NUM_LEDS;i++) {
     if (gPatternSel != LASERPULSE) return;
     //make pulse shoot forward fast
     leds1[i] = CHSV(ihue,255,gBrite);
     FastLED.show();
     delay(LASERPULSEDELAY);
     if (i>5) leds1[i-6] = CHSV(0,0,0);
     FastLED.show();
  }
  all_leds_off();
}

void cylon1(int ihue) {
  for (int i=0;i<CYLON1STEP;i++) {
    if (gPatternSel != CYLON1) return;
    //make cylon eye go back and forth once
    leds1[i] = CHSV(ihue,255,gBrite);
    FastLED.show();
    delay(CYLON1DELAY);
    if (i>1) leds1[i-2] = CHSV(0,0,0);
    FastLED.show();
  }
  for (int i=CYLON1STEP-1; i>=0;i--) {
    if (gPatternSel != CYLON1) return;
    leds1[i] = CHSV(ihue,255,gBrite);
    FastLED.show();
    delay(CYLON1DELAY);
    if (i<CYLON1STEP) leds1[i+2] = CHSV(0,0,0);
    FastLED.show();
  }
}

void cylon2(int ihue) {
  int index=0;
  for (int i=0;i<CYLON2STEP;i++) {
    if (gPatternSel != CYLON2) return;
    //make cylon eye go back and forth once
    for (uint8_t j=0;j<abs(NUM_LEDS/CYLON2STEP);j++) {
      index = i+j*CYLON2STEP;
      if (index>=0 && index<NUM_LEDS) leds1[index] = CHSV(ihue,255,gBrite);
    }
    FastLED.show();
    delay(CYLON2DELAY);
    for (uint8_t j=0;j<abs(NUM_LEDS/CYLON2STEP);j++) {
      index = i+j*CYLON2STEP;
      if (index>=0 && index<NUM_LEDS) {
          if (index>1) leds1[index-2] = CHSV(0,0,0);
      }
      }
    }
    FastLED.show();

  for (int i=CYLON2STEP-1; i>=0;i--) {
    if (gPatternSel != CYLON2) return;
    for (uint8_t j=0;j<abs(NUM_LEDS/CYLON2STEP);j++) {
      index = i+j*CYLON2STEP;
      if (index>=0 && index<NUM_LEDS) leds1[index] = CHSV(ihue,255,gBrite);
    }
    FastLED.show();
    delay(CYLON2DELAY);
    for (uint8_t j=0;j<abs(NUM_LEDS/CYLON2STEP);j++) {
      index = i+j*CYLON2STEP;
      if (index>=0 && index<NUM_LEDS) {
        leds1[index+2] = CHSV(0,0,0);
      }
    }
    FastLED.show();
  }
}

void shuttercolor(int ihue) {
  int index=0;
  for (int i=0;i<CYLON2STEP;i++) {
    if (gPatternSel != SHUTTERCOLOR) return;
    
    for (uint8_t j=0;j<abs(NUM_LEDS/CYLON2STEP);j++) {
      index = i+j*CYLON2STEP;
      if (index>=0 && index<NUM_LEDS) leds1[index] = CHSV(ihue,255,gBrite);
    }
    FastLED.show();
    delay(SHUTTERDELAY);
  }
  for (int i=CYLON2STEP-1; i>=0;i--) {
    if (gPatternSel != SHUTTERCOLOR) return;
    for (uint8_t j=0;j<abs(NUM_LEDS/CYLON2STEP);j++) {
      index = i+j*CYLON2STEP;
      if (index>=0 && index<NUM_LEDS) leds1[index] = CHSV(ihue,255,gBrite);
    }
    FastLED.show();
    delay(SHUTTERDELAY);
  }
}

void pulsing(uint8_t iHue, uint8_t iSat) {
  for(uint8_t iBrite=0;iBrite<gBrite;iBrite+=10) {
    if (gPatternSel != PULSING) return;
    for(int i=0;i<NUM_LEDS;i++) {
      leds1[i]=CHSV(iHue,iSat,iBrite);
    }
    FastLED.show();
    delay(abs(gSpeed/10));
  }

  for(uint8_t iBrite=gBrite;iBrite>0;iBrite-=10) {
    if (gPatternSel != PULSING) return;
    for(int i=0;i<NUM_LEDS;i++) {
      leds1[i]=CHSV(iHue,iSat,iBrite);
    }
    FastLED.show();
    delay(abs(gSpeed/10));
  }
}

void strobe() {
  all_leds_on(255,0);  //white
  all_leds_off();
}


void all_leds_on(uint8_t iHue,uint8_t iSat) {
  for (int i=0;i<NUM_LEDS;i++) {
    leds1[i] = CHSV(iHue,iSat,gBrite); 
  }
  FastLED.show();
}
void all_leds_off() {
  for (int i=0;i<NUM_LEDS;i++) {
    leds1[i] = CHSV(255,255,0); 
  }
  FastLED.show();
}

void blinkAllBtns() {
  //uint8_t i;
  //for (i=0;i<NUMBTNS;i++) {
    //digitalWrite(gButtonLEDs[i],LOW);
  //}
  digitalWrite(LED_RED,HIGH);
  digitalWrite(LED_GREEN,HIGH);
  digitalWrite(LED_BLUE,HIGH);
  
  delay(200);
  //for (i=0;i<NUMBTNS;i++) {
  //  digitalWrite(gButtonLEDs[i], HIGH);
  //}
  digitalWrite(LED_RED,LOW);
  digitalWrite(LED_GREEN,LOW);
  digitalWrite(LED_BLUE,LOW);
  delay(200);
}

/*
void pulseAllBtns() {
  for(uint8_t iBrite=0;iBrite<gBrite;iBrite+=10) {
    //if (gPatternSel != PULSING) return;
    for(int i=0;i<NUM_LEDS;i++) {
      softPWM something something gButtonLEDs[i]
    }
    FastLED.show();
    delay(abs(gSpeed/10));
  }

  for(uint8_t iBrite=gBrite;iBrite>0;iBrite-=10) {
    if (gPatternSel != PULSING) return;
    for(int i=0;i<NUM_LEDS;i++) {
      softPWM something something leds1[i]=CHSV(iHue,iSat,iBrite);
    }
    FastLED.show();
    delay(abs(gSpeed/10));
  }
  
}*/


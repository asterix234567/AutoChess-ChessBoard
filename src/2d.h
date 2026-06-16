#ifndef STEPPER_H
#define STEPPER_H

#include "TMC2208Stepper.h"  

// Stepp 1 ist links
#define EN_PIN_S1      33  
#define STEP_PIN_S1    25  
#define DIR_PIN_S1     26

// Stepp 2 ist rechts
#define EN_PIN_S2      27 
#define STEP_PIN_S2    12
#define DIR_PIN_S2     14

// Serial 1 mapped
#define RX_PIN      18
#define TX_PIN      19

// Sensor Pins
#define PIN_SENSORX 2
#define PIN_SENSORY 4

#define PIN_ELEKTROMOTOR 32

extern TMC2208Stepper driver1;  // Create driver and use
extern TMC2208Stepper driver2;  // Create driver and use

typedef struct{
  int x;
  int y;
}POSITION;

void rechne_weg(POSITION start, POSITION ziel);
void kalibrieren(); // Start bei stelle x = 8 y = 0
void electromotor(bool on);
POSITION death(POSITION start,POSITION deatfigur, std::string color, std::string name);

void test();
#endif
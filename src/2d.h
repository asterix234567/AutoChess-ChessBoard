#ifndef STEPPER_H
#define STEPPER_H

// Stepper 1 ist links
#define EN_PIN_S1      33  
#define STEP_PIN_S1    5//25  
#define DIR_PIN_S1     4//26

// Stepper 2 ist rechts
#define EN_PIN_S2      27 
#define STEP_PIN_S2    17//12
#define DIR_PIN_S2     16//14

// Sensor Pins
#define PIN_SENSORX 22//2
#define PIN_SENSORY 23//4

#define PIN_ELEKTROMOTOR 32

typedef struct{
  int x;
  int y;
}POSITION;

void rechne_weg(POSITION start, POSITION ziel);
void kalibrieren(); // Start bei stelle x = 8 y = 0
void electromotor(bool on);
POSITION death(POSITION start, POSITION deatfigur, std::string color, std::string name);

void test();
#endif
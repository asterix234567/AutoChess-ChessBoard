#include <Arduino.h>
#include "TMC2208Stepper.h"  
#include "2d.h"  

#define STEPPS 1200 // halber schritt für pferde  // berechnung =>  (360 * u) / (stepschritt * strecke) = 416
#define DELAY  200

int imuhrzeiger = 2;
int gegenuhrzeiger = 1;

bool stepp1ferig = true;
bool stepp2fertig = true;

void* iu_ptr = &imuhrzeiger;
void* gu_ptr = &gegenuhrzeiger;

void stepper1d(void* direction_ptr) {
  int direction = *((int*)direction_ptr);

  if (direction == 2) digitalWrite(DIR_PIN_S1, HIGH);
  if (direction == 1) digitalWrite(DIR_PIN_S1, LOW);

  for (int i = 0; i < 2513; i++) {
    digitalWrite(STEP_PIN_S1, HIGH);
    delayMicroseconds(DELAY);
    digitalWrite(STEP_PIN_S1, LOW);
    delayMicroseconds(DELAY);
  }
}

void stepper2d(void* direction_ptr) {
  int direction = *((int*)direction_ptr);

  if (direction == 2) digitalWrite(DIR_PIN_S2, HIGH);
  if (direction == 1) digitalWrite(DIR_PIN_S2, LOW);

  for (int i = 0; i < 2513; i++) {
    digitalWrite(STEP_PIN_S2, HIGH);
    delayMicroseconds(DELAY);
    digitalWrite(STEP_PIN_S2, LOW);
    delayMicroseconds(DELAY);
  }
}

void stepper1(void* direction_ptr) {
  int direction = *((int*)direction_ptr);

  if (direction == 2) digitalWrite(DIR_PIN_S1, HIGH);
  if (direction == 1) digitalWrite(DIR_PIN_S1, LOW);

  for (int i = 0; i < STEPPS; i++) {
    digitalWrite(STEP_PIN_S1, HIGH);
    delayMicroseconds(DELAY);
    digitalWrite(STEP_PIN_S1, LOW);
    delayMicroseconds(DELAY);
  }

  stepp1ferig = true;
  vTaskDelete(NULL);
}

void stepper2(void* direction_ptr) {
  int direction = *((int*)direction_ptr);

  if (direction == 2) digitalWrite(DIR_PIN_S2, HIGH);
  if (direction == 1) digitalWrite(DIR_PIN_S2, LOW);
    
  for (int i = 0; i < STEPPS; i++) {
      digitalWrite(STEP_PIN_S2, HIGH);
      delayMicroseconds(DELAY);
      digitalWrite(STEP_PIN_S2, LOW);
      delayMicroseconds(DELAY);
  }

  stepp2fertig = true;
  vTaskDelete(NULL);
}

void vorne(){
  xTaskCreatePinnedToCore(stepper1,"Task Rechts",2048,gu_ptr,1,NULL,1);
  xTaskCreatePinnedToCore(stepper2,"Task Links",2048,iu_ptr,1,NULL,1);
  while(!stepp1ferig || !stepp2fertig){
    delay(50);
  }
  stepp1ferig = false;
  stepp2fertig = false;
  delayMicroseconds(1000);
  xTaskCreatePinnedToCore(stepper1,"Task Rechts",2048,gu_ptr,1,NULL,1);
  xTaskCreatePinnedToCore(stepper2,"Task Links",2048,iu_ptr,1,NULL,1);
  Serial.printf("✅ vorne fahren hat funktuniert\n");
}

void hinten(){
  xTaskCreatePinnedToCore(stepper1,"Task Rechts",2048,iu_ptr,1,NULL,1);
  xTaskCreatePinnedToCore(stepper2,"Task Links",2048,gu_ptr,1,NULL,1);
  while(!stepp1ferig || !stepp2fertig){
    delay(50);
  }
  stepp1ferig = false;
  stepp2fertig = false;
  delayMicroseconds(1000);
  xTaskCreatePinnedToCore(stepper1,"Task Rechts",2048,iu_ptr,1,NULL,1);
  xTaskCreatePinnedToCore(stepper2,"Task Links",2048,gu_ptr,1,NULL,1);
  Serial.printf("✅ hinten fahren hat funktuniert\n");
}

void links(){
  xTaskCreatePinnedToCore(stepper1,"Task Rechts",2048,gu_ptr,1,NULL,1);
  xTaskCreatePinnedToCore(stepper2,"Task Links",2048,gu_ptr,1,NULL,1);
  while(!stepp1ferig || !stepp2fertig){
    delay(50);
  }
  stepp1ferig = false;
  stepp2fertig = false;
  delayMicroseconds(1000);
  xTaskCreatePinnedToCore(stepper1,"Task Rechts",2048,gu_ptr,1,NULL,1);
  xTaskCreatePinnedToCore(stepper2,"Task Links",2048,gu_ptr,1,NULL,1);
  Serial.printf("✅ links fahren hat funktuniert\n");
}

void rechts(){
  xTaskCreatePinnedToCore(stepper1,"Task Rechts",2048,iu_ptr,1,NULL,1);///
  xTaskCreatePinnedToCore(stepper2,"Task Links",2048,iu_ptr,1,NULL,1);
  while(!stepp1ferig || !stepp2fertig){
    delay(50);
  }
  stepp1ferig = false;
  stepp2fertig = false;
  delayMicroseconds(1000);
  xTaskCreatePinnedToCore(stepper1,"Task Rechts",2048,iu_ptr,1,NULL,1);
  xTaskCreatePinnedToCore(stepper2,"Task Links",2048,iu_ptr,1,NULL,1);
  Serial.printf("✅ rechts fahren hat funktuniert\n");
}

void test(){
  vorne();
  vorne();
  hinten();
  hinten();
  links();
  links();
  rechts();
  rechts();
}

void lhd(){
  stepper1d(gu_ptr);
  Serial.printf("✅ Links hinten diagonal\n");
}

void rhd(){
  stepper2d(gu_ptr);
  Serial.printf("✅ Rechts hinten diagonal\n");
}

void rvd(){
  stepper1d(iu_ptr);
    Serial.printf("✅ Rechts vorne diagonal\n");
}

void lvd(){
  stepper2d(iu_ptr);
  Serial.printf("✅ Links vorne diagonal\n");

}

void rechts_halb(){
  xTaskCreatePinnedToCore(stepper1,"Task Rechts",2048,gu_ptr,1,NULL,1);
  xTaskCreatePinnedToCore(stepper2,"Task Links",2048,gu_ptr,1,NULL,1);
  Serial.printf("✅ Rechts halb\n");
}

void links_halb(){
  xTaskCreatePinnedToCore(stepper1,"Task Rechts",2048,iu_ptr,1,NULL,1);
  xTaskCreatePinnedToCore(stepper2,"Task Links",2048,iu_ptr,1,NULL,1);
  Serial.printf("✅ Links halb\n");
}

void vorne_halb(){
  xTaskCreatePinnedToCore(stepper1,"Task Rechts",2048,gu_ptr,1,NULL,1);
  xTaskCreatePinnedToCore(stepper2,"Task Links",2048,iu_ptr,1,NULL,1);
  Serial.printf("✅ Vorne halb\n");
}

void hinten_halb(){
  xTaskCreatePinnedToCore(stepper1,"Task Rechts",2048,iu_ptr,1,NULL,1);
  xTaskCreatePinnedToCore(stepper2,"Task Links",2048,gu_ptr,1,NULL,1);
  Serial.printf("✅ Hinten halb\n");
}

void rechne_weg(POSITION start, POSITION ziel){
  Serial.printf("🤔 rechne Weg von (%d/%d) zu (%d/%d)\n ", start.x, start.y, ziel.x,ziel.y);

  POSITION differenz;

  differenz.x = ziel.x - start.x;
  differenz.y = ziel.y - start.y; 

  Serial.printf("ℹ️ x differenz %d = ziel %d - start %d\n", differenz.x, ziel.x, start.x);
  Serial.printf("ℹ️ y differenz %d = ziel %d - start %d\n", differenz.y, ziel.y, start.y);

  if(abs(differenz.x == 2) && abs(differenz.y == 1) || abs(differenz.x == 1) && abs(differenz.y == 2)){  // Pferd
    Serial.printf("ℹ️  Pferd Bewegung\n");

    int lr = 0;

    if(abs(differenz.x) == 1){
      if(differenz.x > 0){ 
        vorne_halb();
        lr = 1;
      }
      else{
        hinten_halb();
        lr = 2;
      }
    
    if(differenz.y > 0){
          rechts();
          rechts();
        }
        else{
          links();
          links();
        }
    }
    else{
      if(differenz.y > 0){ 
        rechts_halb();
        lr = 3;
      }
      else{
        links_halb();
        lr = 4;
      }

      if(differenz.x > 0){
          vorne();
          vorne();
      }
      else{
        hinten();
        hinten();
      }      
    }

    if(lr == 1) vorne_halb();
    if(lr == 2) hinten_halb();
    if(lr == 3) rechts_halb();
    if(lr == 4) links_halb();

    differenz.x = 0;
    differenz.y = 0;
  }
  else if(abs(differenz.x) != abs(differenz.y)){
    Serial.printf("ℹ️  Rechteckige Bewegung\n");
    while(differenz.x > 0){
      rechts(); //
      differenz.x--;
    }

    while(differenz.x < 0){
      links();
      differenz.x++;
    }

    while(differenz.y > 0){
      vorne();
      differenz.y--;
    }

    while(differenz.y < 0){
      hinten();
      differenz.y++;
    }
  }
  else if(abs(differenz.x) == abs(differenz.y)){
    Serial.printf("ℹ️  Diagonale Bewegung\n");

    while(differenz.x != 0 && differenz.y != 0){

      if(differenz.x > 0 && differenz.y > 0){
        rvd();
        differenz.x--;
        differenz.y--;
      }

      if(differenz.x > 0 && differenz.y < 0){
        lvd();
        differenz.x--;
        differenz.y++;
      }

      if(differenz.x < 0 && differenz.y > 0){
        rhd();
        differenz.x++;
        differenz.y--;
      }

      if(differenz.x < 0 && differenz.y < 0){
        lhd();
        differenz.x++;
        differenz.y++;
      }
    }
  }

  Serial.printf("✅✅  Spielzug beendet\n");

}

void electromotor(bool on){
  if(on){
    digitalWrite(PIN_ELEKTROMOTOR, HIGH);
    Serial.printf("⚠️ Elektromagnet On\n");
  }

  if(!on){
    digitalWrite(PIN_ELEKTROMOTOR, LOW);
    Serial.printf("ℹ️  Elektromagnet off\n");
  }
}

POSITION death(POSITION start,POSITION deatfigur){
  POSITION muell = {.x = 8, .y = deatfigur.y};
  Serial.printf("⚠️ Töte Figur...\nℹ️  Tote Figur Position = (%d/%d) Müll Position = (%d/%d)\n", deatfigur.x, deatfigur.y, muell.x, muell.y);

  rechne_weg(start, deatfigur);
  vorne_halb();

  electromotor(true);
  rechne_weg(deatfigur, muell);
  electromotor(false);
  
  hinten_halb();

  return muell;
}

void kalibrieren(){
  digitalWrite(DIR_PIN_S1, LOW);
  digitalWrite(DIR_PIN_S2, HIGH);

  while(digitalRead(PIN_SENSORX) != HIGH){
    digitalWrite(STEP_PIN_S1, HIGH);
    delayMicroseconds(DELAY);
    digitalWrite(STEP_PIN_S1, LOW);
    delayMicroseconds(DELAY);

    digitalWrite(STEP_PIN_S2, HIGH);
    delayMicroseconds(DELAY);
    digitalWrite(STEP_PIN_S2, LOW);
    delayMicroseconds(DELAY);
    
  }

  digitalWrite(DIR_PIN_S1, LOW);
  digitalWrite(DIR_PIN_S2, LOW);

  while(digitalRead(PIN_SENSORY) != HIGH){
    digitalWrite(STEP_PIN_S1, HIGH); 
    delayMicroseconds(DELAY);
    digitalWrite(STEP_PIN_S1, LOW);
    delayMicroseconds(DELAY);

    digitalWrite(STEP_PIN_S2, HIGH);
    delayMicroseconds(DELAY);
    digitalWrite(STEP_PIN_S2, LOW);
    delayMicroseconds(DELAY);
    
  }
  
  int config_stepps_rechts = 100; // muss dann eingestellt werden
  int config_stepps_hinten = 100; // muss dann eingestellt werden

  digitalWrite(DIR_PIN_S1, HIGH);
  digitalWrite(DIR_PIN_S2, HIGH);
  
  for (int i = 0; i < config_stepps_rechts; i++) {
    digitalWrite(STEP_PIN_S1, HIGH);
    delayMicroseconds(DELAY);
    digitalWrite(STEP_PIN_S1, LOW);
    delayMicroseconds(DELAY);
  }

  for (int i = 0; i < config_stepps_rechts; i++) {
    digitalWrite(STEP_PIN_S2, HIGH);
    delayMicroseconds(DELAY);
    digitalWrite(STEP_PIN_S2, LOW);
    delayMicroseconds(DELAY);
  }
  
  digitalWrite(DIR_PIN_S1, HIGH);
  digitalWrite(DIR_PIN_S2, LOW);
  
  for (int i = 0; i < config_stepps_hinten; i++) {
    digitalWrite(STEP_PIN_S2, HIGH);
    delayMicroseconds(DELAY);
    digitalWrite(STEP_PIN_S2, LOW);
    delayMicroseconds(DELAY);
  }

  for (int i = 0; i < config_stepps_hinten; i++) {
    digitalWrite(STEP_PIN_S2, HIGH);
    delayMicroseconds(DELAY);
    digitalWrite(STEP_PIN_S2, LOW);
    delayMicroseconds(DELAY);
  }

  Serial.printf("✅ Kalibrierung erfolgreich\n");
}


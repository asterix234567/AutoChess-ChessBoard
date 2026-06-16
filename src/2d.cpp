#include <Arduino.h>
#include <vector>
#include "TMC2208Stepper.h"  
#include "2d.h"  

#define STEPP         2350 // halber schritt für pferde  // berechnung =>  (360 * u) / (stepschritt * strecke) = 416
#define STEPPSHALB    1175
#define STEPPSVIRTEL  587
#define DELAY         200

#define IMUHR         2
#define GEGENUHR      1

int friedhoflinks;
typedef struct{
  int drehrichtung;
  int stepps;
}STEPPINFO;

STEPPINFO STEPPINFOGU = {GEGENUHR, STEPP};
STEPPINFO STEPPINFOIM = {IMUHR, STEPP};

STEPPINFO STEPPINFOGUH = {GEGENUHR, STEPPSHALB};
STEPPINFO STEPPINFOIMH = {IMUHR, STEPPSHALB};

STEPPINFO STEPPINFOGUV = {GEGENUHR, STEPPSVIRTEL};
STEPPINFO STEPPINFOIMV = {IMUHR, STEPPSVIRTEL};

volatile bool stepp1finished = false;
volatile bool stepp2finished = false;

void Waituntil(){
  while (stepp1finished == false || stepp2finished == false){
    delay(20);
  }
  stepp1finished = false;
  stepp2finished = false;
}

void stepper1d(int direction) {

  if (direction == 2) digitalWrite(DIR_PIN_S1, HIGH);
  if (direction == 1) digitalWrite(DIR_PIN_S1, LOW);

  for (int i = 0; i < 2513; i++) {
    digitalWrite(STEP_PIN_S1, HIGH);
    delayMicroseconds(DELAY*2);
    digitalWrite(STEP_PIN_S1, LOW);
    delayMicroseconds(DELAY*2);
  }
}

void stepper2d(int direction) {

  if (direction == 2) digitalWrite(DIR_PIN_S2, HIGH);
  if (direction == 1) digitalWrite(DIR_PIN_S2, LOW);

  for (int i = 0; i < 2513; i++) {
    digitalWrite(STEP_PIN_S2, HIGH);
    delayMicroseconds(DELAY*2);
    digitalWrite(STEP_PIN_S2, LOW);
    delayMicroseconds(DELAY*2);
  }
}

void stepper1(void* steppinfo_ptr) {
  STEPPINFO steppinfo = *((STEPPINFO*)steppinfo_ptr);

  if (steppinfo.drehrichtung == 2) digitalWrite(DIR_PIN_S1, HIGH);
  if (steppinfo.drehrichtung == 1) digitalWrite(DIR_PIN_S1, LOW);

  for (int i = 0; i < steppinfo.stepps; i++) {
    digitalWrite(STEP_PIN_S1, HIGH);
    delayMicroseconds(DELAY);
    digitalWrite(STEP_PIN_S1, LOW);
    delayMicroseconds(DELAY);
  }

  stepp1finished = true;
  vTaskDelete(NULL);
}

void stepper2(void* steppinfo_ptr) {
  STEPPINFO steppinfo = *((STEPPINFO*)steppinfo_ptr);

  if (steppinfo.drehrichtung == 2) digitalWrite(DIR_PIN_S2, HIGH);
  if (steppinfo.drehrichtung == 1) digitalWrite(DIR_PIN_S2, LOW);
    
  for (int i = 0; i < steppinfo.stepps; i++) {
      digitalWrite(STEP_PIN_S2, HIGH);
      delayMicroseconds(DELAY);
      digitalWrite(STEP_PIN_S2, LOW);
      delayMicroseconds(DELAY);
  }

  stepp2finished = true;
  vTaskDelete(NULL);
}

void vorne(){
  xTaskCreatePinnedToCore(stepper1,"Task Rechts",2048, &STEPPINFOGU,1,NULL,1);
  xTaskCreatePinnedToCore(stepper2,"Task Links",2048, &STEPPINFOIM,1,NULL,1);
  Waituntil();
  Serial.printf("✅ vorne fahren hat funktuniert\n");
}

void hinten(){
  xTaskCreatePinnedToCore(stepper1,"Task Rechts",2048, &STEPPINFOIM,1,NULL,1);
  xTaskCreatePinnedToCore(stepper2,"Task Links",2048, &STEPPINFOGU,1,NULL,1);
  Waituntil();
  Serial.printf("✅ hinten fahren hat funktuniert\n");
}

void links(){
  xTaskCreatePinnedToCore(stepper1,"Task Rechts",2048, &STEPPINFOGU,1,NULL,1);
  xTaskCreatePinnedToCore(stepper2,"Task Links",2048, &STEPPINFOGU,1,NULL,1);
  Waituntil();
  Serial.printf("✅ links fahren hat funktuniert\n");
}

void rechts(){
  xTaskCreatePinnedToCore(stepper1,"Task Rechts",2048, &STEPPINFOIM,1,NULL,1);///
  xTaskCreatePinnedToCore(stepper2,"Task Links",2048, &STEPPINFOIM,1,NULL,1);
  Waituntil();
  Serial.printf("✅ rechts fahren hat funktuniert\n");
}

void lhd(){
  stepper1d(IMUHR);
  Serial.printf("✅ Links hinten diagonal\n");
}

void rhd(){
  stepper2d(IMUHR);
  Serial.printf("✅ Rechts hinten diagonal\n");
}

void rvd(){
  stepper1d(GEGENUHR);
    Serial.printf("✅ Rechts vorne diagonal\n");
}

void lvd(){
  stepper2d(GEGENUHR);
  Serial.printf("✅ Links vorne diagonal\n");

}

void rechts_halb(){
  xTaskCreatePinnedToCore(stepper1,"Task Rechts",2048, &STEPPINFOIMH,1,NULL,1);
  xTaskCreatePinnedToCore(stepper2,"Task Links",2048, &STEPPINFOIMH,1,NULL,1);
  Waituntil();
  Serial.printf("✅ Rechts halb\n");
}

void links_halb(){
  xTaskCreatePinnedToCore(stepper1,"Task Rechts",2048, &STEPPINFOGUH,1,NULL,1);
  xTaskCreatePinnedToCore(stepper2,"Task Links",2048, &STEPPINFOGUH,1,NULL,1);
  Waituntil();
  Serial.printf("✅ Links halb\n");
}

void vorne_halb(){
  xTaskCreatePinnedToCore(stepper1,"Task Rechts",2048, &STEPPINFOGUH,1,NULL,1);
  xTaskCreatePinnedToCore(stepper2,"Task Links",2048, &STEPPINFOIMH,1,NULL,1);
  Waituntil();
  Serial.printf("✅ Vorne halb\n");
}

void hinten_halb(){
  xTaskCreatePinnedToCore(stepper1,"Task Rechts",2048, &STEPPINFOIMH,1,NULL,1);
  xTaskCreatePinnedToCore(stepper2,"Task Links",2048, &STEPPINFOGUH,1,NULL,1);
  Waituntil();
  Serial.printf("✅ Hinten halb\n");
}

void rechts_virtel(){
  xTaskCreatePinnedToCore(stepper1,"Task Rechts",2048, &STEPPINFOIMV,1,NULL,1);
  xTaskCreatePinnedToCore(stepper2,"Task Links",2048, &STEPPINFOIMV,1,NULL,1);
  Waituntil();
  Serial.printf("✅ Rechts virtel\n");
}

void links_virtel(){
  xTaskCreatePinnedToCore(stepper1,"Task Rechts",2048, &STEPPINFOGUV,1,NULL,1);
  xTaskCreatePinnedToCore(stepper2,"Task Links",2048, &STEPPINFOGUV,1,NULL,1);
  Waituntil();
  Serial.printf("✅ Links virtel\n");
}

void vorne_virtel(){
  xTaskCreatePinnedToCore(stepper1,"Task Rechts",2048, &STEPPINFOGUV,1,NULL,1);
  xTaskCreatePinnedToCore(stepper2,"Task Links",2048, &STEPPINFOIMV,1,NULL,1);
  Waituntil();
  Serial.printf("✅ Vorne virtel\n");
}

void hinten_virtel(){
  xTaskCreatePinnedToCore(stepper1,"Task Rechts",2048, &STEPPINFOIMV,1,NULL,1);
  xTaskCreatePinnedToCore(stepper2,"Task Links",2048, &STEPPINFOGUV,1,NULL,1);
  Waituntil();
  Serial.printf("✅ Hinten virtel\n");
}

void test(){

  for (size_t i = 5; i < 0; i--)
  {
    Serial.printf("test startet id %d\n", i);
    delay(1000);
  }
  
  for (size_t i = 0; i < 8; i++)
  {
    hinten();
    delay(3000);
  }
  rechts();
  delay(3000);
  for (size_t i = 0; i < 8; i++)
  {
    vorne();
    delay(3000);
  }
  rechts();
}

void rechne_weg(POSITION start, POSITION ziel){
  Serial.printf("🤔 rechne Weg von (%d/%d) zu (%d/%d)\n ", start.x, start.y, ziel.x,ziel.y);

  POSITION differenz;

  differenz.x = ziel.x - start.x;
  differenz.y = ziel.y - start.y; 

  Serial.printf("ℹ️ x differenz %d = ziel %d - start %d\n", differenz.x, ziel.x, start.x);
  Serial.printf("ℹ️ y differenz %d = ziel %d - start %d\n", differenz.y, ziel.y, start.y);

  if(abs(differenz.x) == 2 && abs(differenz.y) == 1 || abs(differenz.x) == 1 && abs(differenz.y) == 2){  // Pferd
    Serial.printf("ℹ️  Pferd Bewegung\n");

    int lr = 0;

    if(abs(differenz.x) == 1){
      if(differenz.y > 0){ 
        links_halb();
        lr = 1;
      }
      else{
        rechts_halb();
        lr = 2;
      }
    
      if(differenz.y > 0){
        vorne();
        vorne();
      }
      else{
        hinten();
        hinten();
      }
    }
    else{
      if(differenz.x > 0){ 
        vorne_halb();
        lr = 3;
      }
      else{
        hinten_halb();
        lr = 4;
      }

      if(differenz.x > 0){
        rechts();
        rechts();
      }
      else{
        links();
        links();
      }      
    }

    if(lr == 1) links_halb();
    if(lr == 2) rechts_halb();
    if(lr == 3) vorne_halb();
    if(lr == 4) hinten_halb();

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
// names:  King Queen Rook Bishop Knight Pawn Farben: Black White; schwarz kommt links
POSITION death(POSITION start,POSITION deatfigur, std::string color, std::string name){  /// schreibe ein 2 arrys wo besetzte stellen angezeigt werden und dann fahre die figur dort hin und speichere die figur wie im vector
  POSITION muell;
  std::vector<std::string> Parklinks(16, "n");
  std::vector<std::string> Parkrechts(16, "n");

  Serial.printf("Figur tot ist %s und heißt %s", color, name);

  int index_parkplatz = 0;
  if (color == "Black"){
    int found = 0;
    int count = 0;
    while (Parklinks[2*deatfigur.y+found] != "n"){
      if(count % 2 == 0){
        found = (abs(found) + 1) * -1;
      }
      else{
        found = abs(found);
      }
    }

    Serial.printf("ℹ️ Figur kommt nach links an Parkplatztnurmmer (vector) %d! (found = %d) (nächster freier Parkplatzt = %d)", 2*deatfigur.y+found, found, ((2*deatfigur.y+found)+1)/2);
    muell = {0, ((2*deatfigur.y+found)+1)/2};
    Parklinks[2*deatfigur.y+found] = name;
    index_parkplatz = 2*deatfigur.y+found;
  }
  else{
    int found = 0;
    int count = 0;
    while (Parklinks[2*deatfigur.y+found] != "n"){
      if(count % 2 == 0){
        found = (abs(found) + 1) * -1;
      }
      else{
        found = abs(found);
      }
    }

    Serial.printf("ℹ️ Figur kommt nach rechts an Parkplatzt nurmmer %d! (found = %d) (nächster freier Parkplatzt = %d)\n", 2*deatfigur.y+found, found, ((2*deatfigur.y+found)+1)/2);
    muell = {7, ((2*deatfigur.y+found)+1)/2};
    Parkrechts[2*deatfigur.y+found] = name;
    index_parkplatz = 2*deatfigur.y+found;
  }
  
  Serial.printf("⚠️ Töte Figur...\nℹ️  Tote Figur Position = (%d/%d) Müll Position = (%d/%d)\n", deatfigur.x, deatfigur.y, muell.x, muell.y);
  rechne_weg(start, deatfigur);
  Serial.printf("ℹ️ Bringe zum Friedhof\n");

  if(color == "Black"){
    if(index_parkplatz % 2 == 0){
      electromotor(true);
      vorne_halb();
      rechne_weg(deatfigur, muell);
      links_halb();
      hinten_virtel();
      electromotor(false);

      hinten_virtel();
      rechts_halb();
    }
    else{
      electromotor(true);
      hinten_halb();
      rechne_weg(deatfigur, muell);
      links_halb();
      vorne_virtel();
      electromotor(false);

      vorne_virtel();
      rechts_halb();
    }
  }
  else{
    if(index_parkplatz % 2 == 0){
      electromotor(true);
      vorne_halb();
      rechne_weg(deatfigur, muell);
      rechts_halb();
      hinten_virtel();
      electromotor(false);

      hinten_virtel();
      links_halb();
    }
    else{
      electromotor(true);
      hinten_halb();
      rechne_weg(deatfigur, muell);
      rechts_halb();
      vorne_virtel();
      electromotor(false);

      vorne_virtel();
      links_halb();
    }
  }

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


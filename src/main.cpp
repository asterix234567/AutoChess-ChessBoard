#include <stdio.h>
#include <iostream>
#include <vector>
#include <Arduino.h>
#include <string>
#include "schach.h"
#include "2d.h"
#include "espnow.h"
#include <esp_now.h>
#include <WiFi.h>

//schau dir vorne hinten an die scheinen unterschiedlich viele stepps zu haben und diagonal funktuniert noch nicht richtig

using namespace std;

ChessBoard board;
POSITION nowposition = {.x = 0, .y = 8};
POSITION position_figur;
POSITION goaldestination_figur;

esp_now_peer_info_t peerInfo;

void setup() {

  // Prepare pins
  pinMode(EN_PIN_S1, OUTPUT);
  pinMode(STEP_PIN_S1, OUTPUT);
  pinMode(DIR_PIN_S1, OUTPUT);
  digitalWrite(EN_PIN_S1, LOW);   // Disable driver in hardware  //enable
  digitalWrite(DIR_PIN_S1, LOW);  // Set direction forward

  // Prepare pins
  pinMode(EN_PIN_S2, OUTPUT);
  pinMode(STEP_PIN_S2, OUTPUT);
  pinMode(DIR_PIN_S2, OUTPUT);
  digitalWrite(EN_PIN_S2, LOW);   // Disable driver in hardware  //enable
  digitalWrite(DIR_PIN_S2, LOW);  // Set direction forward
       
  Serial2.begin(115200, SERIAL_8N1);        // Start hardware serial 1
  Serial1.begin(115200, SERIAL_8N1, RX_PIN, TX_PIN);        // Start hardware serial 2
  Serial.begin(115200);
  Serial.printf("✅ Pins und Schnittstellen Konfiguriert\n");

  TMC2208Stepper driver1 = TMC2208Stepper(&Serial2);  // Create driver and use
  TMC2208Stepper driver2 = TMC2208Stepper(&Serial1);  // Create driver and use
  driver1.push();                // Reset registers
  driver2.push();                // Reset registers
  Serial.printf("✅ Stepper driver initaliziert\n");

  driver1.pdn_disable(false);     // Use PDN/UART pin for communication // hab ich verämndert
  driver1.I_scale_analog(false); // Use internal voltage reference
  driver1.rms_current(600);      // Set driver current 800mA
  driver1.toff(5);               // Enable driver in software
  driver1.microsteps(16);          // Set microsteps to 1/16th
  driver1.en_spreadCycle(false); // StealthChop aktivieren
  driver1.pwm_autoscale(true);   // wichtig für StealthChop2

  uint32_t data1 = driver1.DRV_STATUS();

  digitalWrite(RX_PIN, HIGH);

  if(data1 != 0x00) Serial.printf("✅ Driver 1 Richtig Initalisiert\n");
  else Serial.printf("‼️ Driver 1 nicht richtig initalisiert\n");
  Serial.printf("ℹ️  Register = %x\n", data1);

  driver2.pdn_disable(false);     // Use PDN/UART pin for communication // hab ich verämndert
  driver2.I_scale_analog(false); // Use internal voltage reference
  driver2.rms_current(600);      // Set driver current 800mA
  driver2.toff(5);               // Enable driver in software
  driver2.microsteps(16);          // Set microsteps to 1/16th
  
  driver2.en_spreadCycle(false); // StealthChop aktivieren
  driver2.pwm_autoscale(true);   // wichtig für StealthChop2

  uint32_t data2 = driver2.DRV_STATUS();

  digitalWrite(RX_PIN, HIGH);

  if(data1 != 0x00) Serial.printf("✅ Driver 1 Richtig Initalisiert\n");
  else Serial.printf("‼️ Driver 1 nicht richtig initalisiert\n");
  Serial.printf("ℹ️  Register = %x\n", data1);

  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  // Init ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("‼️ Error initializing ESP-NOW\n");
    return;
  }

  // Once ESPNow is successfully Init, we will register for Send CB to
  // get the status of Trasnmitted packet
  esp_now_register_send_cb(esp_now_send_cb_t(OnDataSent));
  
  // Register peer
  memcpy(peerInfo.peer_addr, MAC_ADDRESS, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;
  
  // Add peer        
  if (esp_now_add_peer(&peerInfo) != ESP_OK){
    Serial.println("‼️ Failed to add peer\n");
    return;
  }

  Serial.println("✅ EspNow configuriert und connection aufgebaut\n");
  //test();
  board.initializeBoard();
  board.printBoard();
  //  test(); // test in alle richtung digonal und gerade bewegungen

  
  kalibrieren(); // Start bei stelle x = 8 y = 0

  Serial.println("✅✅setup abgeschlossen\n\n");
}

POSITION string_to_position(string input){
    POSITION output = {.x = 161, .y = 161};

    if (input.length() < 2) {
        Serial.printf("‼️ ungueltige Eingabe (Zu lange: %s)\n", input);
        return output;
    }

    if(input[0] == 'a') output.x = 0;
    if(input[0] == 'b') output.x = 1;
    if(input[0] == 'c') output.x = 2;
    if(input[0] == 'd') output.x = 3;
    if(input[0] == 'e') output.x = 4;
    if(input[0] == 'f') output.x = 5;
    if(input[0] == 'g') output.x = 6;
    if(input[0] == 'h') output.x = 7;

    if(input[1] == '1') output.y = 1;
    if(input[1] == '2') output.y = 2;
    if(input[1] == '3') output.y = 3;
    if(input[1] == '4') output.y = 4;
    if(input[1] == '5') output.y = 5;
    if(input[1] == '6') output.y = 6;
    if(input[1] == '7') output.y = 7;
    if(input[1] == '8') output.y = 8;

    if(output.x == 161 || output.y == 161){
        Serial.printf("‼️ ungueltige Eingabe (zu kurz oder nicht richtig verarbeitet)\n");
        return output;
    }

    Serial.printf("ℹ️ String verarbeitet zu (%d/%d)\n", output.x, output.y);

    return output;
}

typedef struct{
    string start;
    string end;
} STRING_POSITION;

STRING_POSITION get_chess_input(){
    String start_string_arduino = "";
    String end_string_arduino = "";

    Serial.print("Enter the start position : ");
    while(!Serial.available()){
        delay(1000);
    }
    start_string_arduino = Serial.readStringUntil('\n');
    delay(400);

    Serial.print("\nEnter the end position : ");
    while(!Serial.available()){
        delay(1000);
    }
    end_string_arduino = Serial.readStringUntil('\n');
    Serial.printf("\n");
    
    start_string_arduino.trim();
    end_string_arduino.trim();

    string start_string = start_string_arduino.c_str();
    string end_string = end_string_arduino.c_str();///

    STRING_POSITION strings = {.start = start_string, .end = end_string};
    return strings;
}

POSITION spielzug(POSITION nowposition, POSITION figurposition, POSITION figurgoal){
    Serial.printf("⚠️ Spielzug beginnt...\n");

    rechne_weg(nowposition, figurposition);

    electromotor(true);
    rechne_weg(figurposition, figurgoal);
    electromotor(false);

    return figurgoal;
}

void loop(){
    STRING_POSITION string_position = get_chess_input();

    while(string_position.start[0] < 'a' || string_position.start[0] > 'h' || string_position.start[1] < '1' || string_position.start[1] > '8'){
        string_position = get_chess_input();
    }

    Serial.printf("ℹ️  Nowposition = (%d/%d) (x/y)", nowposition.x, nowposition.y);
    Serial.printf("ℹ️  Gehe von %s zu %s", string_position.start, string_position.end);

    int status = board.movePiece(string_position.start, string_position.end);
    vector<vector<figur>> schachbrett = board.build_register(board.getBoard());
    board.printBoard();
    SPIELZUG_STATUS spielzug_status = {.schachbrett = schachbrett, .spielzug_rueckmeldung = status};

    position_figur = string_to_position(string_position.start);
    goaldestination_figur = string_to_position(string_position.end);

    //0=valid move 1=KÖNIG WÜRDE HIER STERBEN 2=BEWEGUNG IST NICHT MÖGLICH  3=könig ist schach  4=valid move and piece at end destination died
    // 5=könig im schach und piece at end destination died
    if(spielzug_status.spielzug_rueckmeldung == 0){
        Serial.printf("\n➡️  Funktunierender Zug\n");

        nowposition = spielzug(nowposition, position_figur, goaldestination_figur);
    }
    else if(spielzug_status.spielzug_rueckmeldung == 1){
        Serial.print("\n‼️  nicht möglich König würde sterben\n");
    }
    else if(spielzug_status.spielzug_rueckmeldung == 2){
        Serial.print("\n‼️  Spielzug ungültig\n");
    }
    else if(spielzug_status.spielzug_rueckmeldung == 3){
        Serial.printf("\n➡️  Funktunierender Zug und König im Schach\n");
        
        nowposition = spielzug(nowposition, position_figur, goaldestination_figur);
    }
    else if(spielzug_status.spielzug_rueckmeldung == 4){
        Serial.printf("\n➡️  Funktunierender Zug und Figur getötet\n");

        string color = spielzug_status.schachbrett[position_figur.y-1][position_figur.x].color;
        string name = spielzug_status.schachbrett[position_figur.y-1][position_figur.x].name;

        nowposition = death(nowposition, goaldestination_figur, color, name);
        nowposition = spielzug(nowposition, position_figur, goaldestination_figur);
    }
    else if(spielzug_status.spielzug_rueckmeldung == 5){
        Serial.printf("\n➡️  Funktunierender Zug, König im Schach und Figur getötet\n");

        string color = spielzug_status.schachbrett[position_figur.y-1][position_figur.x].color;
        string name = spielzug_status.schachbrett[position_figur.y-1][position_figur.x].name;

        nowposition = death(nowposition, goaldestination_figur, color, name);
        nowposition = spielzug(nowposition, position_figur, goaldestination_figur);
    }

}

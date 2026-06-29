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

using namespace std;

ChessBoard board;
POSITION nowposition = {.x = 0, .y = 8};
POSITION position_figur;
POSITION goaldestination_figur;

esp_now_peer_info_t peerInfo;

void setup() {
  // Stepper 1 Pins
  pinMode(EN_PIN_S1, OUTPUT);
  pinMode(STEP_PIN_S1, OUTPUT);
  pinMode(DIR_PIN_S1, OUTPUT);
  digitalWrite(EN_PIN_S1, LOW);   // Driver aktivieren (LOW = aktiv bei TMC2208)
  digitalWrite(DIR_PIN_S1, LOW);

  // Stepper 2 Pins
  pinMode(EN_PIN_S2, OUTPUT);
  pinMode(STEP_PIN_S2, OUTPUT);
  pinMode(DIR_PIN_S2, OUTPUT);
  digitalWrite(EN_PIN_S2, LOW);   // Driver aktivieren (LOW = aktiv bei TMC2208)
  digitalWrite(DIR_PIN_S2, LOW);

  // ==========================================
  // NEU: Sensor-Pins für Kalibrierung initialisieren
  // ==========================================
  pinMode(PIN_SENSORX, INPUT_PULLUP);
  pinMode(PIN_SENSORY, INPUT_PULLUP);

  Serial.begin(115200);
  Serial.printf("✅ Pins und Schnittstellen Konfiguriert\n");
  Serial.printf("✅ Stepper Driver im STEP/DIR Standalone-Modus (kein UART)\n");

  kalibrieren();

  Serial.printf("Kalibrieren erfolgreich");

  // Hiernach folgt dein restlicher Setup-Code (WiFi, ESP-NOW etc.)...
}

POSITION string_to_position(string input){
    POSITION output = {.x = 161, .y = 161};

    if (input.length() < 2) {
        Serial.printf("‼️ ungueltige Eingabe (Zu kurz: %s)\n", input.c_str());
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
    string end_string = end_string_arduino.c_str();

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

    Serial.printf("ℹ️  Nowposition = (%d/%d) (x/y)\n", nowposition.x, nowposition.y);
    Serial.printf("ℹ️  Gehe von %s zu %s\n", string_position.start.c_str(), string_position.end.c_str());

    int status = board.movePiece(string_position.start, string_position.end);
    vector<vector<figur>> schachbrett = board.build_register(board.getBoard());
    board.printBoard();
    SPIELZUG_STATUS spielzug_status = {.schachbrett = schachbrett, .spielzug_rueckmeldung = status};

    position_figur = string_to_position(string_position.start);
    goaldestination_figur = string_to_position(string_position.end);

    // 0=valid move  1=KÖNIG WÜRDE HIER STERBEN  2=BEWEGUNG IST NICHT MÖGLICH
    // 3=könig ist schach  4=valid move and piece at end destination died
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
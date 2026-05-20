// Include Libraries
#include <esp_now.h>
#include <WiFi.h>
#include "espnow.h"

void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.printf("Last Packet Send Status:\t");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "✅ Delivery Success" : "‼️ Delivery Fail");
}

int senddata(uint8_t* mydata){
  // Send message via ESP-NOW
  esp_err_t result = esp_now_send(MAC_ADDRESS, mydata, sizeof(mydata));
   
  if (result == ESP_OK) {
    Serial.println("✅ Sent with success");
    return 0;
  }
  else {
    Serial.println("‼️ Error sending the data");
    return 1;
  }
}
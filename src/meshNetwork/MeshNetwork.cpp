#include "MeshNetwork.h"
#include <WiFi.h>
#include "esp32-hal-log.h"
#include "../DeviceModel.h"
#include <esp_now.h>
#include <esp_wifi.h>
#include "../ledStrip/LedStrip.h"


#ifndef MESH_NETWORK_SIZE_DEVICES_N
#define MESH_NETWORK_SIZE_DEVICES_N 3
#endif

#ifndef TEST_MSG_FROM_A_CONTROLLER
#define TEST_MSG_FROM_A_CONTROLLER "Hi from a controller :) !"
#endif

#ifndef TEST_MSG_FROM_A_NODE
#define TEST_MSG_FROM_A_NODE "Hi from a node :)  !"
#endif

static const uint8_t devicesMacAddress[MESH_NETWORK_SIZE_DEVICES_N][FEQ_DEVICE_MAC_LENGTH] = {

    {0x34, 0x85, 0x18, 0x6d, 0x37, 0xb0}, 
    {0x34, 0x85, 0x18, 0x99, 0xfd, 0x88},
    {0x34, 0x85, 0x18, 0x97, 0x57, 0x9c}, 
    
};

extern LedPatternAttributes ledPatternStrip;

MeshNetwork::MeshNetwork(void){

#if DEVICE_MODE_OPERATION == DEVICE_MODE_CONTROLLER
    log_i("Mesh network instantiated as Controller.");
#else
    log_i("Mesh network instantiated as Node.");
#endif

}

static void meshNetworkTask(void *pvParameters) {


    while(true){

        vTaskDelay(pdMS_TO_TICKS(1000));

#if DEVICE_MODE_OPERATION == DEVICE_MODE_CONTROLLER
        esp_err_t result = esp_now_send(devicesMacAddress[2], 
                                        (uint8_t *) &TEST_MSG_FROM_A_CONTROLLER, 
                                        sizeof(TEST_MSG_FROM_A_CONTROLLER));
        if (result == ESP_OK) {
            log_i("Sending confirmed");
        }
        else {
            log_e("Sending error %d",result);
        }
        ledPatternStrip.state = true;
        ledPatternStrip.patternActive = 1;    
#else 
        // esp_err_t result = esp_now_send(devicesMacAddress[0], 
        //                                 (uint8_t *) &TEST_MSG_FROM_A_NODE, 
        //                                 sizeof(TEST_MSG_FROM_A_NODE));
        // if (result == ESP_OK) {
        //     log_i("Sending confirmed");
        // }
        // else {
        //     log_e("Sending error %d",result);
        // }
#endif
    }
}

static void receiveCallback(const uint8_t *macAddr, const uint8_t *data, int dataLen){
   
    log_w("Data received , Length: %d",dataLen);
    log_buf_w(data,dataLen);
    ledPatternStrip.state = true;
    ledPatternStrip.patternActive = 2;    

}

static void sentCallback(const uint8_t *macAddr, esp_now_send_status_t status){

    log_i("Packet: %s",status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");

}

esp_now_peer_info_t peerInfo;

void MeshNetwork::addPeersToList(void){

#if DEVICE_MODE_OPERATION == DEVICE_MODE_CONTROLLER

    WiFi.mode(WIFI_MODE_APSTA);
    peerInfo.channel = ESP_NOW_CHANNEL_TO_USE;
    peerInfo.encrypt = false;
    peerInfo.ifidx = WIFI_IF_AP;

    memcpy(peerInfo.peer_addr,
           devicesMacAddress[1], 
           FEQ_DEVICE_MAC_LENGTH);

    if (esp_now_add_peer(&peerInfo) != ESP_OK){
        log_e("Error adding ESP-NOW peer.");
        return;
    }

    memcpy(peerInfo.peer_addr,
           &devicesMacAddress[2][0], 
           FEQ_DEVICE_MAC_LENGTH);

    if (esp_now_add_peer(&peerInfo) != ESP_OK){
        log_e("Error adding ESP-NOW peer.");
        return;
    }

    log_i("ESP-NOW Added %d Peers succesfully.",MESH_NETWORK_SIZE_DEVICES_N-1);
#else

    peerInfo.channel = ESP_NOW_CHANNEL_TO_USE;
    peerInfo.encrypt = false;
    peerInfo.ifidx = WIFI_IF_STA;

    memcpy(peerInfo.peer_addr,
           devicesMacAddress[0], 
           FEQ_DEVICE_MAC_LENGTH);

    if (esp_now_add_peer(&peerInfo) != ESP_OK){
        log_e("Error adding ESP-NOW peer.");
        return;
    }

    log_i("ESP-NOW Added Master to peer list. ");

#endif

    


}

void MeshNetwork::initEspNow(void){

#if DEVICE_MODE_OPERATION == DEVICE_MODE_NODE
       WiFi.mode(WIFI_MODE_STA);
       esp_wifi_set_promiscuous(true);
       esp_wifi_set_channel(ESP_NOW_CHANNEL_TO_USE, WIFI_SECOND_CHAN_NONE);
       esp_wifi_set_promiscuous(false);
       esp_err_t errCode = ESP_FAIL;
       errCode = esp_wifi_set_protocol(WIFI_IF_STA,WIFI_PROTOCOL_LR);
       if(errCode){
        log_e("Failed setting Wi-FI long range ");
      }
#endif

    if(ESP_OK == esp_now_init()){
        log_i("ESP-NOW Initialized succesfully.");
        esp_now_register_recv_cb(receiveCallback);
        esp_now_register_send_cb(sentCallback);
    }
    else{
        log_e("ESP-NOW Failed initialization.");
        return;
    }
    WiFi.setTxPower(WIFI_POWER_19_5dBm);
    addPeersToList();
}

void MeshNetwork::init(void){

    initEspNow();
    WiFi.macAddress(device->mac);
    log_w("FEQ Device MAC: ");
    log_buf_w(device->mac,FEQ_DEVICE_MAC_LENGTH);
    xTaskCreate(meshNetworkTask, "meshNetworsTask",10000, NULL, 1, NULL);

}

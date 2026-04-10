#include <Arduino.h>
#include <WaterDispenser.h>
#include<WiFi.h>
#include<Constants.h>
WaterDispenser disp(flowRate,pumpPin);

void setup(){
    Serial.begin(115200);
    WiFi.begin(SSID,pass);
    while(WiFi.status()!=WL_CONNECTED){
        Serial.print(".");
        delay(500);
    }
    Serial.println();
    if(WiFi.isConnected()){
        Serial.print("IP: ");
        Serial.println(WiFi.localIP());
    }
    disp.init();
}

void loop(){
    if(Serial.available()){
        String input = Serial.readStringUntil('\n');
        int ml = input.toInt();

        if(ml > 0){
            Serial.print("Dispensing: ");
            Serial.print(ml);
            Serial.println(" ml");

            disp.dispense(ml);
        }
    }
}
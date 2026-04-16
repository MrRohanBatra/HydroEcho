#include <Arduino.h>
#include <WaterDispenser.h>
#include <WiFi.h>
#include <Constants.h>
#include <OledDisplay.h>
#include <WebServer.h>
#include<SinricPro.h>
#include<ESPmDNS.h>
#include<SinricProSwitch.h>
WaterDispenser disp(flowRate, pumpPin);
OledDisplay display;
WebServer server(80);
SinricProSwitch &device = SinricPro["67befdd1c8ff9665569cc54f"];
bool local_running=false;
void onDispenseComplete(){
    device.sendPowerStateEvent(false,"completed dispense");
    Serial.println("Dispensing Complete");
}
void handlecheck(){
    server.send(200,"text/html","connected");
}
void handlestate(){
    if(disp.Running()){
        server.send(200,"text/html","running");
    }
    else{
        server.send(200,"text/html","stopped");
    }
}
void handleDispense(){
    if(server.hasArg("ml")){
        String ml_s=server.arg("ml");
        int ml=ml_s.toInt();
        Serial.printf("Dispensing %d ml\n",ml);
        disp.dispense(ml);
        server.send(200,"text/html","dispensing water");
    }
    else{
        server.send(400,"text/html","ml query not found");
    }
}
bool handlePowerState(const String &deviceId, bool &state){
    if(state){
        disp.dispense(250);
        device.sendPowerStateEvent(true,"turned on");
    }
    return true;
}
void setup()
{
    Serial.begin(115200);
    WiFi.begin(SSID, pass);
    while (WiFi.status() != WL_CONNECTED)
    {
        Serial.print(".");
        delay(500);
    }
    Serial.println();
    if (WiFi.isConnected())
    {
        if(!MDNS.begin("esp32")){
            Serial.println("Error setting up MDNS!");
        }
        display.setWifi(true);
        Serial.print("IP: ");
        Serial.println(WiFi.localIP());

    }
    SinricPro.begin("964a1c01-01b6-4ecf-b76d-bbcc243efb7a", "41f135cb-1954-497c-90dc-d49356b7b239-0ea77ef7-0bfa-4567-abe5-39a5df6de03c");
    device.onPowerState(handlePowerState);
    display.begin();
    display.show(0, "ml");
    disp.setOnComplete(onDispenseComplete);
    disp.init();
    SinricPro.onConnected([](){
        Serial.println("connected to sinric pro");
        display.setAlexa(true);
    });
    SinricPro.onDisconnected([](){
        Serial.println("disconnected to sinric pro");
        display.setAlexa(false);
    });
    server.onNotFound([]()
                      { Serial.println(server.uri()); });
    server.on("/dispenser/dispense", HTTP_POST, handleDispense);
    server.on("/dispenser/state", HTTP_GET, handlestate);
    server.on("/dispenser/check",HTTP_GET,handlecheck);
    server.on("/dispenser/flowrate",HTTP_GET,[](){
        char buf[20];
        snprintf(buf,sizeof(buf),"%.2f",flowRate);
        server.send(200,"text/html",buf);
    });
    server.begin();
    display.setAlexa(true);
}

void loop()
{
    SinricPro.handle();
    server.handleClient();
    if (disp.Running())
    {
        float amount = disp.dispensed();

        if (amount >= 1000.0)
        {
            display.show(amount / 1000.0, "ltr");
        }
        else
        {
            display.show(amount, "ml");
        }
    }
    else
    {
        
        display.show(0, "ml");
        
    }
    if (Serial.available())
    {
        String input = Serial.readStringUntil('\n');
        int ml = input.toInt();
        if (ml > 0)
        {
            Serial.print("Dispensing: ");
            Serial.print(ml);
            Serial.println(" ml");
            
            disp.dispense(ml);
        }
    }
}
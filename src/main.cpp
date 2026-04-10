#include <Arduino.h>
#include <WaterDispenser.h>
#include <WiFi.h>
#include <Constants.h>
#include <OledDisplay.h>
WaterDispenser disp(flowRate, pumpPin);
OledDisplay display;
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
        Serial.print("IP: ");
        Serial.println(WiFi.localIP());
    }
    display.begin();
    display.show(0, "ml");
    disp.init();
}

void loop()
{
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
#include<Arduino.h>
#include<PumpController.h>
#include<freertos/FreeRTOS.h>
#include<freertos/task.h>

class WaterDispenser
{
private:
    float flowRate; //ms per ml
    volatile bool isRunning=false;
    volatile unsigned long startTime;
    volatile unsigned long duration;
    int pumpPin;
    PumpController *pump;
public:
    WaterDispenser(float,int);
    void dispense(int);
    void init();
    void update();
    static void task(void * param);
    ~WaterDispenser();
};




WaterDispenser::WaterDispenser(float flowRate,int pin)
{
    this->pumpPin=pin;
    this->flowRate=flowRate;
    pump=new PumpController(pin);
}

WaterDispenser::~WaterDispenser()
{
}

void WaterDispenser::dispense(int ml){
    if(this->isRunning){
        return;
    }
    this->duration = ml * flowRate;
    this->startTime = millis();

    pump->on();
    this->isRunning = true;
}
void WaterDispenser::init(){
    xTaskCreatePinnedToCore(
        this->task,
        "water_task",
        2048,
        this,1,
        nullptr,
        1
    );
}

void WaterDispenser::update(){
    if(isRunning)
    {
        if(millis() - startTime >= duration)
        {
            pump->off();
            isRunning = false;
        }
    }
    
}
void WaterDispenser::task(void * param){
    WaterDispenser *self=(WaterDispenser *) param;
    while(true)
    {
        self->update();
        vTaskDelay(10 / portTICK_PERIOD_MS);
        delay(1);
    }
}
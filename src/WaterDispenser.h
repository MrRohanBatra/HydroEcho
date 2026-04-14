#include <Arduino.h>
#include <PumpController.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
class WaterDispenser
{
private:
    float flowRate; // ms per ml
    volatile bool isRunning = false;
    volatile unsigned long startTime;
    volatile unsigned long duration;
    int pumpPin;
    PumpController pump;
    volatile float flowed = 0.0;
    typedef void (*DispenseCallback)();
    DispenseCallback onComplete = nullptr;

public:
    WaterDispenser(float, int);
    void dispense(int);
    void init();
    void update();
    bool Running();
    float dispensed();
    static void task(void *param);
    void setOnComplete(DispenseCallback cb);
    ~WaterDispenser();
};

float WaterDispenser::dispensed()
{
    return this->flowed;
}
bool WaterDispenser::Running()
{
    return this->isRunning;
}

WaterDispenser::WaterDispenser(float flowRate, int pin) : pump(pin)
{
    this->pumpPin = pin;
    this->flowRate = flowRate;
}

WaterDispenser::~WaterDispenser()
{
}

void WaterDispenser::dispense(int ml)
{
    if (this->isRunning)
    {
        return;
    }
    this->duration = ml * flowRate;
    this->startTime = millis();
    pump.on();
    this->isRunning = true;
    // show flowed water using display.show(amount,"ml")
}
void WaterDispenser::init()
{
    // display.show(0,"ml");
    xTaskCreatePinnedToCore(
        this->task,
        "water_task",
        2048,
        this, 1,
        nullptr,
        1);
}

void WaterDispenser::update()
{
    if (isRunning)
    {
        unsigned long elapsed = millis() - startTime;
        if (elapsed >= duration)
        {
            pump.off();
            isRunning = false;
            this->flowed = 0;
            if (onComplete != nullptr)
            {
                onComplete();
            }
            // display.show(0,"ml");
        }
        else
        {
            this->flowed = elapsed / flowRate;
            // display.show(flowed,"ml");
        }
    }
}
void WaterDispenser::task(void *param)
{
    WaterDispenser *self = (WaterDispenser *)param;
    while (true)
    {
        self->update();
        vTaskDelay(pdMS_TO_TICKS(50));
        delay(1);
    }
}
void WaterDispenser::setOnComplete(DispenseCallback cb)
{
    this->onComplete = cb;
}
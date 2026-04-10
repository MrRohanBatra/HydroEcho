#include<Arduino.h>



class PumpController
{
private:
    int relay_pin;
    bool state=false;
public:
    PumpController(int);
    void on();
    void off();
    ~PumpController();
};

PumpController::PumpController(int pin)
{
    this->relay_pin=pin;
    pinMode(this->relay_pin,OUTPUT);
}

PumpController::~PumpController()
{
}
void PumpController::on()
{
    digitalWrite(this->relay_pin,HIGH);
}
void PumpController::off()
{
    digitalWrite(this->relay_pin,LOW);
}

#include<Arduino.h>
#include<U8g2lib.h>
#include<Wire.h>

class OledDisplay
{
private:
    U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2;
    char buff[20];
public:
    OledDisplay(/* args */);
    void begin();
    ~OledDisplay();
    void show(float,const char *);
};

OledDisplay::OledDisplay():u8g2(U8G2_R0, U8X8_PIN_NONE)
{
}

OledDisplay::~OledDisplay()
{
    
}

void OledDisplay::show(float amount, const char * unit){
    u8g2.clearBuffer();

    u8g2.setFont(u8g2_font_profont15_tr);
    u8g2.drawStr(104, 38, unit);

    u8g2.setFont(u8g2_font_profont29_tr);

    if(strcmp(unit,"ltr")==0)
        snprintf(buff,sizeof(buff),"%.2f",amount);
    else
        snprintf(buff,sizeof(buff),"%.0f",amount);

    u8g2.drawStr(11,39,buff);
    u8g2.sendBuffer();
}

void OledDisplay::begin(){
    Wire.begin(21,22);
    u8g2.begin();
}
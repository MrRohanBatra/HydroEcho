#include<Arduino.h>
#include<U8g2lib.h>
#include<Wire.h>
static const unsigned char image_wifi_full_bits[] = {0xc0,0x3f,0x00,0xc0,0x3f,0x00,0x3c,0xcf,0x03,0x3c,0xcf,0x03,0xff,0xf0,0x0f,0xff,0xf0,0x0f,0xfc,0xff,0x03,0xfc,0xff,0x03,0xf0,0xff,0x00,0xf0,0xff,0x00,0xc0,0x3f,0x00,0xc0,0x3f,0x00,0x00,0x0f,0x00,0x00,0x0f,0x00,0x00,0x00,0x00,0x00,0x00,0x00};
static const unsigned char image_network_4_bars_bits[] = {0x00,0x70,0x00,0x70,0x00,0x70,0x00,0x70,0x00,0x77,0x00,0x77,0x00,0x77,0x00,0x77,0x70,0x77,0x70,0x77,0x70,0x77,0x70,0x77,0x77,0x77,0x77,0x77,0x77,0x77,0x00,0x00};

static const unsigned char image_microphone_bits[] = {0xc0,0x01,0xe0,0x03,0xa0,0x02,0xe0,0x03,0xa0,0x02,0xe0,0x03,0xa0,0x02,0xe0,0x03,0xe8,0x0b,0xc8,0x09,0x10,0x04,0xe0,0x03,0x80,0x00,0x80,0x00,0xe0,0x03,0x00,0x00};

class OledDisplay
{
private:
    U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2;
    char buff[20];
    bool wifiConnected=false;
    bool alexaConnected=false;
public:
    OledDisplay(/* args */);
    void begin();
    void setWifi(bool);
    void setAlexa(bool);
    ~OledDisplay();
    void show(float,const char *);
    void message(const char *line1, const char *line2="");
};

void OledDisplay::message(const char *line1, const char *line2){
    u8g2.clearBuffer();

    u8g2.setFont(u8g2_font_profont15_tr);

    u8g2.drawStr(0,20,line1);

    if(strlen(line2) > 0){
        u8g2.drawStr(0,40,line2);
    }

    u8g2.sendBuffer();
}
OledDisplay::OledDisplay():u8g2(U8G2_R0, U8X8_PIN_NONE)
{
}

OledDisplay::~OledDisplay()
{
    
}

void OledDisplay::show(float amount, const char * unit){
    u8g2.clearBuffer();

    u8g2.setFont(u8g2_font_profont15_tr);
    u8g2.drawStr(105, 42, unit);

    u8g2.setFont(u8g2_font_profont29_tr);

    if(strcmp(unit,"ltr")==0)
        snprintf(buff,sizeof(buff),"%.2f",amount);
    else
        snprintf(buff,sizeof(buff),"%.0f",amount);

    u8g2.drawStr(11,47,buff);
    if(this->wifiConnected){
        u8g2.drawXBM(0, 0, 15, 16, image_network_4_bars_bits);
        if(this->alexaConnected){
            u8g2.drawXBM(115, 0, 15, 16, image_microphone_bits);
        }
    }
    u8g2.sendBuffer();
}

void OledDisplay::begin(){
    Wire.begin(21,22);
    u8g2.begin();
}
void OledDisplay::setWifi(bool state){
    this->wifiConnected=state;
}
void OledDisplay::setAlexa(bool state){
    this->alexaConnected=state;
}
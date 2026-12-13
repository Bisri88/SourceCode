#define BLYNK_PRINT Serial

/* Fill in information from Blynk Device Info here */
//#define BLYNK_TEMPLATE_ID           "TMPxxxxxx"
//#define BLYNK_TEMPLATE_NAME         "Device"

#define BLYNK_AUTH_TOKEN            "Auth"
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <Adafruit_NeoPixel.h>
#ifdef __AVR__
 #include <avr/power.h> // Required for 16 MHz Adafruit Trinket
#endif
BlynkTimer timer;
// Your WiFi credentials.
// Set password to "" for open networks.
char ssid[] = "SSID";
char pass[] = "Pass";
char ip[] = "IP_Address";

#define PIN 16 //-> Pin number built-in esp32wroom 32e vcc-ground
#define NUMPIXELS 1
Adafruit_NeoPixel pixels(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

int rr,gg,bb, light;
bool chs;

void setup()
{
  // Debug console
  Serial.begin(9600);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass, ip, 8080);
  pixels.begin();
  timer.setInterval(500L, sistem);
}

BLYNK_CONNECTED()
{
  Blynk.syncVirtual(V1);
  Blynk.syncVirtual(V2);
  Blynk.syncVirtual(V3);
}

BLYNK_WRITE(V1)
{
  rr = param[0].asInt();
  gg = param[1].asInt();
  bb = param[2].asInt();
}

BLYNK_WRITE(V2)
{
  light = param.asInt();
}

BLYNK_WRITE(V3)
{
  if(param.asInt()==1)
  {
    chs = true;
  }
  else if(param.asInt()==0)
  {
    chs= false;
  }
}

void sistemLight()
{
  if(chs==true)
  {
    pixels.clear();
    pixels.setPixelColor(0, pixels.Color(rr, gg, bb));
    pixels.setBrightness(light);
    pixels.show();
  }
  else if(chs==false)
  {
    pixels.clear();
    pixels.show();
  }
}

void sistem()
{
  sistemLight();
}

void loop()
{
  Blynk.run();
  timer.run();
}


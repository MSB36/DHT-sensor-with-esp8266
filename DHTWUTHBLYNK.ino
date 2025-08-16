#define BLYNK_TEMPLATE_ID "TMPL30Bb81IbF"
#define BLYNK_TEMPLATE_NAME "DHT BY BYLNK"
#define BLYNK_AUTH_TOKEN "ZfDAbtDiFr-iw-9DG17hasRoyw2R1weo"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include "DHT.h"

char ssid[] = "IQOO";   
char pass[] = "venu1231"; 

#define DHTPIN D4      
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);  
BlynkTimer timer;          

void sendSensor()
{
  float h = dht.readHumidity();    
  float t = dht.readTemperature(); 

  if (isnan(h) || isnan(t)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  Serial.print("Temperature: ");
  Serial.print(t);
  Serial.print(" °C   Humidity: ");
  Serial.print(h);
  Serial.println(" %");

  Blynk.virtualWrite(V0, t); 
  Blynk.virtualWrite(V1, h); 
}

void setup()
{
  Serial.begin(115200);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  dht.begin();
  timer.setInterval(2000L, sendSensor); 
}

void loop()
{
  Blynk.run();
  timer.run();
}

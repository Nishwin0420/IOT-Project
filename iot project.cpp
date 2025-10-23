#include <LiquidCrystal.h>
const int rs =8, en =9, d4 =10, d5 =11, d6 =12, d7 =13;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);
#include <SoftwareSerial.h>
SoftwareSerial mySerial(4,5);
int mot=6;
int mot1=7;
int t,h;
int ms=A0;
int cnt=0;
#include "DHT.h"
#define DHTPIN A1 
#define DHTTYPE DHT11 
DHT dht(DHTPIN, DHTTYPE);
int buz=A5;
void setup() {
lcd.begin (16,2);
lcd.setCursor(4,0);
lcd.print("WELCOME:");
lcd.setCursor(0,1);
lcd.print("SMART AGRICULTURE:");
delay(2000);
lcd.clear();
mySerial.begin(115200);
dht.begin();
pinMode(buz,OUTPUT);
pinMode(ms,INPUT);
//pinMode(ir,INPUT);
pinMode(mot,OUTPUT);
pinMode(mot1,OUTPUT);
 wifi_init();
}
void loop() {
int h = dht.readHumidity();
int t = dht.readTemperature();
int mval=analogRead(ms);
cnt++;
lcd.clear();
lcd.setCursor(0,0);
lcd.print("T:");
lcd.setCursor(2,0);
lcd.print(t);
lcd.setCursor(5,0);
lcd.print("H:");
lcd.setCursor(7,0);
lcd.print(h);
lcd.setCursor(0,1);
lcd.print("M:");
lcd.setCursor(2,1);
lcd.print(mval);
if(mval>400)
{
  digitalWrite(mot,1);
  digitalWrite(mot1,0);
  
}
else
{
  digitalWrite(mot,0);
  digitalWrite(mot1,0);
}
if (cnt>15)
{
 upload_iot(mval,t,h);
 cnt=0; 
}

}
void wifi_init()
 { 
   mySerial.println("AT+RST");
  delay(4000);
  mySerial.println("AT+CWMODE=3");
  delay(4000);
  mySerial.print("AT+CWJAP=");
  mySerial.write('"');
  mySerial.print("project"); // ssid/user name
  mySerial.write('"');
  mySerial.write(',');
  mySerial.write('"'); 
  mySerial.print("12345678"); //password
  mySerial.write('"');
  mySerial.println();
  delay(1000);
 }
void upload_iot(int x, int y,int z) //ldr copied int to - x   and gas copied into -y
{
  
  String cmd = "AT+CIPSTART=\"TCP\",\"";
  cmd += "184.106.153.149"; // api.thingspeak.com
  cmd += "\",80";
  mySerial.println(cmd);
  delay(1500);
 String getStr ="GET /update?api_key=RYCHJK70K9X9UNWK&field1=";
  getStr += String(x);
  getStr +="&field2=";
  getStr += String(y);
  getStr +="&field3=";
  getStr += String(z);
  getStr += "\r\n\r\n";
  cmd = "AT+CIPSEND=";
  cmd += String(getStr.length());
  mySerial.println(cmd);
  delay(1500);
  mySerial.println(getStr);
  delay(1500);
}

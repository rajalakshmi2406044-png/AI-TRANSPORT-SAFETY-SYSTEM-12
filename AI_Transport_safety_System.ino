#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const char* ssid = "Mugundhan's V30e";
const char* password = "mugundhan.2508";

/* Twilio credentials (fill locally) */
String ACCOUNT_SID = "YOUR_ACCOUNT_SID";
String AUTH_TOKEN = "YOUR_AUTH_TOKEN";
String FROM_NUMBER = "+18703966045";
String TO_NUMBER = "+91XXXXXXXXXX";

#define SOS_BUTTON 13
#define LED 2
#define BUZZER 23

LiquidCrystal_I2C lcd(0x27,16,2);

void sendSOS()
{
  if(WiFi.status()==WL_CONNECTED)
  {
    HTTPClient http;

    String url = "https://api.twilio.com/2010-04-01/Accounts/" + ACCOUNT_SID + "/Messages.json";

    http.begin(url);
    http.setAuthorization(ACCOUNT_SID.c_str(), AUTH_TOKEN.c_str());
    http.addHeader("Content-Type","application/x-www-form-urlencoded");

    String body = "From=" + FROM_NUMBER;
    body += "&To=" + TO_NUMBER;
    body += "&Body=SOS ALERT! Passenger pressed emergency button.";

    int httpResponse = http.POST(body);

    Serial.print("SMS Status: ");
    Serial.println(httpResponse);

    http.end();
  }
}

void setup()
{
  Serial.begin(115200);

  pinMode(SOS_BUTTON, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  lcd.init();
  lcd.backlight();

  lcd.print("AI POWERED");
  lcd.setCursor(0,1);
  lcd.print("WOMEN SAFETY");

  Serial.println("Connecting WiFi...");

  WiFi.begin(ssid,password);

  while(WiFi.status()!=WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println("WiFi Connected");
}

void loop()
{
  if(digitalRead(SOS_BUTTON)==LOW)
  {
    Serial.println("SOS BUTTON PRESSED");

    lcd.clear();
    lcd.print("SOS ALERT SENT");

    digitalWrite(LED,HIGH);
    tone(BUZZER,2000);

    sendSOS();

    delay(5000);

    digitalWrite(LED,LOW);
    noTone(BUZZER);
  }
}
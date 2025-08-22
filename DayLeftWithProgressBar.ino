#include "TFT_eSPI.h"
#include <WiFi.h>
#include "time.h"


TFT_eSPI lcd = TFT_eSPI();
TFT_eSprite sprite = TFT_eSprite(&lcd);
TFT_eSprite progressBar = TFT_eSprite(&lcd);

const char* ssid     = "wifiSSD";
const char* password = "psswrd";
const char* api_key = "apikey";
const char* units = "metric";
const double latitude = 20.3899448;
const double longitude = -90.6220837;

const char* ntpServer = "pool.ntp.org";
char* weatherAPI = "https://api.openweathermap.org/data/2.5/weather?lat="+latitude+"&lon="+longitude+"&appid="+api_key+"&units="+units;
const long  gmtOffset_sec = -21600;     
const int   daylightOffset_sec = 3600;   

char timeHour[3];
char timeMin[3];
char timeSec[3];
String IP;


int left=0;
int right=14;

int xt=0;
int yt=0;
double done = 0.0;
bool tickTock = true;
unsigned long previousMillis = 0;
unsigned long interval = 1000;

void setup(void)
{    
  Serial.begin(9600);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("WiFi connected.");
  IP=WiFi.localIP().toString();
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);


  pinMode(left,INPUT_PULLUP);
  pinMode(right,INPUT_PULLUP);
  lcd.init();
  lcd.setRotation(1);
  sprite.createSprite(320, 170);
  progressBar.createSprite(320, 170);
  sprite.setTextColor(TFT_WHITE);
  sprite.setTextDatum(MC_DATUM);
  sprite.setTextSize(2);
}

void loop()
{
  if(digitalRead(left)==0)
    xt--;
  if(digitalRead(right)==0)
    xt++;

  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis > interval) {
    previousMillis = currentMillis;
    getLocalTime();
    drawFace();
  }
}


void drawFace(){
  sprite.fillSprite(TFT_BLACK);
  if(done <= 0.5){
    progressBar.fillSprite(TFT_GREEN);
  }
  else if(done > 0.5 && done <= 0.7){
    progressBar.fillSprite(TFT_YELLOW);
  }
  else{
    progressBar.fillSprite(TFT_RED);
  }

  progressBar.fillRect(0,0, round(lcd.width() * done), lcd.height(), TFT_BLACK);  
  progressBar.pushToSprite(&sprite, 0,0);
  char separator = tickTock ? ':' : ' ';
  tickTock = !tickTock;
  sprite.drawString(String(timeHour)+separator+String(timeMin),100,50, 7);
  sprite.pushSprite(lcd.width()/2,lcd.height()/2);
}


void getLocalTime()
{
  struct tm timeinfo;
  
  if(!getLocalTime(&timeinfo)){
    return;
  }
  
  strftime(timeHour,3, "%H", &timeinfo);
  strftime(timeMin,3, "%M", &timeinfo);
  strftime(timeSec,3, "%S", &timeinfo);

  double totalSeconds = 86400.00;
  int hoursInSecondsLeft = (24 - atoi(timeHour)) * 60 * 60;
  int minutesInSecondsLeft = (60 - atoi(timeMin)) * 60;
  int secondsLeft = 60 - atoi(timeSec);
  int totalSecondsLeft = hoursInSecondsLeft + minutesInSecondsLeft + secondsLeft;
  
  done = (totalSeconds - totalSecondsLeft) / totalSeconds;
}
  

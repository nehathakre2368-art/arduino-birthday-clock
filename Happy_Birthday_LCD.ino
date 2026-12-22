#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);  // try 0x3F if blank

int leds[] = {6,7,8,9,10};
const int buz = 13;

long startSec = 23L*3600 + 59*60 + 50;  // set to real time
unsigned long t0;
bool done = false;

int mel[] = {262,262,294,262,349,330};
int dur[] = {300,200,500,500,500,900};

void setup() {
  lcd.init();
  lcd.backlight();
  for (int i=0;i<5;i++) pinMode(leds[i],OUTPUT);
  t0 = millis();
}

void celebrate() {
  lcd.clear();
  lcd.print("Happy Birthday!");
  for (int n=0;n<6;n++) {
    for (int i=0;i<5;i++) digitalWrite(leds[i], i==n%5);
    tone(buz, mel[n], dur[n]);
    delay(dur[n]+100);
  }
  for (int i=0;i<5;i++) digitalWrite(leds[i],HIGH);
}

void loop() {
  long now = (startSec + (millis()-t0)/1000) % 86400L;
  if (now == 0 && !done) { done = true; celebrate(); }
  if (!done) {
    lcd.setCursor(0,0); lcd.print("-- Timer --");
    lcd.setCursor(0,1);
    char b[9];
    sprintf(b,"%02ld:%02ld:%02ld", now/3600, (now/60)%60, now%60);
    lcd.print(b);
  }
}
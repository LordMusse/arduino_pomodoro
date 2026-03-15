#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 32 // OLED display height, in pixels

#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

int time = 0;
int timer_active = 0;
int work = 1;
int beepSignal = 1;
int rest_time = 0;
int work_time = 0;
int max_work_time = 7200; //2 hours
int min_work_time = 0; //0 minutes
// this is a waste to not be done by the pre processor xD
int range = max_work_time - min_work_time;
int reading_range = 1024;
int range_factor = range / reading_range;

void readKnob() {
  int reading = analogRead(A0) + 1; // + 1 to make multiplication work in range 1 - 1024
  work_time = min_work_time + (reading * range_factor);
  rest_time = work_time / 5;
}

void beep(void){
  if (beepSignal) {
    tone(9, 1000);
    beepSignal = 0;
  } else {
    noTone(9);
  }
}

void toggleTimer(void){
  beepSignal = 1;
  if (timer_active) {
    timer_active = 0;
    time = 0;
  } else {
    timer_active = 1;
  }
}

void toggleWork(void){
  
}

void displayTime(void) {
  int minutes = time / 60;
  int seconds = time % 60;
  int work_minutes = work_time / 60;
  int rest_minutes = rest_time / 60;

  display.clearDisplay();

  display.setTextSize(1);             
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);            
  display.println("time");

  display.setCursor(60,0);
  if (work) {
    display.setTextColor(SSD1306_BLACK, SSD1306_WHITE); //invert color
  }
  display.println("work");
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(100,0);
  if (!work) {
    display.setTextColor(SSD1306_BLACK, SSD1306_WHITE); //invert color
  }
  display.println("rest");
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(70,10);
  display.print(work_minutes);

  display.setCursor(110,10);
  display.print(rest_minutes);

  display.setCursor(0,10);
  display.print(minutes);

  display.setCursor(10,10);
  display.println(":");

  display.setCursor(20,10);
  display.print(seconds);

  display.setCursor(0,20);
  if (timer_active) {
    display.println("timer is active");
  } else {
    display.println("timer is inactive");
  }

  display.display();
}

void setup() {
  Serial.begin(9600);
  
  pinMode(2, INPUT);

  pinMode(9, OUTPUT);

  attachInterrupt(digitalPinToInterrupt(2), toggleTimer, FALLING);

  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); 
  }
}

int ticker = 0;

void loop() {
  readKnob();
  displayTime();
  if (work && (time >= work_time)) {
      beepSignal = 1;
      work = 0;
      time = 0;
  } else if (!work && (time >= rest_time)) {
      beepSignal = 1;
      work = 1;
      time = 0;
  }
  beep();
  delay(200);
  if (timer_active & (ticker >= 4)) {
    time = time + 1;
    ticker = 0;
  }
  ticker = ticker + 1;
}

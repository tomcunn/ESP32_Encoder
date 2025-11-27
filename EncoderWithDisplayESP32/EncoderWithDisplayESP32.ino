#include <TFT_eSPI.h>
#include <SPI.h>
#include <ESP32Encoder.h>

#define TFT1_CS 22  // Chip Select pin for the first display
#define ENCODER_CHANNEL_A 5
#define ENCODER_CHANNEL_B 19


ESP32Encoder encoder;

TFT_eSPI tft = TFT_eSPI(); // First display
TFT_eSprite spr = TFT_eSprite(&tft); // Sprite for double buffering


void setup() 
{
  Serial.begin(115200);
  Serial.println("This might work");

  spr.setColorDepth(8);
  spr.createSprite(240, 240);

  encoder.attachHalfQuad(ENCODER_CHANNEL_A, ENCODER_CHANNEL_B);
  encoder.setCount(0);
  
  // Initialize the first TFT display
  pinMode(TFT1_CS, OUTPUT);


  digitalWrite(TFT1_CS, LOW); 
  
  tft.init();
  tft.setRotation(2); // Rotate 180 degrees (0=0°, 1=90°, 2=180°, 3=270°)
  tft.fillScreen(TFT_BLUE);// Clear the screen

  digitalWrite(TFT1_CS, HIGH);

 
}

void loop() 
{
   static int count = 0;
   count = encoder.getCount();

   spr.setTextDatum(MC_DATUM);
   spr.fillSprite(TFT_GREEN);
   // Draw on sprite (off-screen buffer)
   spr.fillCircle(120, 120, 120, TFT_WHITE); 
   spr.fillCircle(120, 120, 100, TFT_BLUE);
   spr.setTextColor(TFT_WHITE, TFT_BLUE);
   spr.setTextSize(4); // Increase text size (1-7, where 4 is 4x larger)
   spr.drawString(String(count), 120, 120);
   
   // Push the complete sprite to display in one operation
   digitalWrite(TFT1_CS, LOW); // Select the first display
   

   spr.pushSprite(0, 0);
   
   digitalWrite(TFT1_CS, HIGH); // Deselect the first display

   delay(50);
}


#include <Wire.h> // Bibliotheek voor I2C-communicatie 
#include <Adafruit_SSD1306.h> // Bibliotheek voor de OLED-display 
#include <Adafruit_GFX.h> // Bibliotheek voor grafische functies op de OLED-display 
  
// alle pinnen van de esp32 
const int mosfetPin1 = 13;   // Pin voor de eerste mosfet 
const int mosfetPin2 = 14;   // Pin voor de tweede mosfet 
const int buttonPin1 = 33;   // Pin voor de eerste knop (test knop mosfet 1) 
const int buttonPin2 = 27;   // Pin voor de tweede knop (test knop mosfet 2) 
const int buttonPin3 = 26;   // Pin voor de derde knop 
const int buttonPin4 = 25;   // Pin voor de vierde knop 
const int digitalout1 = 32;  // Pin voor de eerste digitale uitvoer 
const int digitalout2 = 17;  // Pin voor de tweede digitale uitvoer 
const int digitalin1 = 16;   // Pin voor de eerste digitale ingang  
const int digitalin2 = 20;    // Pin voor de tweede digitale ingang 
const int analogin3 = 0;    // Pin voor de derde analoge ingang 
const int analogin2 = 4;    // Pin voor de tweede analoge ingang  
const int analogin1 = 15;    // Pin voor de eerste analoge ingang  
const int sdaPin = 21;       // Pin voor SDA voor de OLED-display 
const int sclPin = 22;       // Pin voor SCL voor de OLED-display

// Oled start scherm 
#define SCREEN_WIDTH 128 // OLED-display breedte in pixels 
#define SCREEN_HEIGHT 64 // OLED-display hoogte in pixels 
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1); // Initialiseer de OLED-display 

void setup() 
{ 
  Serial.begin(9600); // Start seriële communicatie 
  
  // Stelt de mosfet pinnen in als uitvoer 
  pinMode(mosfetPin1, OUTPUT); 
  pinMode(mosfetPin2, OUTPUT); 
  
  // Stelt de knop pinnen in als invoer met pull-up weerstanden 
  pinMode(buttonPin1, INPUT_PULLUP); 
  pinMode(buttonPin2, INPUT_PULLUP); 
  pinMode(buttonPin3, INPUT_PULLUP); 
  pinMode(buttonPin4, INPUT_PULLUP); 
  
  // Stelt digital pins in als uitvoer en invoer 
  pinMode(digitalout1, OUTPUT); 
  pinMode(digitalout2, OUTPUT); 
  pinMode(digitalin1, INPUT); 
  pinMode(digitalin2, INPUT); 
  
   // Stelt analog pins in als invoer 
  pinMode(analogin3, INPUT); 
  pinMode(analogin2, INPUT); 
  pinMode(analogin1, INPUT); 
  Wire.begin(sdaPin, sclPin); // Start I2C-communicatie 
} 

void loop()  
{  
  // Lees de waarde van de knoppen 
  bool buttonState1 = digitalRead(buttonPin1);  
  bool buttonState2 = digitalRead(buttonPin2); 
  bool buttonState3 = digitalRead(buttonPin3); 
  bool buttonState4 = digitalRead(buttonPin4); 
  
  // Lees de waarde van de digitale ingangen 
  bool digitalInState1 = digitalRead(digitalin1);  
  bool digitalInState2 = digitalRead(digitalin2); 
  
  // Lees de waarde van de analoge ingangen  
  int analogInValue1 = analogRead(analogin1); 
  int analogInValue2 = analogRead(analogin2); 
  int analogInValue3 = analogRead(analogin3); 
  
  // Map de analoge waarde naar % 
  int analogInValue1Mapped = map(analogInValue1, 0, 4095, 0, 100);  
  int analogInValue2Mapped = map(analogInValue2, 0, 4095, 0, 100); 
  int analogInValue3Mapped = map(analogInValue3, 0, 4095, 0, 100); 
  
  // Maakt lcd leeg en stel de text groote en kleur in 
  display.clearDisplay(); // Wis het scherm 
  display.setTextSize(1); // Stel de tekstgrootte in 
  display.setTextColor(SSD1306_WHITE); // Stel de tekstkleur in 
  
  // Lcd laat waarde van analog 1 in % zien 
  display.setCursor(0, 0); 
  display.print("Analog 1: "); 
  display.print(analogInValue1Mapped); 
  display.println("%"); 
  
  // Lcd laat waarde van analog 2 in % zien 
  display.setCursor(0, 20); 
  display.print("Analog 2: "); 
  display.print(analogInValue2Mapped); 
  display.println("%"); 
  
  // Lcd laat waarde van analog 3 in % zien 
  display.setCursor(0, 40); 
  display.print("Analog 3: "); 
  display.print(analogInValue3Mapped); 
  display.println("%"); 
  
  // Update het scherm met wat hij moet laten zien 
  display.display(); 
  
  // Besturing mosfet 1 
  if (buttonState1 == false)  
  { 
    digitalWrite(mosfetPin1, HIGH);  
  }  
  else if (analogInValue1Mapped > 50 && analogInValue1Mapped <99)  
  { 
    // Cyclus van 10 seconden (10.000 ms), waarvan de eerste 5 seconden aan 
    if ((millis() % 10000) < 5000)  
    { 
      digitalWrite(mosfetPin1, HIGH); 
    } else  
    { 
      digitalWrite(mosfetPin1, LOW); 
    } 
  }  
  
  // Besturing mosfet 2 
  if (buttonState2 == false)  
  { 
    digitalWrite(mosfetPin2, HIGH); 
  }  
  else if (analogInValue2Mapped > 50 && analogInValue2Mapped <99 && digitalInState1 == true)  
  { 
    if ((millis() % 15000) < 5000)  
    { 
      digitalWrite(mosfetPin2, HIGH);  
    }  
    else  
    { 
      digitalWrite(mosfetPin2, LOW); 
    } 
  } 
} 

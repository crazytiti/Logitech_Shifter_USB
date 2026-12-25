
//Logitech Driving Force Shifter + Pedals + button box USB Adapter 
//By crazytiti 2026
//Based on Armandoiglesias 2018
//Based on Jason Duncan functionreturnfunction Project
//Video tutorial https://www.youtube.com/watch?v=dLpWEu8kCec
//Use Arduino Pro Micro
//Install Joystick Library 
//Attribution-NonCommercial-NoDerivatives 4.0 International

/* Pour avoir un PID et une ID différente :
 * %LOCALAPPDATA%\Arduino15\packages\arduino\hardware\avr\<version>\boards.txt
 * Faire une nouvelle section micro et modifier ces lignes
 *  micro_shifter.name=Arduino Micro Shifter
 *  micro_shifter.build.pid=0x8038
 *  micro_shifter.build.usb_product="Arduino Shifter"
 */

#include <Joystick.h>

// Create the Joystick
//Joystick_ Joystick;
// 8 boutons pour les vitesses + 4 axes X(not used) Y (gaz) Z(clutch) Rx(brake)
Joystick_ Joystick(0x03, JOYSTICK_TYPE_JOYSTICK,  15, 0,  true, true, true, true, false, false, false, false, true, false, false);


// H-shifter mode analog axis thresholds
#define HS_XAXIS_12        350 //400
#define HS_XAXIS_56        600 //500
#define HS_YAXIS_135       800
#define HS_YAXIS_246       300

// Digital inputs definitions
#define DI_REVERSE         1
#define DI_MODE            3
#define DI_RED_CENTERRIGHT 4
#define DI_RED_CENTERLEFT  5
#define DI_RED_RIGHT       6
#define DI_RED_LEFT        7
#define DI_BLACK_TOP       8
#define DI_BLACK_RIGHT     9
#define DI_BLACK_LEFT      10
#define DI_BLACK_BOTTOM    11
#define DI_DPAD_RIGHT      12
#define DI_DPAD_LEFT       13
#define DI_DPAD_BOTTOM     14
#define DI_DPAD_TOP        15

// Shifter state
#define NO_SHIFT           0

int shift=NO_SHIFT;
int b[16];
int gear=0;                          // Default value is neutral

void setup() {
   // G29 shifter analog inputs configuration 
  pinMode(A0, INPUT);   // shifter X axis
  pinMode(A1, INPUT);   // shifter Y axis
  pinMode(2, INPUT);    //reverse
   // G29 Pedals analog inputs configuration 
  pinMode(A2, INPUT);   // gaz
  pinMode(A3, INPUT);   // clutch
  pinMode(A10, INPUT);   // brake
   // Button box
  pinMode(0, INPUT_PULLUP);           // 
  pinMode(1, INPUT_PULLUP);           //
  pinMode(3, INPUT_PULLUP);           //
  pinMode(4, INPUT_PULLUP);           //
  pinMode(5, INPUT_PULLUP);           //
  pinMode(6, INPUT_PULLUP);           //
  pinMode(7, INPUT_PULLUP);           //
  pinMode(8, INPUT_PULLUP);           //
 // Button box Pot
  pinMode(A9, INPUT);   // pot1

  for(int i=0; i<16; i++) b[i] = 0;
  b[DI_MODE] =0;
  // Initialize Joystick Library
  Joystick.begin();
  Joystick.setXAxisRange(0, 1024);
  Joystick.setYAxisRange(0, 1024);
  Joystick.setZAxisRange(0, 1024);
  Joystick.setRxAxisRange(0, 1024);
  Joystick.setRyAxisRange(0, 1024);
  Joystick.setRzAxisRange(0, 1024);
  Joystick.setThrottleRange(0, 1024);
  Joystick.setRudderRange(0, 1024);
}

// Last state of the button
int lastButtonState = 0;

void loop() {
  int x=analogRead(0);                 // X axis
  int y=analogRead(1);                 // Y axis

  int _isreverse = digitalRead(2);
  int _gear_ = 0;

    if(b[DI_MODE]==0)                    // H-shifter mode?
  {
    if(x<HS_XAXIS_12)                  // Shifter on the left?
    {
      if(y>HS_YAXIS_135) _gear_=1;       // 1st gear
      if(y<HS_YAXIS_246) _gear_=2;       // 2nd gear
    }
    else if(x>HS_XAXIS_56)             // Shifter on the right?
    {
      if(y>HS_YAXIS_135) _gear_=5;       // 5th gear
      if(y<HS_YAXIS_246) 
        {
          _gear_=6;       // 6th gear
          if (_isreverse == 1) _gear_ = 7;  // rear gear
        }  
    }
    else                               // Shifter is in the middle
    {
      if(y>HS_YAXIS_135) _gear_=3;       // 3rd gear
      if(y<HS_YAXIS_246) _gear_=4;       // 4th gear
    }
  }
   if (_gear_ != gear ){
      gear = _gear_;
      desactivar();
      Joystick.setButton(gear-1, HIGH);
   }
   int gaz=analogRead(2);
   int clutch=analogRead(3);
   int brake=analogRead(10);
   int pot=analogRead(9);
   
   Joystick.setXAxis(pot);
   Joystick.setYAxis(gaz);
   Joystick.setZAxis(clutch);
   Joystick.setRxAxis(brake);
   Joystick.setButton(7, !digitalRead(8));
   Joystick.setButton(8, !digitalRead(0));
   Joystick.setButton(9, !digitalRead(1));
   Joystick.setButton(10, !digitalRead(3));
   Joystick.setButton(11, !digitalRead(4));
   Joystick.setButton(12, !digitalRead(5));
   Joystick.setButton(13, !digitalRead(6));
   Joystick.setButton(14, !digitalRead(7));
   
   delay(10);
}

void desactivar(){
  // Depress virtual button for current gear
  for(int i = 0; i <= 8 ; i++ )  Joystick.setButton(i, LOW);
}

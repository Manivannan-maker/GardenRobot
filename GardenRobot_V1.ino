#include <Arduino_BMI270_BMM150.h>

/*
  Analog input, analog output, serial output

  Reads an analog input pin, maps the result to a range from 0 to 255 and uses
  the result to set the pulse width modulation (PWM) of an output pin.
  Also prints the results to the Serial Monitor.

  The circuit:
  - potentiometer connected to analog pin 0.
    Center pin of the potentiometer goes to the analog pin.
    side pins of the potentiometer go to +5V and ground
  - LED connected from digital pin 9 to ground through 220 ohm resistor

  created 29 Dec. 2008
  modified 9 Apr 2012
  by Tom Igoe

  This example code is in the public domain.

  https://www.arduino.cc/en/Tutorial/BuiltInExamples/AnalogInOutSerial
*/

unsigned long myTime;
unsigned long mySTOPTime;

unsigned long myPrevTime=0;
unsigned long myPrevstoTime=0;

unsigned long ForwardWaitTime=0;
unsigned long BackwardWaitTime=0;


unsigned long forwarddirectiondelayTimer=5000;
unsigned long backwarddirectiondelayTimer=5000;


unsigned long delaytimer=10;

int ActuateSprayFlg=0;
int RxCmdFromRaspberryPiState=0;

const int motorPin1=D9;
const int motorPwmPin1=D10;

const int motorPin2=D11;

const int RxCmdFromRaspberryPi=D6;
const int SprayActuate=D8;


uint16_t OverallSpeedDelay=10;
uint16_t rearMotorSpeed=128;
#define FORWARD 1
#define BACKWARD 2

#define LEFT 3
#define RIGHT 4
const int ledPin =  13;      // the number of the LED pin


uint8_t function=0;

void setup() {
  // initialize serial communications at 9600 bps:
  Serial.begin(9600);
    pinMode(ledPin, OUTPUT);

   pinMode(motorPwmPin1, OUTPUT);  // sets the pin as output
pinMode(RxCmdFromRaspberryPi, INPUT_PULLUP);  // sets the pin as input
pinMode(SprayActuate, OUTPUT);  // sets the pin as output


 pinMode(motorPin1, OUTPUT);  // sets the pin as output
 pinMode(motorPin2, OUTPUT);  // sets the pin as output




}

void MotorAction(uint8_t action)
{



switch (action) {
    case FORWARD:    // your hand is on the sensor
      Serial.println("forwrd");
      digitalWrite(motorPin1, HIGH);

      break;
    case BACKWARD:    // your hand is close to the sensor
      Serial.println("backward");
      digitalWrite(motorPin1, LOW);
      break;
    case LEFT:    // your hand is a few inches from the sensor
      Serial.println("left");
      digitalWrite(motorPin2, HIGH);
      break;
    case RIGHT:    // your hand is nowhere near the sensor
      Serial.println("right");
      digitalWrite(motorPin2, LOW);
      break;
  }
  
}

void loop() {

  myTime = millis();
  mySTOPTime = millis();

  
  analogWrite(motorPwmPin1, rearMotorSpeed);

  RxCmdFromRaspberryPiState = digitalRead(RxCmdFromRaspberryPi);

if(1==1)
{
  // check if the RxCmdFromRaspberryPiState is requesting. If it is, the RxCmdFromRaspberryPiState is HIGH:
  if (RxCmdFromRaspberryPiState == HIGH) {
    // turn LED on:
    Serial.println("Raspberry command HIGH ");
    digitalWrite(ledPin, HIGH);
    ActuateSprayFlg=1;
    
  } else if(ActuateSprayFlg ==0 && RxCmdFromRaspberryPiState== LOW)
  {
    // turn LED off:
    Serial.println("Raspberry command LOW ");
    digitalWrite(ledPin, LOW);
  }
}


if(ActuateSprayFlg==1)
{
  digitalWrite(SprayActuate,HIGH);
  Serial.println("Spray ON");

MotorAction(FORWARD);

  delay(1500);
   MotorAction(BACKWARD);
  delay(1500);

    Serial.println("Spray OFF");
    ActuateSprayFlg=0;

}
  // wait 2 milliseconds before the next loop for the analog-to-digital
  // converter to settle after the last reading:
 // delay(2500);

 // MotorAction(FORWARD);
  //delay(1);

  //delay(2500);
  // MotorAction(BACKWARD);
  //delay(2500);


// Delay
if(myTime-myPrevTime>delaytimer)
  {

    myPrevTime=myTime;
    Serial.println("delay timer");

    analogWrite(motorPwmPin1, 0);
    
  }


//
//Serial.println(myTime);
//Serial.println(ForwardWaitTime);
//
//Serial.println(BackwardWaitTime);


if(myTime-ForwardWaitTime<forwarddirectiondelayTimer)

{


  //Serial.println("move Forward");
  MotorAction(FORWARD);
  
}else if(myTime-BackwardWaitTime<backwarddirectiondelayTimer)

{
 //Serial.println("move Backward");
  MotorAction(BACKWARD);
  
}
else
{
 ForwardWaitTime=myTime;
 BackwardWaitTime=myTime;

  
}
//if(mySTOPTime-myPrevstoTime>6000)
//  {
//
//    Serial.println(mySTOPTime);
//    Serial.println(myPrevstoTime);
//
//   
//    Serial.println("stop");
//
//    analogWrite(motorPwmPin1, 0);
//    delay(30000);
//    
//  }
//
//



  
}

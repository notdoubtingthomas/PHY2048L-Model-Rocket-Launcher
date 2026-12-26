/*
Welcome to our model rocket launcher project's source code!

In this Arduino sketch, you will find all of the values, logic, and functions that were used in order to get our
model rocket launcher up and running properly. 

Our seven-segment display used a 74HC595 IC to use fewer pins on our Arduino.

We hope you enjoy our final product as much as we did!

We thank Erick Licona of the MDC Hialeah Robotics lab for helping with this code.
*/

#include <SevSegShift.h>

#define SHIFT_PIN_SHCP 6
#define SHIFT_PIN_STCP 5
#define SHIFT_PIN_DS 4
#define LAUNCH 13 // Pin for launch button.
#define KEY 8 // Pin for key switch.
#define LED 2 // Pin for LED.
#define SPARK 7 // Pin for ignition.

SevSegShift sevseg(SHIFT_PIN_DS, SHIFT_PIN_SHCP, SHIFT_PIN_STCP, 1, true);

// Timer Variables
unsigned long previousMillis = 0;
const unsigned long interval = 10;
float totalTime = 10.00;
bool readKey = 0; // Set to OFF (0) by default; used to store the state of key (ON or OFF).
bool readLED = 0; // Same as above but for state of LED. 
bool readBtn = 0; // Same as above but for state of launch button.
bool keyFlag = false;  // Logic flag used for validation; is set to false by default and keeps track if key is ON or OFF.
bool LEDFlag = false; // Same as keyFlag.
bool resetFlag = false; // Same as keyFlag.
bool launchFlag = false;  // Flag for launch (is set true once launch is pressed); by default set to false.
bool timerFlag = false; // Flag for timer (countdown); by default is set to false. 

void setup() {
  byte numDigits = 4;
  byte digitPins[] = { 12, 11, 10, 9 };             // Arduino pins; digit display.
  byte segmentPins[] = { 0, 1, 2, 3, 4, 5, 6, 7 };  // 74HC595 output pins.
  bool resistorsOnSegments = false;                 // 'false' means resistors are on digit pins
  byte hardwareConfig = COMMON_CATHODE;             // Depending on display, use COMMON_CATHODE or COMMON_ANODE.
  bool updateWithDelays = false;                    // Default 'false' is Recommended
  bool leadingZeros = false;                        // Use 'true' if you'd like to keep the leading zeros
  bool disableDecPoint = false;                     // Use 'true' if your decimal point doesn't exist or isn't connected
  sevseg.begin(hardwareConfig, numDigits, digitPins, segmentPins, resistorsOnSegments, updateWithDelays, leadingZeros, disableDecPoint);
  sevseg.setBrightness(100);
  pinMode(LAUNCH, INPUT_PULLUP); // INPUT_PULLUP was used due to flickering with digit-display when button was pressed.
  pinMode(KEY, INPUT_PULLUP); // Same as LAUNCH.
  pinMode(LED, OUTPUT);
  pinMode(SPARK, OUTPUT);
  Serial.begin(9600);
}

void loop() {

  readKey = !digitalRead(KEY); // Inverse logic due to INPUT_PULLUP; reads and stores key state.
  readBtn = !digitalRead(LAUNCH); // Same as readKey; reads and stores launch button state.
  readLED = digitalRead(LED); // Reads and stores LED state.

  if (readKey) {
    if (!keyFlag) {
      keyFlag = true;
      sevseg.setNumberF(totalTime, 2);
    }

    if (!readLED) {
      LEDFlag = true;
      digitalWrite(LED, true);
    }

    if (readBtn && !launchFlag) {
      launchFlag = true; // Once launch button is pressed (and launchFlag is set to false), the flag launchFlag will be set to true to allow launch.
      previousMillis = millis();
    }

    if (launchFlag && keyFlag && LEDFlag) {
      erickTimer(); // Starts the launch sequence countdown (erickTimer).
      if (timerFlag) {
        projectSpark(); // Sends 'spark' to rocket engines; launches the rocket.
        launchFlag = false;
        timerFlag = false;
        totalTime = 10.00;
      }
    }
  } else if (!readKey && readBtn) {
    // Key off and button pressed: resets countdown.
    keyFlag = false;
    LEDFlag = false;
    launchFlag = false;
    timerFlag = false;
    resetFlag = true;
    if (resetFlag) {
      totalTime = 10.00;
    } 
    sevseg.blank();
  } else {
    // Key off: turn everything off. If countdown was running, when the key is turned back ON, the display turns back ON and if the button is pressed, the countdown resumes.
    keyFlag = false;
    LEDFlag = false;
    launchFlag = false;
    timerFlag = false;
    resetFlag = false;
    digitalWrite(LED, false);
    sevseg.blank();
  }

  sevseg.refreshDisplay();  // Must run repeatedly; don't use blocking code (ex: delay()) in the loop() function or this won't work right
}

void erickTimer() {
  unsigned long currentMillis = millis();

  // Check if the elapsed time is greater than or equal to the constant interval (10ms).
  if (currentMillis - previousMillis >= interval) {
    if (totalTime > 0) {
      // Save the last time the event was executed.
      previousMillis = currentMillis;
      sevseg.setNumberF(totalTime, 2);
      totalTime = totalTime - 0.01;
      timerFlag = false;

    } else {
      sevseg.setNumberF(0, 2);  // Stay on 0.00 when finished
      timerFlag = true;
    }
  }
}

void projectSpark() {
  // projectSpark is the function that turns SPARK (the pin for ignition) from ON to OFF with a 2.75s delay in between. A serial print was also included to verify the function ran. 
  Serial.println("SPARK!");
  digitalWrite(SPARK, 1);
  delay(2750);
  digitalWrite(SPARK, 0);
}
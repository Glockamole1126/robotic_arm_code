#include <Arduino.h>
#include <Servo.h>


Servo Pointer;
Servo Middle;
Servo Ring;
Servo Pinky;
Servo Thumb;

// create the seperate servos for each finger

unsigned long LastSignalTime = 0 ;
const unsigned DebounceDelay = 300;

void attachAllServos() {
 Pointer.attach(6);   // create function of all fingers anf attach them to certain 
  Middle.attach(2);
  Ring.attach(3);
  Pinky.attach(4);
  Thumb.attach(5);
}


void setAllServos(int angle) {  // create function that declares what angle to set the hands to 
  Pointer.write(angle);
  delay(30);
  Middle.write(angle);
  delay(30);
  Ring.write(angle);
  delay(30);
  Pinky.write(angle);
  delay(30);
  Thumb.write(angle);
  delay(30);
}


void grab() {
  setAllServos(180); // create function to grab
}


void release() {
  setAllServos(0); // create function to release hand
}

void flipoff() {
  Pointer.write(180);
  delay(20);
  Middle.write(0);
  delay(20);
  Ring.write(180);
  delay(20);
  Pinky.write(180);
  delay(20);
  Thumb.write(180);

}

void setup() {
  Serial.begin(9600);
  attachAllServos();
  setAllServos(0);
  
}

void loop() {
 

  if (Serial.available()){
    unsigned long currentTime = millis();
    if (currentTime - LastSignalTime >= 300 ) {
      LastSignalTime = millis();
    
      String action = Serial.readStringUntil('\n');
      Serial.print("Received command: ");
      Serial.println(action);


      if (action == "grab"){
      grab();

      } else if (action == "release") {
      release();

      } else if (action == "flipoff") {

        flipoff();
      }


      else {

        int angle = action.toInt();
        if (angle >= 0 && angle <= 180) {
          setAllServos(angle);

      }
      }
      delay(500);
    }
  }
} 
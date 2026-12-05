#include <NewPing.h>

//Wheel Motors
    const int LEFT_MOTORS_SP = 5;
    const int RIGHT_MOTORS_SP = 6;
    const int LEFT_MOTOR_DIR = 8;
    const int RIGHT_MOTOR_DIR = 7;
    const int MOTOR_OUTPUT = 3;

    int starterSpeed = 50; //starting value for speed of motors is between 0-255

//Global counter to turn off mobot for the rest of the demonstration
    int globalcounter = 0;

void sendCommand(char cmd, int wait){
  Serial.write(cmd); //talk to secondary
  delay(wait); //time to control elevator
}
//CALIBRATION VARIABLES
    float currentDistance1 = 0;
    float dock_d = 15; //distance to dock
    float right_d = 5; //distance to right wall
    int turns = 1400; //delay value for 90 degree turn
    float load_1d = 27.5; //distance to first loading dock
    float load_2d = 57; //distance to second loading dock
    float unload_1d = 125; //distance to first unloading dock
    float unload_2d = 175; //distance to second unloading dock
    float return_d = 200; //distance from back wall to starting area

//Back Ultrasonic Sensor 
    const int TRIGGER_PIN = 13; 
    const int ECHO_PIN = 12; 
    NewPing sonar(TRIGGER_PIN, ECHO_PIN, 400); //should be changed (max value it can measure is 400cm ~ 13.7ft)

//STOP WHEEL MOTORS
    void off (){
      digitalWrite(MOTOR_OUTPUT, LOW); //LOW turns off output to motors
    }

//STRAIGHT FORWARD - WHEEL MOTORS
    void forward (int forwardSpeed) {
      digitalWrite(MOTOR_OUTPUT, HIGH); // HIGH turns on output to motors
      digitalWrite(LEFT_MOTOR_DIR, HIGH); // HIGH sets direction to forward (LOW sets direction to reverse)
      digitalWrite(RIGHT_MOTOR_DIR, HIGH);
      analogWrite(LEFT_MOTORS_SP, forwardSpeed);  
      analogWrite(RIGHT_MOTORS_SP, forwardSpeed);
    }

//FRONT PIVOTS TO THE RIGHT - WHEEL MOTORS
    void right (int leftSpeed, int rightSpeed) {  // front of mobot turns right and back turns left
      digitalWrite(MOTOR_OUTPUT, HIGH); //HIGH turns on output to motors
      digitalWrite(LEFT_MOTOR_DIR, HIGH); //HIGH sets direction to forward (LOW sets direction to reverse)
      digitalWrite(RIGHT_MOTOR_DIR, LOW);
      analogWrite(LEFT_MOTORS_SP, leftSpeed); 
      analogWrite(RIGHT_MOTORS_SP, rightSpeed);
    }

//FRONT PIVOTS TO THE LEFT - WHEEL MOTORS
    void left (int leftSpeed, int rightSpeed) { //front of mobot turns left and back turns right
      digitalWrite(MOTOR_OUTPUT, HIGH); // HIGH turns on output to motors
      digitalWrite(LEFT_MOTOR_DIR, LOW); // HIGH sets direction to forward (LOW sets direction to reverse)
      digitalWrite(RIGHT_MOTOR_DIR, HIGH);
      analogWrite(LEFT_MOTORS_SP, leftSpeed);  // speed should be more than zero (range is 0-255)
      analogWrite(RIGHT_MOTORS_SP, rightSpeed);
    }

//STRAIGHT BACKWARD - WHEEL MOTORS
    void back (int backSpeed) {
      digitalWrite(MOTOR_OUTPUT, HIGH); // HIGH turns on output to motors
      digitalWrite(LEFT_MOTOR_DIR, LOW); // HIGH sets direction to forward (LOW sets direction to reverse)
      digitalWrite(RIGHT_MOTOR_DIR, LOW);
      analogWrite(LEFT_MOTORS_SP, backSpeed);  // speed should be more than zero (range is 0-255)
      analogWrite(RIGHT_MOTORS_SP, backSpeed);
    }

//DRIVING TO DOCK 1
    void dock1(){
      currentDistance1 = sonar.ping_cm();
      while(currentDistance1 <= load_1d && currentDistance1 > 0){ //aribitrary for calibration -> go to infront of loading dock
        currentDistance1 = sonar.ping_cm();
        forward(starterSpeed);
        delay(30);
      }
      off();
      left(starterSpeed,starterSpeed); //align claws with the box
      delay(turns);
      off();
      currentDistance1 = sonar.ping_cm();
      while(currentDistance1 <= dock_d && currentDistance1 > 0){ //aribitrary for calibration -> go to right in front of box
        currentDistance1 = sonar.ping_cm();
        forward(starterSpeed);
        delay(30);
      }
      off();
    }
//DRIVING TO DOCK 2
    void dock2(){
      currentDistance1 = sonar.ping_cm();
      while(currentDistance1 <= load_2d && currentDistance1 > 0){ //aribitrary for calibration -> go to infront of loading dock
        currentDistance1 = sonar.ping_cm();
        forward(starterSpeed);
        delay(30);
      }
      off();
      delay(200);
      left(starterSpeed,starterSpeed); //align claws with the box
      delay(turns);
      off();
      currentDistance1 = sonar.ping_cm();
      while(currentDistance1 <= dock_d && currentDistance1 > 0){ //aribitrary for calibration -> go to right in front of box
        currentDistance1 = sonar.ping_cm();
        forward(starterSpeed);
        delay(30);
      }
      off();
    }

//LIFTING FOR LOWER SHELF
    void lower(){
      sendCommand('L', 2000); // Secondary function: lift up to lower shelf
      forward(starterSpeed); // clear package
      delay(300);
      off();
      sendCommand('H', 900); //Secondary function: close onto package

      currentDistance1 = sonar.ping_cm();
      while(currentDistance1 >= right_d && currentDistance1 > 0){ //aribitrary for calibration -> go out of dock
        currentDistance1 = sonar.ping_cm();
        back(starterSpeed);
        delay(30);
      }
      off();
      right(starterSpeed,starterSpeed); //face going towards loading
      delay(turns-50);
      off();
    }

//LIFTING FOR UPPER SHELF
   void upper(){
      sendCommand('U', 2000); //Secondary function: lift up to upper shelf
      forward(starterSpeed); //hook onto package
      delay(300);
      off();
      sendCommand('H', 900); //Secondary function: close onto package

      currentDistance1 = sonar.ping_cm();
      while(currentDistance1 >= right_d && currentDistance1 > 0){ //aribitrary for calibration -> go out of dock
        currentDistance1 = sonar.ping_cm();
        back(50);
        delay(30);
      }
      off();
      right(starterSpeed,starterSpeed); //face going towards loading
      delay(turns-50);
      off();
    }

//DOCK 1/2 -> LOADING DOCK 1
  void load1(){
      currentDistance1 = sonar.ping_cm();
      while(currentDistance1 <= unload_1d && currentDistance1 > 0){ //aribitrary for calibration -> go from either dock to aligned with loading dock
        currentDistance1 = sonar.ping_cm();
        forward(starterSpeed);
        delay(30);
      }
      off();
      delay(250);
      left(starterSpeed,starterSpeed); //face towards back end of rig
      delay(turns); 
      off();
      currentDistance1 = sonar.ping_cm();
      while(currentDistance1 <= dock_d && currentDistance1 > 0){ //aribitrary for calibration -> go to right in front of loading dock 1
        currentDistance1 = sonar.ping_cm();
        forward(starterSpeed);
        delay(30);
      }
      off();
  }
//DOCK 1/2 -> LOADING DOCK 2
  void load2(){
      currentDistance1 = sonar.ping_cm();
      while(currentDistance1 <= unload_2d && currentDistance1 > 0){ //aribitrary for calibration -> go from either dock to aligned with loading dock 2
        currentDistance1 = sonar.ping_cm();
        forward(starterSpeed);
        delay(30);
      }
      off();
      delay(250);
      left(starterSpeed,starterSpeed); //face towards back end of box
      delay(turns); 
      off();
      currentDistance1 = sonar.ping_cm();
      while(currentDistance1 <= dock_d && currentDistance1 > 0){ //aribitrary for calibration -> go to right in front of loading dock
        currentDistance1 = sonar.ping_cm();
        forward(starterSpeed);
        delay(30);
      }
      off();
  }
//PUTTING BOX DOWN
    void unloading(){
      sendCommand('R', 2400);
      delay(250);
      currentDistance1 = sonar.ping_cm();
      while(currentDistance1 >= dock_d && currentDistance1 > 0){ //aribitrary for calibration -> go to infront of loading dock
        currentDistance1 = sonar.ping_cm();
        back(starterSpeed);
        delay(30);
      }
      off();
      delay(250);
      left(starterSpeed,starterSpeed); //line up to drive back to starting area
      delay(turns);
      off();
      currentDistance1 = sonar.ping_cm();
      while(currentDistance1 <= return_d && currentDistance1 > 0 ){ //aribitrary for calibration -> go back to starting area
        currentDistance1 = sonar.ping_cm();
        forward(starterSpeed);
        delay(30);
      }
      off();
    }

void setup() {
    pinMode(LEFT_MOTORS_SP, OUTPUT);
    pinMode(RIGHT_MOTORS_SP, OUTPUT);
    pinMode(LEFT_MOTOR_DIR, OUTPUT);
    pinMode(RIGHT_MOTOR_DIR, OUTPUT);
    pinMode(MOTOR_OUTPUT, OUTPUT);

    Serial.begin(9600);
    delay(500); //prevent random condition from starting
    sendCommand('N', 900); //make sure mobot is in normal state

}
void loop() {
  //debugger variables:
      currentDistance1 = sonar.ping_cm(); //back ultrasonic sensor

  //IMPORTANT FOR SWITCHING SHELVES
    int shelf = 2; //This will control what cases we call -> 1 for dock 1; 2 for dock 2
  //SWITCHING NEEDED HEIGHTS -> 1 for lower; 2 for upper
    int height = 0;
  //SWITCHING LOADING BAY -> 1 for closer; 2 for further
    int load = 1;

  switch(shelf){
    case 1: //loading dock 1
      if(height == 0){
        dock1();
        lower();
        if(load == 1){
        load1();
        unloading();
        }
        else if(load == 2){
          load2();
          unloading();
        }
        globalcounter++;
        while(globalcounter >= 1){
          off();
        }
      } else if(height == 1){
        dock1();
        upper();
        if(load == 1){
        load1();
        unloading();
        }
        else if(load == 2){
          load2();
          unloading();
        }
        globalcounter++;
        while(globalcounter >= 1){
          off();
        }
      }  
      break;

    case 2: // loading dock 2
        if(height == 0){
          dock2();
          lower();
          if(load == 1){
          load1();
          unloading();
          }
          else if(load == 2){
          load2();
          unloading();
          }
        globalcounter++;
        while(globalcounter >= 1){
          off();
        }
      } else if(height == 1){
          dock2();
          upper();
          if(load == 1){
          load1();
          unloading();
          }
          else if(load == 2){
          load2();
          unloading();
          }
        globalcounter++;
        while(globalcounter >= 1){
          off();
        }
      }  
      break;
  }
  //-Initialize starting position
  //-2 Cases: Set each case for height and if it's being performed
  //  -2 different variables for each case (if it's the one in interest)
  //  -Height variable is something aribritary to each case
  //  -Each case:
  //    Hard code driving to the dock based on initialized starting position
  //    Lifting motor up to level with divot
  //    -How far up it goes is determined by the height variable (height is either 2in or 9 in)
  //    -Two if statements for each height dependent on value of height
  //    Driving forward to be in the divot
  //    Lifting motor up to hook onto package
  //    Drive back
  //    Drive to loading
  //    Drive back
    
      
}

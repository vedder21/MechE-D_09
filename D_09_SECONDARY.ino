#include <Servo.h>

//MOTOR SETUP
const int ELEV_RIGHT_SP = 5; //speed; we'll need both to guarantee the elevator runs
const int ELEV_LEFT_SP = 6;
const int ELEV_DIR_RI = 7; //direction set up
const int ELEV_DIR_L = 8;
const int MOTOR_OUTPUT = 3; //motor power

// SERVO PIN
const int CLAW_P = 10;
Servo claw;

//CALIBRATION VARIABLES:
const int ELEV_SP = 100; //0-255 -> speed for elevator motor
const int LOWER_T = 1200; // time to lift to lower
const int UPPER_T = 1800; // time to lift to upper
const int HOOK_T = 200; //time to hook on

const int CLAW_O = 0; // starting angle for claw
const int CLAW_C = 50; //angle to hook onto

int currentLiftTime = 0; // cuurent elevator height

void ELEV_off() {
  digitalWrite(MOTOR_OUTPUT, LOW);
  analogWrite(ELEV_LEFT_SP, 0);
  analogWrite(ELEV_RIGHT_SP, 0);
}

void ELEV_UP(int time){
  digitalWrite(MOTOR_OUTPUT, HIGH);
  digitalWrite(ELEV_DIR_L, HIGH);
  digitalWrite(ELEV_DIR_RI, HIGH);
  analogWrite(ELEV_LEFT_SP, ELEV_SP);
  analogWrite(ELEV_RIGHT_SP, ELEV_SP);
  delay(time);
  ELEV_off;
  currentLiftTime += time;
}

void ELEV_DOWN(int time){
  digitalWrite(MOTOR_OUTPUT, HIGH);
  digitalWrite(ELEV_DIR_L, LOW);
  digitalWrite(ELEV_DIR_RI, LOW);
  analogWrite(ELEV_LEFT_SP, ELEV_SP);
  analogWrite(ELEV_RIGHT_SP, ELEV_SP);
  delay(time);
  ELEV_off;
  currentLiftTime = max(0, currentLiftTime - time);
}




void setup() {
  pinMode(MOTOR_OUTPUT, OUTPUT);
  pinMode(ELEV_LEFT_SP, OUTPUT);
  pinMode(ELEV_RIGHT_SP, OUTPUT);
  pinMode(ELEV_DIR_RI, OUTPUT);
  pinMode(ELEV_DIR_L, OUTPUT);
  ELEV_off();

  claw.attach(CLAW_P);
  claw.write(CLAW_O);

  Serial.begin(9600);
}

void loop() {
  if (Serial.available() > 0){
    char cmd = Serial.read();

    switch (cmd) {
      case 'N': // normal condition
        claw.write(CLAW_O);
        if (currentLiftTime > 0){ //ensure thing doesn't try to go any lower than it already is
          ELEV_DOWN(currentLiftTime);
        }
        break;
      case 'L':{ //lifting for lower shelf
        claw.write(CLAW_O);
        ELEV_UP(LOWER_T);
      }
      break;
      case 'U':{ //lifting for upper shelf
        claw.write(CLAW_O);
        ELEV_UP(UPPER_T);
      }
      break;
      case 'H':{ //Hooking onto package
        claw.write(CLAW_C);
        delay(500);
        ELEV_UP(HOOK_T);
      }
      break;
      case 'R':{// lowering for loading bay and releasing
        if(currentLiftTime > 0){
          ELEV_DOWN(currentLiftTime);
        }
        delay(200);
        claw.write(CLAW_O);
      }
      break;
    }
  }

}

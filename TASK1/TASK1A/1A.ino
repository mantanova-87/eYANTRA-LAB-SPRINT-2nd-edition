/*
 * eLSI-Sprint-2 | Task 1A: Figure of eight with PWM          (50 marks)
 *
 * Write a program that drives the Spark around the green figure of eight
 * using only PWM and timing (the 8 is not on the floor: no sensors):
 *
 *   1. First the LEFT loop (curve left, anticlockwise), then the RIGHT loop
 *      (curve right, clockwise). Each loop: radius 25 cm. Band: 15 cm wide.
 *   2. Keep the robot's centre in the middle of the green band.
 *   3. Then stop the motors.
 *
 * Motor driver (TB6612FNG):
 *   Left  motor:  PWMA = D6,  AIN1 = A1, AIN2 = A0
 *   Right motor:  PWMB = D5,  BIN1 = A2, BIN2 = A3
 *   Forward: IN1 = LOW, IN2 = HIGH.   Speed: analogWrite(PWMx, 0..255).
 *
 * Turning: the robot curves toward the slower wheel. Find the duties and the
 * times by experiment, changing one thing at a time.
 *
 * The Instructions tab has the full rules and the grading table.
 */

// Pins (TB6612FNG motor driver):
//   Left motor:   PWMA = D6 (speed, analogWrite)   AIN1 = A1, AIN2 = A0 (direction)
//   Right motor:  PWMB = D5 (speed, analogWrite)   BIN1 = A2, BIN2 = A3 (direction)
//   Forward: IN1 = LOW, IN2 = HIGH.   Duty: 0 = stopped ... 255 = full speed.
const int LEFT_PWM  = 6;
const int LEFT_IN1 = A1;
const int LEFT_IN2 = A0;

const int RIGHT_PWM = 5;
const int RIGHT_IN1 = A2;
const int RIGHT_IN2 = A3;

int fastDuty = 200;
int slowDuty = 156;
unsigned long leftLoopMs = 1930 ;
unsigned long rightLoopMs = 1930;

void driveLeft(int duty){
  if(duty>0){
    digitalWrite(LEFT_IN1, LOW);
    digitalWrite(LEFT_IN2, HIGH);
    analogWrite(LEFT_PWM, constrain(duty, 0, 255));
  }else{
    digitalWrite(LEFT_IN1, HIGH);
    digitalWrite(LEFT_IN2, HIGH);
    analogWrite(LEFT_PWM, 0); 

  }
}

void driveRight(int duty){
  if(duty>0){
    digitalWrite(RIGHT_IN1, LOW);
    digitalWrite(RIGHT_IN2, HIGH);
    analogWrite(RIGHT_PWM, constrain(duty, 0, 255));

  }else{
    digitalWrite(RIGHT_IN1, HIGH);
    digitalWrite(RIGHT_IN2, HIGH);
    analogWrite(RIGHT_PWM, 0);
  }
}
void setMotors(int leftDuty , int rightDuty){
  driveLeft(leftDuty);
  driveRight(rightDuty);
}

void runStep(const char* label , int leftDuty , int rightDuty , unsigned long durationMs){
  Serial.print("[");
  Serial.print(millis());
  Serial.print("ms]");
  Serial.print(label);
  Serial.print(" -> L=");
  Serial.print(leftDuty);
  Serial.print(" R=");
  Serial.println(rightDuty);

  unsigned long start = millis();
  setMotors(leftDuty , rightDuty);
  while(millis() - start < durationMs) {
    delay(5);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LEFT_PWM, OUTPUT);
  pinMode(LEFT_IN1, OUTPUT);
  pinMode(LEFT_IN2, OUTPUT);
  pinMode(RIGHT_PWM, OUTPUT);
  pinMode(RIGHT_IN1, OUTPUT);
  pinMode(RIGHT_IN2, OUTPUT);

  setMotors(0,0);

  runStep("LEFT LOOP" , slowDuty , fastDuty, leftLoopMs);
  runStep("RIGHR LOOP" , fastDuty , slowDuty , rightLoopMs);

  setMotors(0,0);
  Serial.print("[");
  Serial.print(millis());
  Serial.println("ms] STOPPED");
}
void loop(){
  delay(100);
}
  
  
  


  

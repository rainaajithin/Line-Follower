#define NUM_SENSORS 5

// Motor pins
#define MOTOR_A_EN 5
#define MOTOR_A_IN1 7
#define MOTOR_A_IN2 8
#define MOTOR_B_EN 6
#define MOTOR_B_IN1 9
#define MOTOR_B_IN2 10

int sensorPins[NUM_SENSORS] = {A0,A1,A2,A3,A4};

int sensorWeights[5] = {-200, -100, 0, 100, 200}; 

// Motor speeds
#define BASE_SPEED 60
#define MIN_SPEED 20 

float Kp = 1.8;    
float Ki = 0.05; 
float Kd = 2.8; 

int sensorValues[5];

int error = 0;
int lastError = 0;
float P = 0, I = 0, D = 0;
int PID_value = 0;

void setup() {
  // Initialize motor pins
  for (int i = 0; i < NUM_SENSORS; i++) {
    pinMode(sensorPins[i], INPUT);
  }

  pinMode(MOTOR_A_EN, OUTPUT);
  pinMode(MOTOR_A_IN1, OUTPUT);
  pinMode(MOTOR_A_IN2, OUTPUT);
  pinMode(MOTOR_B_EN, OUTPUT);
  pinMode(MOTOR_B_IN1, OUTPUT);
  pinMode(MOTOR_B_IN2, OUTPUT);
}

void updateSensors() {
  for (int i = 0; i < NUM_SENSORS; i++) {
    sensorValues[i] = analogRead(sensorPins[i]);
  }
}

void loop() {
  updateSensors();
  followLine();  
}

void followLine(){
  int position = calculateWeightedPosition();

  error = position;

  // Calculate PID
  P = error;
  I = I + error;
  I = constrain(I, -100, 100); // Prevent integral windup
  D = error - lastError;
  PID_value = (Kp * P) + (Ki * I) + (Kd * D);
  
  // Adjust motor speeds based on PID
  int leftMotorSpeed = BASE_SPEED - PID_value;
  int rightMotorSpeed = BASE_SPEED + PID_value;
  
  // Constrain motor speeds
  leftMotorSpeed = constrain(leftMotorSpeed, MIN_SPEED, 100);
  rightMotorSpeed = constrain(rightMotorSpeed, MIN_SPEED, 100);
  
  // Set motor speeds and directions
  setMotorSpeed(leftMotorSpeed, rightMotorSpeed);
  
  lastError = error;
  delay(5);
}

int calculateWeightedPosition() {

  long weightedSum = 0;
  long sum = 0;
  int activeSensors = 0;
  
  for (int i = 0; i < 5; i++) {
    if (sensorValues[i] > 450) {
      weightedSum += (long)sensorWeights[i] * sensorValues[i];
      sum += sensorValues[i];
      activeSensors++;
    }
  }

if (activeSensors == 0) {
    // Robot has completely lost the line, command a hard turn in the last direction
    return lastError > 0 ? 250 : -250;
  }

  float position = (float)weightedSum / sum;
  return round(position);
}

void stopMotors() {
  digitalWrite(MOTOR_A_IN1, LOW);
  digitalWrite(MOTOR_A_IN2, LOW);
  digitalWrite(MOTOR_B_IN1, LOW);
  digitalWrite(MOTOR_B_IN2, LOW);
  analogWrite(MOTOR_A_EN, 0);
  analogWrite(MOTOR_B_EN, 0);
}

void setMotorSpeed(int leftSpeed, int rightSpeed) {
  // Motor A (Left)
  if (leftSpeed > 0) {
    digitalWrite(MOTOR_A_IN1, HIGH);
    digitalWrite(MOTOR_A_IN2, LOW);
    analogWrite(MOTOR_A_EN, abs(leftSpeed));
  } else if (leftSpeed < 0) {
    digitalWrite(MOTOR_A_IN1, LOW);
    digitalWrite(MOTOR_A_IN2, HIGH);
    analogWrite(MOTOR_A_EN, abs(leftSpeed));
  } 
  // Motor B (Right)
  if (rightSpeed > 0) {
    digitalWrite(MOTOR_B_IN1, HIGH);
    digitalWrite(MOTOR_B_IN2, LOW);
    analogWrite(MOTOR_B_EN, abs(rightSpeed));
  } else if (rightSpeed < 0) {
    digitalWrite(MOTOR_B_IN1, LOW);
    digitalWrite(MOTOR_B_IN2, HIGH);
    analogWrite(MOTOR_B_EN, abs(rightSpeed));
  }
}

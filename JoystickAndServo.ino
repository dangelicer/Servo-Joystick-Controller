#include <Servo.h>

Servo myServo;
int currentPosition = 90;
int moveTo;
int degreesToMove;
int dcInPin = 5, dcOutPin = 6;

void switchDCPins (int dcInPin, int dcOutPin)
{
  int temp = dcInPin;
  dcInPin = dcOutPin;
  dcOutPin = temp;

  pinMode(dcInPin, INPUT);
  pinMode(dcOutPin, OUTPUT);
}

void setup() {
  Serial.begin(9600);

  pinMode(2, INPUT_PULLUP); //Button press on joycon
  myServo.attach(3); //Atatch servo to digital pin 3

  pinMode(dcInPin, INPUT);
  pinMode(dcOutPin, OUTPUT);

  digitalWrite(3, 90); //Sets servo to 0
  delay(15); //Wait for servo to get into position
}

void loop() {
  unsigned long timeStartLoop = millis();

  double VRx = analogRead(A0); // X Input
  double VRy = analogRead(A1); // Y input
  // double SW = digitalRead(2); // JoyStick Press

  VRx = map(VRx, 0, 1023, 0, 180); // Angle of the servo from origin
  VRy = map(VRy, 0, 1023, -256, 256); // Vectorized Speed of the motor in 8 bits

  // Debugging / Data Logging
  if (timeStartLoop % 500 == 0) //If 0.5 seconds have passed
  {
    Serial.print("VRx: ");
    Serial.println(VRx);
    Serial.print("Current Pos: ");
    Serial.println(currentPosition);
    Serial.print("degreesToMove: ");
    Serial.println(degreesToMove);
    Serial.print("moveTo: ");
    Serial.println(moveTo);
    Serial.println(" ");
    Serial.print("VRy: ");
    Serial.println(VRy);
    // Serial.print("SW: ");
    // Serial.println(SW);
    // Serial.println("");
  }

  if ((VRx >= 90) || (VRx <= 88))
  {
    degreesToMove = (VRx - 90) / 10; // 1/10th of joystick offset from origin (in degrees)
    moveTo = currentPosition + degreesToMove; // Move the servo the number of degrees from its last position

    if (moveTo < 0) moveTo = 0;           // Bounds of servo movements
    else if (moveTo > 180) moveTo = 180;

    myServo.write(moveTo);
    currentPosition = moveTo;
    delay(25); // Waits for servo to move
  }

  if (VRy > 0)
  {
    analogWrite(dcOutPin, VRy);
  } else if (VRy < 0)
  {
    delay(5);
    switchDCPins(dcInPin, dcOutPin);
    VRy = VRy * -1;
    analogWrite(dcOutPin, VRy);
  } else {
    analogWrite(dcOutPin, 0);
  }
}

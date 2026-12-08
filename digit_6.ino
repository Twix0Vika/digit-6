#include <Servo.h>

const int SERVO_SIGNAL_PIN = 10;
const int CHANNEL_COUNT    = 8;
const int MIN_STEP_INDEX   = 0;
const int MAX_STEP_INDEX   = 7;
const int MIN_SERVO_ANGLE  = 0;
const int MAX_SERVO_ANGLE  = 180;
const int NO_ACTIVE_CHANNEL = -1;
const long SERIAL_BAUD     = 9600;
const int DELAY_MS    = 20;
const int DEMUX_INPUT_PINS[CHANNEL_COUNT] = {2, 3, 4, 5, 6, 7, 8, 9};

Servo sg90Servo;
int previousStepIndex = NO_ACTIVE_CHANNEL;

void SetPin() {
  pinMode(DEMUX_INPUT_PINS[0], INPUT);
  pinMode(DEMUX_INPUT_PINS[1], INPUT);
  pinMode(DEMUX_INPUT_PINS[2], INPUT);
  pinMode(DEMUX_INPUT_PINS[3], INPUT);
  pinMode(DEMUX_INPUT_PINS[4], INPUT);
  pinMode(DEMUX_INPUT_PINS[5], INPUT);
  pinMode(DEMUX_INPUT_PINS[6], INPUT);
  pinMode(DEMUX_INPUT_PINS[7], INPUT);
}

int readActiveChannel() {
  for (int channelIdx = 0; channelIdx < CHANNEL_COUNT; channelIdx++) {
    if (digitalRead(DEMUX_INPUT_PINS[channelIdx]) == LOW) {
      return channelIdx;
    }
  }
  return NO_ACTIVE_CHANNEL;
}

void applyServoAngleForStep(int stepIndex) {
  if (stepIndex < MIN_STEP_INDEX || stepIndex > MAX_STEP_INDEX) {
    return;
  }

  int anglePerStep = (MAX_SERVO_ANGLE - MIN_SERVO_ANGLE) / MAX_STEP_INDEX;
  int computedAngle = (anglePerStep * stepIndex) + MIN_SERVO_ANGLE;

  sg90Servo.write(computedAngle);
}

void updateServoFromActiveChannel() {
  int activeStepIndex = readActiveChannel();

  if (activeStepIndex != NO_ACTIVE_CHANNEL && activeStepIndex != previousStepIndex) {
    previousStepIndex = activeStepIndex;

    Serial.print("Позиція: ");
    Serial.println(activeStepIndex);

    applyServoAngleForStep(activeStepIndex);
  }
}

void setup() {
  Serial.begin(SERIAL_BAUD);
  SetPin();
  sg90Servo.attach(SERVO_SIGNAL_PIN);
  applyServoAngleForStep(MIN_STEP_INDEX);
}

void loop() {
  updateServoFromActiveChannel();
  delay(DELAY_MS);
}

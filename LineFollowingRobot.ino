
#include <ECE3.h>

int blackCount = 0;
bool turnedAround = false;
int finishCount = 0;
bool leftStrip = false;

// Pin Declarations

const int left_nslp_pin = 31; 
const int left_dir_pin = 29;
const int left_pwm_pin = 40;

const int right_nslp_pin = 11;
const int right_dir_pin = 30;
const int right_pwm_pin = 39;

// Weight and Sensor Values (Based on Calibration Data)

uint16_t sensorValues[8];
double sensorValues_d[8];

double whiteValues[8] = {567, 612, 657, 658, 680, 589, 544, 703};
double blackValues[8] = {2500, 2500, 2500, 2353, 2500, 2500, 2283, 2500};

const int weight[8] = {-8, -4, -2, -1, 1, 2, 4, 8};

// Parameters

double Kp = 0.15;
double Kd = 1.00;
double previousError = 0.0;

int baseSpeed = 95;
int turnTime = 550;

void setup()
{
    pinMode(left_nslp_pin, OUTPUT);
    pinMode(left_dir_pin, OUTPUT);
    pinMode(left_pwm_pin, OUTPUT);

    digitalWrite(left_dir_pin, LOW);
    digitalWrite(left_nslp_pin, HIGH);

    pinMode(right_nslp_pin, OUTPUT);
    pinMode(right_dir_pin, OUTPUT);
    pinMode(right_pwm_pin, OUTPUT);

    digitalWrite(right_dir_pin, LOW);
    digitalWrite(right_nslp_pin, HIGH);

    ECE3_Init();

    Serial.begin(9600);
    delay(2000);

    analogWrite(left_pwm_pin, 50);
    analogWrite(right_pwm_pin, 50);
    delay(500);
}

void loop()
{
    //Normalizing Sensor Values

    ECE3_read_IR(sensorValues);

    for (int i = 0; i < 8; i++)
    {
        sensorValues_d[i] = sensorValues[i];
    }

    double normalizedSensor0 = ((sensorValues_d[0] - whiteValues[0])*1000.0) / (blackValues[0] - whiteValues[0]);
    double normalizedSensor1 = ((sensorValues_d[1] - whiteValues[1])*1000.0) / (blackValues[1] - whiteValues[1]);
    double normalizedSensor2 = ((sensorValues_d[2] - whiteValues[2])*1000.0) / (blackValues[2] - whiteValues[2]);
    double normalizedSensor3 = ((sensorValues_d[3] - whiteValues[3])*1000.0) / (blackValues[3] - whiteValues[3]);
    double normalizedSensor4 = ((sensorValues_d[4] - whiteValues[4])*1000.0) / (blackValues[4] - whiteValues[4]);
    double normalizedSensor5 = ((sensorValues_d[5] - whiteValues[5])*1000.0) / (blackValues[5] - whiteValues[5]);
    double normalizedSensor6 = ((sensorValues_d[6] - whiteValues[6])*1000.0) / (blackValues[6] - whiteValues[6]);
    double normalizedSensor7 = ((sensorValues_d[7] - whiteValues[7])*1000.0) / (blackValues[7] - whiteValues[7]);

    // Black Strip Sensor Values

    bool blackStrip =
        normalizedSensor0 > 700 &&
        normalizedSensor1 > 700 &&
        normalizedSensor2 > 700 &&
        normalizedSensor3 > 700 &&
        normalizedSensor4 > 700 &&
        normalizedSensor5 > 700 &&
        normalizedSensor6 > 700 &&
        normalizedSensor7 > 700;

    // Detects Black Strip and Initiates 180 Degree Turn

    if (turnedAround == false)
    {
        if (blackStrip)
        {
            blackCount++;
        }
        else
        {
            blackCount = 0;
        }

        if (blackCount >= 2)
        {
            // Turn around

            digitalWrite(left_dir_pin, LOW);
            digitalWrite(right_dir_pin, HIGH);

            analogWrite(left_pwm_pin, 100);
            analogWrite(right_pwm_pin, 100);

            delay(turnTime);

            // Drive after turn

            digitalWrite(left_dir_pin, LOW);
            digitalWrite(right_dir_pin, LOW);

            analogWrite(left_pwm_pin, 50);
            analogWrite(right_pwm_pin, 50);

            delay(500);

            previousError = 0;

            blackCount = 0;
            turnedAround = true;

            return;
        }
    }

    // Stops Car at Final Strip

    if (turnedAround == true && leftStrip == false)
    {
        if (!blackStrip)
        {
            leftStrip = true;
        }
    }

    if (turnedAround == true && leftStrip == true)
    {
        if (blackStrip)
        {
            finishCount++;
        }
        else
        {
            finishCount = 0;
        }

        if (finishCount >= 2)
        {
            analogWrite(left_pwm_pin, 0);
            analogWrite(right_pwm_pin, 0);

            while (true)
            {
            }
        }
    }

    // Error and Steer Calculations

    double error =
        (weight[0] * normalizedSensor0 +
         weight[1] * normalizedSensor1 +
         weight[2] * normalizedSensor2 +
         weight[3] * normalizedSensor3 +
         weight[4] * normalizedSensor4 +
         weight[5] * normalizedSensor5 +
         weight[6] * normalizedSensor6 +
         weight[7] * normalizedSensor7) / 4.0;


    double steer = (Kp * error) + (Kd * (error - previousError));

    previousError = error;

    int leftSpeed = baseSpeed - steer;
    int rightSpeed = baseSpeed + steer;

    // Adjusts Wheel Speed/Direction to Allow Sharp Turns

    if (leftSpeed >= 0)
    {
        digitalWrite(left_dir_pin, LOW);
    }
    else
    {
        digitalWrite(left_dir_pin, HIGH);
        leftSpeed = -leftSpeed;
    }

    leftSpeed = constrain(leftSpeed, 0, 255);
    analogWrite(left_pwm_pin, leftSpeed);


    if (rightSpeed >= 0)
    {
        digitalWrite(right_dir_pin, LOW);
    }
    else
    {
        digitalWrite(right_dir_pin, HIGH);
        rightSpeed = -rightSpeed;
    }

    rightSpeed = constrain(rightSpeed, 0, 255);
    analogWrite(right_pwm_pin, rightSpeed);
}


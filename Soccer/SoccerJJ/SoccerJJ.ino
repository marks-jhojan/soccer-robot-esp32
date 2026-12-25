// Definición de pines
#define PWMA 19
#define PWMB 15
#define AI1 5
#define AI2 18
#define BI1 4
#define BI2 2

void setup() {
    PS4.begin(); // XX:XX:XX:XX:XX:XX
    pinMode(PWMA, OUTPUT);
    pinMode(PWMB, OUTPUT);
    pinMode(AI1, OUTPUT);
    pinMode(AI2, OUTPUT);
    pinMode(BI1, OUTPUT);
    pinMode(BI2, OUTPUT);
}


void loop() {
    if (PS4.isConnected()) {
        int reverse = PS4.R2Value(); // Acelerar con R2
        int speed = PS4.L2Value();   // Retroceder con L2
        int turn = PS4.LStickX();    // Joystick izquierdo para girar
        
        int speedMotorA = 0;
        int speedMotorB = 0;
        bool forwardA = true;
        bool forwardB = true;

        if (speed > 0) {
            speedMotorA = map(speed, 0, 255, 0, MOTOR_A_COMPENSATION);
            speedMotorB = map(speed, 0, 255, 0, MOTOR_B_COMPENSATION);
            forwardA = true;
            forwardB = true;
        } else if (reverse > 0) {
            speedMotorA = map(reverse, 0, 255, 0, MOTOR_A_COMPENSATION);
            speedMotorB = map(reverse, 0, 255, 0, MOTOR_B_COMPENSATION);
            forwardA = false;
            forwardB = false;
        }

        if (abs(turn) > 20) {
            if (turn > 20) {
                speedMotorA = JOYSTICK_FIXED_SPEED;
                speedMotorB = JOYSTICK_FIXED_SPEED;
                forwardA = true;
                forwardB = false;
            } else if (turn < -20) {
                speedMotorA = JOYSTICK_FIXED_SPEED;
                speedMotorB = JOYSTICK_FIXED_SPEED;
                forwardA = false;
                forwardB = true;
            }
        }

        speedMotorA = constrain(speedMotorA, 0, 255);
        speedMotorB = constrain(speedMotorB, 0, 255);

        // Motor A
        if (speedMotorA > 0) {
            digitalWrite(AI1, forwardA ? HIGH : LOW);
            digitalWrite(AI2, forwardA ? LOW : HIGH);
            analogWrite(PWMA, speedMotorA);
        } else {
            analogWrite(PWMA, 0);
        }

        // Motor B
        if (speedMotorB > 0) {
            digitalWrite(BI1, forwardB ? HIGH : LOW);
            digitalWrite(BI2, forwardB ? LOW : HIGH);
            analogWrite(PWMB, speedMotorB);
        } else {
            analogWrite(PWMB, 0);
        }
    }
}



// =====================================
// UNITY GAME CONTROLLER
// Arduino Nano
// =====================================

// Joystick
const int JOY_X = A0;
const int JOY_Y = A1;

// Potentiometer
const int POT_PIN = A2;

// RGB LED
const int LED_R = 5;
const int LED_G = 6;
const int LED_B = 9;

// Settings
const int POWER_THRESHOLD = 500;
const unsigned long SEND_INTERVAL = 20;

// Machine state
bool machineOn = false;

unsigned long lastSendTime = 0;


void setup()
{
    Serial.begin(9600);

    pinMode(LED_R, OUTPUT);
    pinMode(LED_G, OUTPUT);
    pinMode(LED_B, OUTPUT);

    updateLED();
}


void loop()
{
    // Read potentiometer
    int potValue = analogRead(POT_PIN);

    // Determine machine state
    machineOn = (potValue > POWER_THRESHOLD);

    // Update physical LED
    updateLED();

    // Send controller data to Unity
    if (millis() - lastSendTime >= SEND_INTERVAL)
    {
        lastSendTime = millis();

        int x = analogRead(JOY_X);
        int y = analogRead(JOY_Y);

        Serial.print(x);
        Serial.print(",");
        Serial.print(y);
        Serial.print(",");
        Serial.println(machineOn ? 1 : 0);
    }
}


// =====================================
// RGB LED CONTROL
// =====================================

void updateLED()
{
    if (machineOn)
    {
        // White
        analogWrite(LED_R, 255);
        analogWrite(LED_G, 255);
        analogWrite(LED_B, 255);
    }
    else
    {
        // Off
        analogWrite(LED_R, 0);
        analogWrite(LED_G, 0);
        analogWrite(LED_B, 0);
    }
}


const int motorPin = 3;  // Arduino Nano PWM pin D3

int vibrationMode = 0;

const unsigned long pulseDuration = 2500; // One breathing cycle: 2.5 seconds

void setup()
{
    pinMode(motorPin, OUTPUT);
    analogWrite(motorPin, 0);

    Serial.begin(9600);
    Serial.setTimeout(30);
}

void loop()
{
    // Receive mode from Unity
    if (Serial.available() > 0)
    {
        String input = Serial.readStringUntil('\n');
        input.trim();

        if (input.length() > 0)
        {
            int receivedMode = input.toInt();

            if (receivedMode >= 0 && receivedMode <= 2)
            {
                vibrationMode = receivedMode;

                Serial.print("Vibration mode: ");
                Serial.println(vibrationMode);
            }
        }
    }

    // Apply the selected mode
    switch (vibrationMode)
    {
        case 0:
            // Off
            analogWrite(motorPin, 0);
            break;

        case 1:
            // Constant vibration
            analogWrite(motorPin, 255);
            break;

        case 2:
            // Smooth breathing pulse
            updatePulse();
            break;
    }
}

void updatePulse()
{
    unsigned long currentTime = millis();

    // Position within the current pulse cycle (0.0 to 1.0)
    float cyclePosition =
        (currentTime % pulseDuration) / (float)pulseDuration;

    // Smooth sine wave from 0 to 1
    float wave = (1.0 - cos(cyclePosition * TWO_PI)) / 2.0;

    // Convert to PWM value from 0 to 255
    int motorPower = (int)(wave * 255);

    analogWrite(motorPin, motorPower);
}

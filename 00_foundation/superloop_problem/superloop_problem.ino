// Plain Arduino Superloop Problem (NO FreeRTOS APIs used here!)
// Prerequisite: basic Arduino setup(), loop(), digitalWrite(), and Serial.
// Hardware: Onboard LED on GPIO 2 (Serial Monitor: 115200 baud)
// Status: Compiled with Arduino-ESP32 3.3.12 (not tested on hardware)

const int LED_PIN = 2;

void setup()
{
    pinMode(LED_PIN, OUTPUT);
    Serial.begin(115200);
}

void loop()
{
    digitalWrite(LED_PIN, HIGH);
    Serial.println("Job A: LED ON (blocking for 3 seconds...)");
    delay(3000); // Blocks Job B below for the entire 3 seconds!

    digitalWrite(LED_PIN, LOW);
    Serial.println("Job A: LED OFF");
    Serial.println("Job B: button/sensor check FINALLY ran!");
    delay(1000);
}

#include <LumiBot.h>

LumiBot::Servo servo;

void setup() {
    Serial.begin(115200);

    if (!servo.init()) {
        Serial.println("PCA9685 not found");
        while (true) {}
    }

    servo.setFrequency(50.0f);
    Serial.println("Servo sweep test started");
}

void loop() {
    for (int angle = 0; angle <= 180; angle += 20) {
        servo.write(0, angle);
    }

    delay(500);

    for (int angle = 180; angle >= 0; angle -= 20) {
        servo.write(0, angle);
    }

    delay(500);
}

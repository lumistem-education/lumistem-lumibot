#include <LumiBot.h>

LumiBot::DriverTrain motors;

void setup() {
    Serial.begin(115200);
    motors.init();
    motors.stop();
}

void loop() {
    Serial.println("Forward");
    motors.forward(180);
    delay(2000);

    Serial.println("Stop");
    motors.stop();
    delay(1000);

    Serial.println("Backward");
    motors.backward(180);
    delay(2000);

    Serial.println("Stop");
    motors.stop();
    delay(1000);
}
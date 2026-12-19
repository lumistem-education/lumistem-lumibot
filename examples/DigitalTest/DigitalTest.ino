#include <LumiBOT.h>

LumiBOT::GPIO io;

void setup() {
    Serial.begin(115200);

    if (!io.init()) {
        Serial.println("MCP23017 not found");
        while (true) {}
    }

    io.pinMode(0, OUTPUT);
    io.pinMode(1, INPUT_PULLUP);
}

void loop() {
    io.digitalWrite(0, HIGH);
    Serial.print("IN1 = ");
    Serial.println(io.digitalRead(1));
    delay(1000);

    io.digitalWrite(0, LOW);
    Serial.print("IN1 = ");
    Serial.println(io.digitalRead(1));
    delay(1000);
}
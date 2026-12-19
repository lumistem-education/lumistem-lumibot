#include <LumiBOT.h>

LumiBOT::PWM PWM;
LumiBOT::ADC adc;

void setup() {
    Serial.begin(115200);

    if (!PWM.init()) {
        Serial.println("PCA9685 not found");
        while (true) {}
    }
    if (!adc.init()) {
        Serial.println("ADS1115 not found");
        while (true) {}
    }

    adc.setGain(GAIN_ONE);
}

void loop() {
    PWM.write(0, 0);
    delay(500);
    PWM.write(0, 1024);
    delay(500);
    PWM.write(0, 2048);
    delay(500);
    PWM.write(0, 4095);
    delay(500);

    float value = adc.analogRead(0); // 0.00 - 100.00 (%)
    Serial.print("ADC0 = ");
    Serial.print(value, 2);
    Serial.println(" %");
}

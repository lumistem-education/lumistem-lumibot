#ifndef LUMIBOT_H
#define LUMIBOT_H

#include <Arduino.h>

#include <Wire.h>
#include <Adafruit_ADS1X15.h>
#include <Adafruit_MCP23X17.h>
#include <Adafruit_PWMServoDriver.h>

namespace LumiBOT {

    namespace Pins {
        constexpr uint8_t AIN1 = 4;
        constexpr uint8_t AIN2 = 5;
        constexpr uint8_t BIN1 = 3;
        constexpr uint8_t BIN2 = 2;
        constexpr uint8_t PWMA = 9;
        constexpr uint8_t PWMB = 8;

        constexpr uint8_t SDA  = 6;
        constexpr uint8_t SCL  = 7;
        constexpr uint8_t INTA = 10;

        constexpr uint8_t TX = 21;
        constexpr uint8_t RX = 20;
    }

    namespace I2CAddr {
        constexpr uint8_t MCP23017 = 0x20;
        constexpr uint8_t PCA9685  = 0x40;
        constexpr uint8_t ADS1115  = 0x49;
    }

    namespace ADCConst {
        constexpr float kVref = 3.257f;
    }

    class DriverTrain {
    private:
        bool _leftTimedActive = false;
        bool _rightTimedActive = false;
        unsigned long _leftStopAt = 0;
        unsigned long _rightStopAt = 0;

    public:
        DriverTrain();

        void init();
        void update();

        void forward(int speed = 255);
        void backward(int speed = 255);
        void turnLeft(int speed = 255);
        void turnRight(int speed = 255);
        void stop();

        void leftMotor(int speed);
        void rightMotor(int speed);
        void leftMotorTime(int speed, unsigned long timeMs);
        void rightMotorTime(int speed, unsigned long timeMs);
        void drive(int leftSpeed, int rightSpeed);

        bool leftBusy() const;
        bool rightBusy() const;
    };

    class GPIO {
    private:
        Adafruit_MCP23X17 _mcp;
        bool _began = false;

    public:
        GPIO();

        bool init();
        void pinMode(uint8_t pin, uint8_t mode);
        void digitalWrite(uint8_t pin, uint8_t value);
        uint8_t digitalRead(uint8_t pin);
        void setPullUp(uint8_t pin, bool enable);
        void enableInterrupt(uint8_t pin, uint8_t mode);
        uint16_t readInterruptCapture();

        Adafruit_MCP23X17& raw();
    };

    class Servo {
    private:
        Adafruit_PWMServoDriver _pca;
        float _frequency = 50.0f;

    public:
        Servo();

        bool init();
        void setFrequency(float freq);
        void write(uint8_t channel, float angle);

        Adafruit_PWMServoDriver& raw();
    };

    class PWM {
    private:
        Adafruit_PWMServoDriver _pca;
        float _frequency = 1000.0f;

    public:
        PWM();

        bool init();
        void setFrequency(float freq);

        void write(uint8_t channel, uint16_t brightness); // 0-4095
        void off(uint8_t channel);
        void allOff();

        void sleep();
        void wake();

        Adafruit_PWMServoDriver& raw();
    };

    class ADC {
    private:
        Adafruit_ADS1115 _ads;
        adsGain_t _gain = GAIN_ONE;

    public:
        ADC();

        bool init();

        void setGain(adsGain_t gain);
        void setDataRate(uint16_t rate);
        float analogRead(uint8_t channel);

        Adafruit_ADS1115& raw();
    };

}

#endif
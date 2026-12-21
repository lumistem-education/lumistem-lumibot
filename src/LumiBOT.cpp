#include "LumiBOT.h"

namespace LumiBOT {

    namespace {
        bool gWireStarted = false;

        void ensureWireStarted() {
            if (!gWireStarted) {
                Wire.begin(Pins::SDA, Pins::SCL);
                gWireStarted = true;
            }
        }
    }

    DriverTrain::DriverTrain() {}

    void DriverTrain::init() {
        ::pinMode(Pins::AIN1, OUTPUT);
        ::pinMode(Pins::AIN2, OUTPUT);
        ::pinMode(Pins::BIN1, OUTPUT);
        ::pinMode(Pins::BIN2, OUTPUT);
        ::pinMode(Pins::PWMA, OUTPUT);
        ::pinMode(Pins::PWMB, OUTPUT);
        stop();
    }

    void DriverTrain::update() {
        unsigned long now = millis();
        if (_leftTimedActive && now >= _leftStopAt) {
            analogWrite(Pins::PWMA, 0);
            _leftTimedActive = false;
        }
        if (_rightTimedActive && now >= _rightStopAt) {
            analogWrite(Pins::PWMB, 0);
            _rightTimedActive = false;
        }
    }

    void DriverTrain::leftMotor(int speed) {
        speed = constrain(speed, -255, 255);
        if (speed >= 0) {
            ::digitalWrite(Pins::AIN1, HIGH);
            ::digitalWrite(Pins::AIN2, LOW);
        } else {
            ::digitalWrite(Pins::AIN1, LOW);
            ::digitalWrite(Pins::AIN2, HIGH);
            speed = -speed;
        }
        analogWrite(Pins::PWMA, speed);
        _leftTimedActive = false;
    }

    void DriverTrain::rightMotor(int speed) {
        speed = constrain(speed, -255, 255);
        if (speed >= 0) {
            ::digitalWrite(Pins::BIN1, HIGH);
            ::digitalWrite(Pins::BIN2, LOW);
        } else {
            ::digitalWrite(Pins::BIN1, LOW);
            ::digitalWrite(Pins::BIN2, HIGH);
            speed = -speed;
        }
        analogWrite(Pins::PWMB, speed);
        _rightTimedActive = false;
    }

    void DriverTrain::drive(int leftSpeed, int rightSpeed) {
        leftMotor(leftSpeed);
        rightMotor(rightSpeed);
    }

    void DriverTrain::forward(int speed) {
        drive(-speed, -speed);
    }

    void DriverTrain::backward(int speed) {
        drive(speed, speed);
    }

    void DriverTrain::turnLeft(int speed) {
        drive(-speed, speed);
    }

    void DriverTrain::turnRight(int speed) {
        drive(speed, -speed);
    }

    void DriverTrain::stop() {
        ::digitalWrite(Pins::AIN1, LOW);
        ::digitalWrite(Pins::AIN2, LOW);
        ::digitalWrite(Pins::BIN1, LOW);
        ::digitalWrite(Pins::BIN2, LOW);
        analogWrite(Pins::PWMA, 0);
        analogWrite(Pins::PWMB, 0);
        _leftTimedActive = false;
        _rightTimedActive = false;
    }

    void DriverTrain::leftMotorTime(int speed, unsigned long timeMs) {
        leftMotor(speed);
        _leftStopAt = millis() + timeMs;
        _leftTimedActive = true;
    }

    void DriverTrain::rightMotorTime(int speed, unsigned long timeMs) {
        rightMotor(speed);
        _rightStopAt = millis() + timeMs;
        _rightTimedActive = true;
    }

    bool DriverTrain::leftBusy() const {
        return _leftTimedActive;
    }

    bool DriverTrain::rightBusy() const {
        return _rightTimedActive;
    }

    // ============================= GPIO (MCP23017) =============================
    // Wraps Adafruit_MCP23X17. All calls are plain I2C register writes/reads,
    // so nothing here blocks for a meaningful amount of time; no update() needed.

    GPIO::GPIO() {}

    bool GPIO::init() {
        ensureWireStarted();
        _began = _mcp.begin_I2C(I2CAddr::MCP23017, &Wire);
        return _began;
    }

    void GPIO::pinMode(uint8_t pin, uint8_t mode) {
        _mcp.pinMode(pin, mode);
    }

    void GPIO::digitalWrite(uint8_t pin, uint8_t value) {
        _mcp.digitalWrite(pin, value);
    }

    uint8_t GPIO::digitalRead(uint8_t pin) {
        return _mcp.digitalRead(pin);
    }

    void GPIO::setPullUp(uint8_t pin, bool enable) {
        _mcp.pinMode(pin, enable ? INPUT_PULLUP : INPUT);
    }

    void GPIO::enableInterrupt(uint8_t pin, uint8_t mode) {
        _mcp.setupInterruptPin(pin, mode);
    }

    uint16_t GPIO::readInterruptCapture() {
        uint8_t pin = _mcp.getLastInterruptPin();
        return _mcp.getCapturedInterrupt();
        (void)pin;
    }

    Adafruit_MCP23X17& GPIO::raw() {
        return _mcp;
    }

    // ============================= Servo (PCA9685) =============================
    // Simple servo control: pulse width is mapped linearly between 1ms (minAngle)
    // and 2ms (maxAngle), which covers the standard hobby servo range.

    Servo::Servo() : _pca(I2CAddr::PCA9685, Wire) {}

    bool Servo::init() {
        ensureWireStarted();
        bool ok = _pca.begin();
        if (ok) {
            setFrequency(_frequency);
        }
        return ok;
    }

    void Servo::setFrequency(float freq) {
        _frequency = freq;
        _pca.setPWMFreq(freq);
    }

    void Servo::write(uint8_t channel, float angle) {
        angle = constrain(angle, 0.0f, 180.0f);

        // 1ms..2ms pulse width mapped over 0-180 degrees
        float pulseUs = 500.0f + (angle / 180.0f) * 2000.0f;
        uint16_t counts = static_cast<uint16_t>((pulseUs * _frequency * 4096.0f) / 1000000.0f);

        _pca.setPWM(channel, 0, counts);
    }

    Adafruit_PWMServoDriver& Servo::raw() {
        return _pca;
    }

    // ============================= PWM (PCA9685) =============================
    // Simple PWM control using the PCA9685's 12-bit PWM channels.

    PWM::PWM() : _pca(I2CAddr::PCA9685, Wire) {}

    bool PWM::init() {
        ensureWireStarted();
        bool ok = _pca.begin();
        if (ok) {
            setFrequency(_frequency);
        }
        return ok;
    }

    void PWM::setFrequency(float freq) {
        _frequency = freq;
        _pca.setPWMFreq(freq);
    }

    void PWM::write(uint8_t channel, uint16_t brightness) {
        brightness = constrain(brightness, (uint16_t)0, (uint16_t)4095);
        _pca.setPWM(channel, 0, brightness);
    }

    void PWM::off(uint8_t channel) {
        _pca.setPWM(channel, 0, 0);
    }

    void PWM::allOff() {
        _pca.setPWM(16, 0, 4096); // all-call: channel 16 = ALL_PWM registers in Adafruit lib
    }

    void PWM::sleep() {
        _pca.sleep();
    }

    void PWM::wake() {
        _pca.wakeup();
    }

    Adafruit_PWMServoDriver& PWM::raw() {
        return _pca;
    }

    // ============================= ADC (ADS1115) =============================
    // Simple blocking read, like Arduino's built-in analogRead(): starts a
    // single-shot conversion, waits for it to finish, and returns the result
    // as a percentage of kVref (0.00 - 100.00%).

    ADC::ADC() : _ads() {}

    bool ADC::init() {
        ensureWireStarted();
        bool ok = _ads.begin(I2CAddr::ADS1115, &Wire);
        if (ok) {
            _ads.setGain(_gain);
        }
        return ok;
    }

    void ADC::setGain(adsGain_t gain) {
        _gain = gain;
        _ads.setGain(_gain);
    }

    void ADC::setDataRate(uint16_t rate) {
        _ads.setDataRate(rate);
    }

    float ADC::analogRead(uint8_t channel) {
        if (channel > 3) return 0.0f;

        static const uint16_t kSingleEndedMux[4] = {
            ADS1X15_REG_CONFIG_MUX_SINGLE_0,
            ADS1X15_REG_CONFIG_MUX_SINGLE_1,
            ADS1X15_REG_CONFIG_MUX_SINGLE_2,
            ADS1X15_REG_CONFIG_MUX_SINGLE_3
        };

        _ads.startADCReading(kSingleEndedMux[channel], /*continuous=*/false);
        while (!_ads.conversionComplete()) {}

        int16_t raw = _ads.getLastConversionResults();
        float volts = _ads.computeVolts(raw);
        float percent = (volts / ADCConst::kVref) * 100.0f;
        percent = constrain(percent, 0.0f, 100.0f);

        return roundf(percent * 100.0f) / 100.0f;
    }

    Adafruit_ADS1115& ADC::raw() {
        return _ads;
    }

}
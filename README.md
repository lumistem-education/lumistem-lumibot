# LumiBOT

Thư viện Arduino điều khiển các ngoại vi trên board robot giáo dục **LumiBOT V1** (Seeed XIAO ESP32 C2): driver động cơ, GPIO mở rộng MCP23017, servo/PWM PCA9685 và ADC ADS1115.

Thư viện gói gọn phần cứng trên board thành các class:

- `DriverTrain`: điều khiển 2 động cơ DC (đi tới, lùi, rẽ trái/phải, chỉnh tốc độ từng bánh, chạy theo thời gian).
- `GPIO`: điều khiển 16 chân mở rộng qua chip MCP23017, có pull-up và interrupt.
- `Servo`: điều khiển servo qua chip PCA9685.
- `PWM`: xuất PWM 12-bit qua chip PCA9685.
- `ADC`: đọc 4 kênh analog qua chip ADS1115, trả về phần trăm theo điện áp tham chiếu.

Các chân I2C được khởi tạo tự động theo `LumiBot::Pins` (SDA 6, SCL 7).

## Cài đặt

### Arduino IDE

1. Mở **Tools → Manage Libraries...**.
2. Tìm **LumiBOT** và nhấn **Install**.
3. Nếu IDE hỏi cài các thư viện phụ thuộc, chọn **Install all**.

Các thư viện phụ thuộc được khai báo trong `library.properties` bằng trường `depends`:

- Adafruit MCP23017 Arduino Library
- Adafruit PWM Servo Driver Library
- Adafruit ADS1X15
- Adafruit BusIO

`Wire` là thư viện lõi Arduino cho I2C nên không được khai báo như một thư viện ngoài.

### Arduino CLI

Sau khi LumiBOT được xuất bản lên Arduino Library Manager:

```sh
arduino-cli lib install LumiBOT
```

Để thử bản đang phát triển chưa xuất bản, tải ZIP từ GitHub rồi cài bằng **Sketch → Include Library → Add .ZIP Library...**. Arduino IDE không tự cài thư viện phụ thuộc khi cài từ file ZIP, vì vậy cần cài chúng thủ công.

## Bắt đầu nhanh

Ví dụ sau khởi tạo driver động cơ và cho robot chạy tới với tốc độ 200/255:

```cpp
#include <LumiBot.h>

LumiBot::DriverTrain motors;

void setup() {
    Serial.begin(115200);
    motors.init();
}

void loop() {
    motors.update();
    motors.forward(200);
}
```

Các lớp cần gọi `init()` trước khi sử dụng. Với `GPIO`, `Servo`, `PWM` và `ADC`, `init()` trả về `false` nếu không tìm thấy thiết bị tương ứng trên bus I2C.

## API cơ bản

### DriverTrain — động cơ DC

```cpp
LumiBot::DriverTrain motors;
motors.init();

motors.forward(200);              // đi tới, tốc độ 0-255
motors.backward(200);             // đi lùi
motors.turnLeft(150);             // rẽ trái tại chỗ
motors.turnRight(150);            // rẽ phải tại chỗ
motors.drive(150, -150);          // tốc độ trái, phải độc lập (-255..255)
motors.leftMotor(180);            // chỉ điều khiển bánh trái
motors.rightMotor(180);           // chỉ điều khiển bánh phải
motors.stop();

motors.leftMotorTime(180, 1000);  // chạy bánh trái 1 giây rồi tự dừng
```

Các lệnh `leftMotorTime()` / `rightMotorTime()` không blocking: hãy gọi `motors.update()` đều trong `loop()` để tự dừng khi hết thời gian. `leftBusy()` và `rightBusy()` cho biết bánh xe còn đang chạy theo thời gian hay không.

Chân điều khiển mặc định trong `LumiBot::Pins`: `AIN1=4`, `AIN2=5`, `BIN1=3`, `BIN2=2`, `PWMA=9`, `PWMB=8`.

### GPIO — MCP23017

```cpp
LumiBot::GPIO gpio;
if (gpio.init()) {
    gpio.pinMode(0, OUTPUT);
    gpio.digitalWrite(0, HIGH);
    uint8_t value = gpio.digitalRead(1);
    gpio.setPullUp(1, true);
}
```

Chip MCP23017 có địa chỉ I2C `0x20`, 16 chân (0-15). Interrupt có thể cấu hình qua `enableInterrupt()` và đọc trạng thái chụp qua `readInterruptCapture()`.

### Servo — PCA9685

```cpp
LumiBot::Servo servo;
if (servo.init()) {
    servo.setFrequency(50.0f);   // tần số mặc định là 50 Hz
    servo.write(0, 90.0f);       // kênh 0, góc 0-180 độ
}
```

Dải xung được ánh xạ từ 0.5 ms đến 2.5 ms. Hãy kiểm tra lại dải an toàn với loại servo đang sử dụng.

### PWM — PCA9685

```cpp
LumiBot::PWM pwm;
if (pwm.init()) {
    pwm.setFrequency(1000.0f);   // tần số mặc định là 1000 Hz
    pwm.write(0, 2048);          // kênh 0, độ phân giải 12-bit (0-4095)
    pwm.off(0);
    pwm.allOff();
    pwm.sleep();
    pwm.wake();
}
```

Chip PCA9685 có địa chỉ I2C `0x40`, kênh 0-15.

### ADC — ADS1115

```cpp
LumiBot::ADC adc;
if (adc.init()) {
    adc.setGain(GAIN_ONE);
    float percent = adc.analogRead(0);  // kênh 0-3, trả về 0.00-100.00%
}
```

Chip ADS1115 có địa chỉ I2C `0x49`. `analogRead(channel)` trả về phần trăm điện áp so với `LumiBot::ADCConst::kVref` (mặc định 3.257 V), giới hạn trong 0-100% và làm tròn 2 chữ số thập phân. Kênh lớn hơn 3 trả về `0.0f`.

Hàm `analogRead()` là thao tác **blocking**: nó bắt đầu một lần chuyển đổi đơn và chờ đến khi hoàn tất, vì vậy tránh gọi liên tục trong các ứng dụng cần đáp ứng thời gian thực.

## Ví dụ đi kèm

- `examples/MotorTest`: đi tới, dừng, đi lùi.
- `examples/DigitalTest`: đọc/ghi chân GPIO qua MCP23017.
- `examples/ServoTest`: quét góc servo 0-180 độ.
- `examples/AnalogTest`: tăng độ sáng PWM và đọc kênh ADC 0.

## Cấu trúc thư viện

Mã nguồn nằm trong `src/`, metadata Arduino trong `library.properties`, từ khoá màu cú pháp trong `keywords.txt`, và các sketch minh họa trong `examples/` (định dạng thư viện Arduino 1.5).

## Đưa lên Arduino Library Manager

Khai báo `depends` trong `library.properties` giúp Arduino IDE/CLI tự cài các thư viện phụ thuộc khi cài LumiBOT **từ Library Manager**. Khi thư viện chưa được Arduino Registry lập chỉ mục thì chưa thể cài theo tên `LumiBOT`; cài trực tiếp ZIP có thể cần cài dependencies riêng.

Hai GitHub workflow trong `.github/workflows/`:

- `arduino-lint.yml`: kiểm tra tuân thủ đặc tả thư viện và điều kiện nộp lên Library Manager ở mỗi lần push/pull request.
- `release.yml`: khi push tag `v*`, kiểm tra tag trùng với `version` trong `library.properties`, chạy Arduino Lint và tạo GitHub release.

Quy trình phát hành và đăng ký Library Manager:

1. Tăng `version` trong `library.properties` theo semver.
2. Tạo và push tag `v<version>` (ví dụ `v1.0.0`) để kích hoạt `release.yml`.
3. Fork `arduino/library-registry`, thêm URL `https://github.com/lumistem-education/lumistem-lumibot` vào file `repositories.txt`, commit trên một nhánh mới rồi mở pull request vào `arduino/library-registry`.
4. Theo dõi pull request và xử lý các lỗi nếu Arduino Lint/bot báo về. Sau khi được merge, LumiBOT sẽ hiển thị trong Library Manager.

## Giấy phép

Phát hành theo giấy phép **MIT**. Xem chi tiết trong file `LICENSE`.

## Tác giả

- **mellivora24**
- Bảo trì bởi **LumiSTEM**

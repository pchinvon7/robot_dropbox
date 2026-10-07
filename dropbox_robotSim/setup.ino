// UI.ino - เวอร์ชันย่อ (เหลือแค่ RUN + CAL ADC)

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET    -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ตัวแปรเมนู
int selectedItem = 0;
unsigned long buttonPressTime = 0;
bool buttonWasPressed = false;
unsigned long lastBeepTime = 0;

// เมนูหลัก
const char* mainMenu[] = {"RUN", "CAL ADC"};
const int mainMenuCount = 2;

// ===================== Setup =====================
void opt_begin() {
  Serial.begin(115200);
  robot.begin();

  // I2C สำหรับ OLED
  Wire.setSDA(4);
  Wire.setSCL(5);
  Wire.begin();
  Wire.setClock(400000);

    if (!imu.begin(0x29, Wire)) {
        Serial.println("BNO055 not found");
        while (1);
    }

    imu.setLPF(0.75f);
    imu.calibrate(11, false);
    imu.resetAngles();

    Serial.println("BNO055 Ready");

  initOLED();
  pinMode(2, INPUT_PULLUP);   // ปุ่มกด
}

// ===================== OLED Init =====================
void initOLED() {
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("OLED failed - check wiring"));
    return;
  }

  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);

  String text = "PIPER";
  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  int x = (SCREEN_WIDTH - w) / 2;
  display.setCursor(x, 4);
  display.println(text);

  text = "ROBOTECH";
  display.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  x = (SCREEN_WIDTH - w) / 2;
  display.setCursor(x, 18);
  display.println(text);

  display.drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, SSD1306_WHITE);
  display.display();
  delay(1000);

  robot.playTone(3000, 70); delay(70);
  robot.playTone(3000, 70); delay(70);

  display.clearDisplay();
  display.display();
}

// ===================== ฟังก์ชันช่วย =====================
void drawMenuHeader(const char* title) {
  display.setCursor(0, 0);
  display.println(title);
}

void drawMenuItem(int y, const char* text, bool isSelected) {
  if (isSelected) {
    display.fillRect(0, y - 1, SCREEN_WIDTH, 8, SSD1306_WHITE);
    display.setTextColor(SSD1306_BLACK);
  }
  display.setCursor(4, y);
  display.print(text);
  if (isSelected) {
    display.setTextColor(SSD1306_WHITE);
  }
}

int readKnobSelection(int itemCount) {
  int raw = robot.knopRead();
  int mapped = map(raw, 0, 1023, -5, itemCount * 10 + 5);
  int index = mapped / 10;
  index = constrain(index, 0, itemCount - 1);
  return index;
}

// ===================== แสดงเมนูหลัก =====================
void showMainMenu() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  drawMenuHeader("Select Mode");

  int y = 8;
  for (int i = 0; i < mainMenuCount; i++) {
    drawMenuItem(y, mainMenu[i], (i == selectedItem));
    y += 8;
  }

  // แสดงแรงดันแบต
  float voltage = robot.getVoltage();
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(70, 0);
  display.print(voltage, 2);
  display.print(F("V"));

  display.setCursor(104, 0);
  if (voltage < 2.0f) {
    display.print(F("No Bat!"));
  } else if (voltage < 10.0f) {
    display.print(F("Low!"));
  } else {
    display.print(F("Full"));
  }

  display.display();
}

// ===================== เมนูหลัก =====================
void selectAndRunMode() {
  selectedItem = 0;
  buttonWasPressed = false;
  lastBeepTime = 0;

  while (true) {
    selectedItem = readKnobSelection(mainMenuCount);
    showMainMenu();

    bool buttonNow = (digitalRead(2) == LOW);

    // กดปุ่มครั้งแรก
    if (buttonNow && !buttonWasPressed) {
      buttonPressTime = millis();
      buttonWasPressed = true;
      lastBeepTime = 0;
    }

    // ปล่อยปุ่ม → เลือกเมนู
    if (!buttonNow && buttonWasPressed) {
      unsigned long duration = millis() - buttonPressTime;
      buttonWasPressed = false;

      if (duration < 3000) {
        if (selectedItem == 0) {          // RUN
          display.clearDisplay();
          display.setTextSize(2);
          display.setCursor(30, 8);
          display.println("RUN");
          display.display();
          delay(600);
          return;                         // ออกจากเมนูไปรันโค้ดหลัก
        }
        else if (selectedItem == 1) {     // CAL ADC
          robot.playTone(2500, 80);

          display.clearDisplay();
          display.setTextSize(1);
          display.setCursor(0, 10);
          display.println("Calibrating ADC...");
          display.display();

          robot.calibrate();

          display.clearDisplay();
          display.setCursor(20, 8);
          display.println("Calibrated!");
          display.display();
          delay(1500);
        }
      }
    }

    delay(20);
  }
}
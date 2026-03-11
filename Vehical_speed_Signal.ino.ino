   #include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// LED Pins
#define RED_LED 3
#define YELLOW_LED 4
#define GREEN_LED 5

void setup() {
    pinMode(RED_LED, OUTPUT);
    pinMode(YELLOW_LED, OUTPUT);
    pinMode(GREEN_LED, OUTPUT);

    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println(F("SSD1306 allocation failed"));
        for (;;);
    }
    display.clearDisplay();
    display.display();
}

void loop() {
    // STOP (Red LED) - Speed Limit
    digitalWrite(RED_LED, HIGH);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(GREEN_LED, LOW);
    displayMessage("20km/h", 2.5); // Font size 3
    delay(1000);

    // ALERT (Yellow LED)
    digitalWrite(RED_LED, LOW);
    digitalWrite(YELLOW_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
    displayMessage("ALERT", 3); // Font size 2
    delay(1000);

    // GO (Green LED) - School Zone
    digitalWrite(RED_LED, LOW);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    displayMessage("School", 2.5); // Font size 4
    delay(1000);
}

void displayMessage(const char *message, int textSize) {
    display.clearDisplay();
    display.setTextSize(textSize);  // Custom font size for each message
    display.setTextColor(WHITE);
    display.setCursor(25, 20);  // Centered text
    display.print(message);
    display.display();
}
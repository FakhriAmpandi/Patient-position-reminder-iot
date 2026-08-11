/************ BLYNK CONFIG ************/
#define BLYNK_TEMPLATE_ID "use your"
#define BLYNK_TEMPLATE_NAME "Patient Position Reminder"
#define BLYNK_AUTH_TOKEN "use your"

#define BLYNK_PRINT Serial

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

/************ WIFI ************/
char ssid[] = "your ssid";
char pass[] = "your pass";

/************ OLED ************/
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

/************ PIN ************/
#define RED_PIN    D3
#define GREEN_PIN  D4
#define BLUE_PIN   D5
#define BUZZER_PIN D6
#define SWITCH_PIN D7

/************ SYSTEM STATE ************/
enum SystemState { SET_MODE, RUN_MODE, ALARM_MODE };
SystemState state = SET_MODE;

/************ TIMER ************/
unsigned long startTime = 0;
unsigned long durationMs = 60000;   

/************ POSITIONS ************/
const char* positions[] = {
  "SUPINE",
  "RIGHT LATERAL",
  "LEFT LATERAL",
  "FOWLERS"
};
int posIndex = 0;

/************ RGB ************/
void setRGB(bool r, bool g, bool b) {
  digitalWrite(RED_PIN,   r ? HIGH : LOW);
  digitalWrite(GREEN_PIN, g ? HIGH : LOW);
  digitalWrite(BLUE_PIN,  b ? HIGH : LOW);
}

/************ PIEZO ALARM (PATTERN) ************/
void alarmPattern() {
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 180; j++) {
      digitalWrite(BUZZER_PIN, HIGH);
      delayMicroseconds(900);
      digitalWrite(BUZZER_PIN, LOW);
      delayMicroseconds(900);
    }
    delay(150);
  }
  delay(600);
}

/************ OLED DISPLAY ************/
void showSetMode() {
  display.clearDisplay();
  display.setCursor(0,0);
  display.println("SET MODE");
  display.print("Time: ");
  display.print(durationMs / 60000);
  display.println(" min");
  display.display();
}

void showRunMode(unsigned long remainMs) {
  display.clearDisplay();
  display.setCursor(0,0);
  display.print("Pos: ");
  display.println(positions[posIndex]);
  display.print("Remain: ");
  display.print(remainMs / 1000);
  display.println(" s");
  display.display();
}

void showAlarmMode() {
  display.clearDisplay();
  display.setCursor(0,0);
  display.println("CHANGE POSITION");
  display.print("TO: ");
  display.println(positions[posIndex]);
  display.display();
}

/************ SETUP ************/
void setup() {
  Serial.begin(9600);

  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(SWITCH_PIN, INPUT_PULLUP);

  setRGB(false,false,false);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

/************ LOOP ************/
void loop() {
  Blynk.run();

  bool switchOn = (digitalRead(SWITCH_PIN) == LOW);

  /************ SET MODE ************/
  if (state == SET_MODE) {
    int potVal = analogRead(A0);
    durationMs = map(potVal, 0, 1023, 60000UL, 300000UL); 

    setRGB(false, false, true); // BLUE
    showSetMode();

    Blynk.virtualWrite(V0, "SET MODE");
    Blynk.virtualWrite(V4, durationMs / 1000);

    if (switchOn) {
      startTime = millis();
      state = RUN_MODE;
    }
  }

  /************ RUN MODE ************/
  else if (state == RUN_MODE) {
    unsigned long elapsed = millis() - startTime;
    unsigned long remain  = (elapsed < durationMs) ? (durationMs - elapsed) : 0;

    if (remain > durationMs * 0.3) {
      setRGB(false, true, false);   // GREEN
    } else {
      setRGB(true, true, false);    // YELLOW
    }

    showRunMode(remain);

    Blynk.virtualWrite(V0, "RUNNING");
    Blynk.virtualWrite(V1, positions[posIndex]);
    Blynk.virtualWrite(V2, positions[(posIndex + 1) % 4]);
    Blynk.virtualWrite(V4, remain / 1000);

    if (elapsed >= durationMs) {
      posIndex = (posIndex + 1) % 4;
      state = ALARM_MODE;

      Blynk.logEvent(
        "alarm_event",
        String("Change position to ") + positions[posIndex]
      );
    }

    if (!switchOn) {
      state = SET_MODE;
    }
  }

  /************ ALARM MODE ************/
  else if (state == ALARM_MODE) {
    setRGB(true, false, false); // RED
    showAlarmMode();
    alarmPattern();

    Blynk.virtualWrite(V0, "ALARM");
    Blynk.virtualWrite(V1, positions[posIndex]);
    Blynk.virtualWrite(V2, positions[posIndex]);

    if (!switchOn) {
      startTime = millis();
      state = RUN_MODE;
    }
  }
}

#include <Wire.h>
#include <Servo.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ================= OLED =================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ================= SERVO =================
Servo doorServo;

// ================= BUTTONS =================
int btn1 = 6;
int btn2 = 7;
int btn3 = 8;

// ================= OUTPUTS =================
int buzzer = 12;

int led1 = 11;
int led2 = 10;
int led3 = 13;

// ================= IR SENSOR =================
int irSensor = 4;

// ================= MOTOR DRIVER =================
int IN1 = 2;
int IN2 = 3;
int ENA = 5;

// ================= VARIABLES =================
int currentFloor = 1;

// ================= SETUP =================
void setup() {

  pinMode(btn1, INPUT_PULLUP);
  pinMode(btn2, INPUT_PULLUP);
  pinMode(btn3, INPUT_PULLUP);

  pinMode(buzzer, OUTPUT);

  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);

  pinMode(irSensor, INPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);

  // motor speed (balanced)
  analogWrite(ENA, 120);

  doorServo.attach(9);
  doorServo.write(0);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (1);
  }

  welcomeScreen();
  showStatus("SYSTEM READY", currentFloor);
  floorLED(currentFloor);
}

// ================= LOOP =================
void loop() {

  if (digitalRead(btn1) == LOW) {
    delay(200);
    goToFloor(1);
  }

  if (digitalRead(btn2) == LOW) {
    delay(200);
    goToFloor(2);
  }

  if (digitalRead(btn3) == LOW) {
    delay(200);
    goToFloor(3);
  }
}

// ================= MAIN LOGIC =================
void goToFloor(int targetFloor) {

  if (targetFloor == currentFloor) return;

  beep();

  showStatus("DOOR CLOSING", currentFloor);
  doorServo.write(0);
  delay(1000);

  while (currentFloor != targetFloor) {

    if (targetFloor > currentFloor) {

      showStatus("MOVING UP", currentFloor);

      motorUp();          // FIXED DIRECTION
      delay(1300);
      motorStop();

      currentFloor++;
    }
    else {

      showStatus("MOVING DOWN", currentFloor);

      motorDown();        // FIXED DIRECTION
      delay(1300);
      motorStop();

      currentFloor--;
    }

    floorLED(currentFloor);
    beep();
    showStatus("FLOOR REACHED", currentFloor);
    delay(800);
  }

  // DOOR OPEN
  showStatus("DOOR OPEN", currentFloor);
  doorServo.write(90);
  delay(2500);

  // IR SAFETY
  while (digitalRead(irSensor) == LOW) {

    showStatus("OBSTACLE DETECTED", currentFloor);

    digitalWrite(buzzer, HIGH);
    delay(100);
    digitalWrite(buzzer, LOW);
    delay(500);
  }

  // DOOR CLOSE
  showStatus("DOOR CLOSING", currentFloor);
  doorServo.write(0);
  delay(1000);

  showStatus("WAITING...", currentFloor);
}

// ================= MOTOR (FIXED HERE) =================
void motorUp() {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
}

void motorDown() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
}

void motorStop() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
}

// ================= OLED =================
void showStatus(String text, int floor) {

  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(WHITE);

  display.setCursor(10, 0);
  display.println("SMART ELEVATOR");

  display.setTextSize(2);
  display.setCursor(25, 20);
  display.print("F:");
  display.print(floor);

  display.setTextSize(1);
  display.setCursor(10, 50);
  display.println(text);

  display.display();
}

// ================= WELCOME =================
void welcomeScreen() {

  display.clearDisplay();

  display.setTextSize(2);
  display.setCursor(15, 15);
  display.println("WELCOME");

  display.setTextSize(1);
  display.setCursor(10, 45);
  display.println("SMART ELEVATOR");

  display.display();

  delay(2000);
}

// ================= LED =================
void floorLED(int floor) {

  digitalWrite(led1, LOW);
  digitalWrite(led2, LOW);
  digitalWrite(led3, LOW);

  if (floor == 1) digitalWrite(led1, HIGH);
  if (floor == 2) digitalWrite(led2, HIGH);
  if (floor == 3) digitalWrite(led3, HIGH);
}

// ================= BUZZER =================
void beep() {

  digitalWrite(buzzer, HIGH);
  delay(120);
  digitalWrite(buzzer, LOW);
}
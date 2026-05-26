/*
Dinosaur Run Game

Hardware Requirement UNO, Analog Joystick and ST7735S

Wire Connection: 
1. ST7735S TFT + Arduino Uno
TFT Pin	Arduino Uno	Function
VCC	5V	Power
GND	GND	Ground
CS	D10	Chip Select
RESET	D8	Reset
DC or A0	D9	Data/Command select
SDA	D11	SPI Data (MOSI)
SCL	D13	SPI Clock (SCK)
LED or BLK	3.3V or 100Ω to 5V	Backlight

2.  Analog Joystick to Arduino Uno (unchanged)
Joystick Pin	Arduino Uno
GND	GND
VCC	5V
VRx	A0
VRy	A1
SW	D2

*/

#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>

// TFT Pins
#define TFT_CS   10
#define TFT_RST  8
#define TFT_DC   9

// Joystick
#define JOY_Y    A1
#define JOY_SW   2

// Display
Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

// Dino settings
int dinoX = 10;
int dinoY = 100;
int dinoHeight = 20;
int dinoWidth = 10;
int velocityY = 0;
bool isJumping = false;

// Obstacle
int obsX = 160;
int obsY = 100;
int obsW = 10;
int obsH = 20;
int gameSpeed = 3;

void setup() {
  pinMode(JOY_SW, INPUT_PULLUP);
  tft.initR(INITR_BLACKTAB);
  tft.setRotation(1);
  tft.fillScreen(ST77XX_CYAN);
  drawDino();
  drawGround();
}

void loop() {
  tft.fillRect(0, 90, 160, 70, ST77XX_CYAN); // Clear ground area

  handleJump();
  updateDino();
  updateObstacle();

  checkCollision();

  delay(30); // Adjust for speed
}

void drawDino() {
  // Clear previous frame
  tft.fillRect(dinoX - 1, dinoY - 1, dinoWidth + 4, dinoHeight + 2, ST77XX_CYAN);

  // Body
  tft.fillRect(dinoX, dinoY, dinoWidth, dinoHeight - 5, ST77XX_BLACK);

  // Legs
  tft.fillRect(dinoX, dinoY + dinoHeight - 5, 4, 5, ST77XX_BLACK);
  tft.fillRect(dinoX + 6, dinoY + dinoHeight - 5, 4, 5, ST77XX_BLACK);

  // Head
  tft.fillCircle(dinoX + dinoWidth + 2, dinoY + 3, 3, ST77XX_BLACK);

  // Eye
  tft.drawPixel(dinoX + dinoWidth + 3, dinoY + 2, ST77XX_WHITE);

  // Tail
  tft.drawLine(dinoX - 3, dinoY + 4, dinoX, dinoY + 2, ST77XX_BLACK);
}


void updateDino() {
  // Gravity
  if (isJumping) {
    velocityY += 1;
    dinoY += velocityY;
    if (dinoY >= 100) {
      dinoY = 100;
      velocityY = 0;
      isJumping = false;
    }
  }

  drawDino();
}

void handleJump() {
  int yValue = analogRead(JOY_Y);
  bool jumpPressed = digitalRead(JOY_SW) == LOW;

  if (!isJumping && (yValue < 300 || jumpPressed)) {
    isJumping = true;
    velocityY = -12;
  }
}

void drawObstacle(int x) {
  tft.fillRect(x, obsY, obsW, obsH, ST77XX_RED);
}

void updateObstacle() {
  obsX -= gameSpeed;
  if (obsX < -obsW) {
    obsX = 160 + random(20, 60);
    gameSpeed = min(gameSpeed + 1, 8);
  }
  drawObstacle(obsX);
  drawGround();
}

void drawGround() {
  tft.drawFastHLine(0, 120, 160, ST77XX_GREEN);
}

void checkCollision() {
  if (dinoX + dinoWidth > obsX && dinoX < obsX + obsW &&
      dinoY + dinoHeight > obsY) {
    gameOver();
  }
}

void gameOver() {
  tft.fillScreen(ST77XX_RED);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2);
  tft.setCursor(30, 50);
  tft.print("GAME OVER");
  delay(2000);

  // Reset game
  dinoY = 100;
  velocityY = 0;
  obsX = 160;
  gameSpeed = 3;
  tft.fillScreen(ST77XX_CYAN);
}

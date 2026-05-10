#include <Adafruit_ILI9341.h>
#include <Adafruit_GFX.h>

#define TFT_DC 7
#define TFT_CS 10
#define TFT_RST 8

#define LEFT_UP_BUTTON 4
#define LEFT_DOWN_BUTTON 2
#define RIGHT_UP_BUTTON A1
#define RIGHT_DOWN_BUTTON A3

#define SCREEN_WIDTH 240
#define SCREEN_HEIGHT 320
#define BALL_SIZE 5
#define PADDLE_WIDTH 52
#define PADDLE_HEIGHT 5
#define BALL_SPEED 5
#define PADDLE_SPEED 5

Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);

int ballX = SCREEN_WIDTH / 2;
int ballY = SCREEN_HEIGHT / 2;
int ballVelX = BALL_SPEED;
int ballVelY = BALL_SPEED;
int topPaddleX = SCREEN_WIDTH / 2 - PADDLE_WIDTH / 2;
int bottomPaddleX = SCREEN_WIDTH / 2 - PADDLE_WIDTH / 2;
int topScore = 0;
int bottomScore = 0;

void setup() {
  pinMode(LEFT_UP_BUTTON, INPUT_PULLUP);
  pinMode(LEFT_DOWN_BUTTON, INPUT_PULLUP);
  pinMode(RIGHT_UP_BUTTON, INPUT_PULLUP);
  pinMode(RIGHT_DOWN_BUTTON, INPUT_PULLUP);

  tft.begin();
  tft.setRotation(3);
  tft.fillScreen(ILI9341_BLACK);
}

void loop() {
  updateGameState();
  drawDisplay();
  delay(10);
}

void updateGameState() {
  ballX += ballVelX;
  ballY += ballVelY;

  // Check for collision with top paddle
  if (ballY <= PADDLE_HEIGHT && ballX >= topPaddleX && ballX <= topPaddleX + PADDLE_WIDTH) {
    ballVelY = BALL_SPEED;
  }

  // Check for collision with bottom paddle
  if (ballY >= SCREEN_HEIGHT - PADDLE_HEIGHT - BALL_SIZE && ballX >= bottomPaddleX && ballX <= bottomPaddleX + PADDLE_WIDTH) {
    ballVelY = -BALL_SPEED;
  }

  // Check for collision with left or right wall
  if (ballX <= 0 || ballX >= SCREEN_WIDTH - BALL_SIZE) {
    ballVelX = -ballVelX;
  }

  // Check for ball going out of bounds
  if (ballX <= 0) {
    bottomScore++;
    resetGame();
  } else if (ballY >= SCREEN_HEIGHT - BALL_SIZE) {
    topScore++;
    resetGame();
  }

  // Update paddle positions based on button input
  if (digitalRead(LEFT_UP_BUTTON) == LOW && topPaddleX > 0) {
    topPaddleX -= PADDLE_SPEED;
  } else if (digitalRead(LEFT_DOWN_BUTTON) == LOW && topPaddleX < SCREEN_WIDTH - PADDLE_WIDTH) {
    topPaddleX += PADDLE_SPEED;
  }

  if (digitalRead(RIGHT_UP_BUTTON) == LOW && bottomPaddleX > 0) {
    bottomPaddleX -= PADDLE_SPEED;
  } else if (digitalRead(RIGHT_DOWN_BUTTON) == LOW && bottomPaddleX < SCREEN_WIDTH - PADDLE_WIDTH) {
    bottomPaddleX += PADDLE_SPEED;
  }
}

void drawDisplay() {
  tft.fillRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, ILI9341_BLACK);

  // Draw ball
  tft.fillCircle(ballX, ballY, BALL_SIZE, ILI9341_WHITE);

  // Draw top paddle
  tft.fillRect(topPaddleX, 0, PADDLE_WIDTH, PADDLE_HEIGHT, ILI9341_WHITE);

  // Draw bottom paddle
  tft.fillRect(bottomPaddleX, SCREEN_HEIGHT - PADDLE_HEIGHT, PADDLE_WIDTH, PADDLE_HEIGHT, ILI9341_WHITE);

  // Draw score
  tft.setTextSize(2);
  tft.setTextColor(ILI9341_WHITE);
  tft.setCursor(10, SCREEN_HEIGHT / 2 - 20);
  tft.print(topScore);
  tft.setCursor(10, -(SCREEN_HEIGHT / 2 + 10));
  tft.print(bottomScore);
}

void resetGame() {
  ballX = SCREEN_WIDTH / 2;
  ballY = SCREEN_HEIGHT / 2;
  ballVelX = BALL_SPEED;
  ballVelY = BALL_SPEED;
  topPaddleX = SCREEN_WIDTH / 2 - PADDLE_WIDTH / 2;
  bottomPaddleX = SCREEN_WIDTH / 2 - PADDLE_WIDTH / 2;
}

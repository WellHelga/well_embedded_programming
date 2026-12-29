#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

const uint8_t TFT_CS = 10;
const uint8_t TFT_DC = 9;
const uint8_t TFT_RST = 8;

const uint8_t CELL_SIZE = 11;
const uint8_t GRID_COLS = 26;
const uint8_t GRID_ROWS = 18;
const int OFFSET_X = 6;
const int OFFSET_Y = 22;

const uint8_t MAX_SNAKE_LEN = 100;
const uint8_t MAX_LEVEL = 15;

const uint8_t PIN_UP = 2;
const uint8_t PIN_DOWN = 3;
const uint8_t PIN_LEFT = 4;
const uint8_t PIN_RIGHT = 5;
const uint8_t PIN_PAUSE = 6;
const uint8_t PIN_BUZZER = 7;
const uint8_t PIN_RESTART = 0;

const uint16_t TIMER_OCR[16] = {0, 7811, 6561, 5467, 4530, 14999, 12499, 10311, 8436, 6874, 22499, 18749, 15499, 12999, 10999, 8999};

enum Direction { DIR_NONE, DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT };
enum GameState { STATE_SPLASH, STATE_PLAY, STATE_PAUSE, STATE_GAMEOVER };

volatile bool upIrqFlag = false;
volatile unsigned long lastUpIrqUs = 0;

void upInterrupt() {
  unsigned long nowUs = micros();
  if (nowUs - lastUpIrqUs >= 50000UL) {
    lastUpIrqUs = nowUs;
    upIrqFlag = true;
  }
}
class Screen {
private:
  Adafruit_ILI9341 tft;

public:
  Screen() : tft(TFT_CS, TFT_DC, TFT_RST) {}

  void init() {
    tft.begin();
    tft.setSPISpeed(8000000);
    tft.setRotation(1);
    drawField();
  }
  void drawField() {
    tft.fillScreen(ILI9341_BLACK);
    tft.drawRect(OFFSET_X - 1, OFFSET_Y - 1, GRID_COLS * CELL_SIZE + 2, GRID_ROWS * CELL_SIZE + 2, ILI9341_WHITE);
  }
  void drawCell(uint8_t col, uint8_t row, uint16_t color) {
    tft.fillRect(OFFSET_X + col * CELL_SIZE + 1, OFFSET_Y + row * CELL_SIZE + 1, CELL_SIZE - 2, CELL_SIZE - 2, color);
  }
  void drawScoreAndLevel(uint16_t score, uint8_t level) {
    int y = OFFSET_Y + GRID_ROWS * CELL_SIZE + 6;
    tft.fillRect(0, y, 320, 18, ILI9341_BLACK);
    tft.setTextColor(ILI9341_WHITE);
    tft.setTextSize(2);
    tft.setCursor(OFFSET_X + 8, y);
    tft.print("Score:");
    tft.print(score);
    tft.print(" Lvl:");
    tft.print(level);
  }
  void drawMessage(const char* text) {
    int boxW = GRID_COLS * CELL_SIZE;
    int boxH = 34;
    int boxY = OFFSET_Y + (GRID_ROWS * CELL_SIZE - boxH) / 2;
    int textX = OFFSET_X + (boxW - (int)strlen(text) * 12) / 2;
    int textY = boxY + (boxH - 16) / 2;

    tft.fillRect(OFFSET_X, boxY, boxW, boxH, ILI9341_BLACK);
    tft.drawRect(OFFSET_X, boxY, boxW, boxH, ILI9341_WHITE);
    tft.setTextColor(ILI9341_WHITE);
    tft.setTextSize(2);
    tft.setCursor(textX, textY);
    tft.print(text);
  }
};
class Controls {
private:
  unsigned long lastDirTime = 0;
  unsigned long lastPauseTime = 0;
  unsigned long lastRestartTime = 0;
  bool prevDownLow = false;
  bool prevLeftLow = false;
  bool prevRightLow = false;
  bool prevPauseLow = false;
  bool prevRestartLow = false;

public:
  void init() {
    pinMode(PIN_UP, INPUT_PULLUP);
    pinMode(PIN_DOWN, INPUT_PULLUP);
    pinMode(PIN_LEFT, INPUT_PULLUP);
    pinMode(PIN_RIGHT, INPUT_PULLUP);
    pinMode(PIN_PAUSE, INPUT_PULLUP);
    pinMode(PIN_RESTART, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(PIN_UP), upInterrupt, FALLING);
    syncStates();
  }
  void syncStates() {
    noInterrupts();
    upIrqFlag = false;
    interrupts();
    prevDownLow = (digitalRead(PIN_DOWN) == LOW);
    prevLeftLow = (digitalRead(PIN_LEFT) == LOW);
    prevRightLow = (digitalRead(PIN_RIGHT) == LOW);
    prevPauseLow = (digitalRead(PIN_PAUSE) == LOW);
    prevRestartLow = (digitalRead(PIN_RESTART) == LOW);
  }
  Direction readDirection() {
    noInterrupts();
    bool upTriggered = upIrqFlag;
    upIrqFlag = false;
    interrupts();

    bool downLow = (digitalRead(PIN_DOWN) == LOW);
    bool leftLow = (digitalRead(PIN_LEFT) == LOW);
    bool rightLow = (digitalRead(PIN_RIGHT) == LOW);
    unsigned long now = millis();

    Direction dir = DIR_NONE;
    if (now - lastDirTime >= 45) {
      if (upTriggered) dir = DIR_UP;
      else if (downLow && !prevDownLow) dir = DIR_DOWN;
      else if (leftLow && !prevLeftLow) dir = DIR_LEFT;
      else if (rightLow && !prevRightLow) dir = DIR_RIGHT;

      if (dir != DIR_NONE) lastDirTime = now;
    }
    prevDownLow = downLow;
    prevLeftLow = leftLow;
    prevRightLow = rightLow;
    return dir;
  }
  bool isPausePressed() {
    bool pauseLow = (digitalRead(PIN_PAUSE) == LOW);
    unsigned long now = millis();
    bool triggered = false;

    if (pauseLow && !prevPauseLow && (now - lastPauseTime >= 220)) {
      triggered = true;
      lastPauseTime = now;
    }
    prevPauseLow = pauseLow;
    return triggered;
  }
  bool isRestartPressed() {
    bool rstLow = (digitalRead(PIN_RESTART) == LOW);
    unsigned long now = millis();
    bool triggered = false;

    if (rstLow && !prevRestartLow && (now - lastRestartTime >= 220)) {
      triggered = true;
      lastRestartTime = now;
    }
    prevRestartLow = rstLow;
    return triggered;
  }
};
class SnakeGame {
private:
  uint8_t snakeX[MAX_SNAKE_LEN];
  uint8_t snakeY[MAX_SNAKE_LEN];
  uint8_t snakeLen;
  uint8_t foodX;
  uint8_t foodY;
  uint8_t level;
  uint16_t score;
  Direction currentDir;
  Direction nextDir;
  bool turnQueuedThisStep;
  GameState gameState;
  volatile bool timerTick;

  uint8_t prescalerBitsForLevel(uint8_t lvl) {
    if (lvl <= 4) return (1 << CS12) | (1 << CS10);
    if (lvl <= 9) return (1 << CS12);
    return (1 << CS11) | (1 << CS10);
  }
  void setupTimer(uint8_t currentLevel) {
    if (currentLevel > MAX_LEVEL) currentLevel = MAX_LEVEL;
    noInterrupts();
    TCCR1A = 0;
    TCCR1B = (1 << WGM12) | prescalerBitsForLevel(currentLevel);
    TCNT1 = 0;
    OCR1A = TIMER_OCR[currentLevel];
    TIMSK1 |= (1 << OCIE1A);
    timerTick = false;
    interrupts();
  }
  void stopTimer() {
    noInterrupts();
    TIMSK1 &= ~(1 << OCIE1A);
    timerTick = false;
    interrupts();
  }
  bool isSnakeCell(int x, int y, uint8_t startIdx = 0) {
    for (uint8_t i = startIdx; i < snakeLen; i++) {
      if (snakeX[i] == x && snakeY[i] == y) return true;
    }
    return false;
  }
  bool isOppositeDir(Direction a, Direction b) {
    return (a == DIR_UP && b == DIR_DOWN) || (a == DIR_DOWN && b == DIR_UP) ||
           (a == DIR_LEFT && b == DIR_RIGHT) || (a == DIR_RIGHT && b == DIR_LEFT);
  }
  void placeFood() {
    do {
      foodX = random(GRID_COLS);
      foodY = random(GRID_ROWS);
    } while (isSnakeCell(foodX, foodY));
  }
  void redrawGame(Screen& screen) {
    screen.drawField();
    for (uint8_t i = 0; i < snakeLen; i++) {
      screen.drawCell(snakeX[i], snakeY[i], ILI9341_GREEN);
    }
    screen.drawCell(foodX, foodY, ILI9341_RED);
    screen.drawScoreAndLevel(score, level);
  }
  void startNewGame(Screen& screen) {
    snakeLen = 3;
    score = 0;
    level = 1;
    currentDir = nextDir = DIR_RIGHT;
    turnQueuedThisStep = false;

    uint8_t startX = random(2, GRID_COLS - snakeLen - 2);
    uint8_t startY = random(1, GRID_ROWS - 1);
    for (uint8_t i = 0; i < snakeLen; i++) {
      snakeX[i] = startX + i;
      snakeY[i] = startY;
    }
    placeFood();
    redrawGame(screen);
    setupTimer(level);
    gameState = STATE_PLAY;
  }
  void makeStep(Screen& screen) {
    currentDir = nextDir;
    turnQueuedThisStep = false;

    int nextX = snakeX[snakeLen - 1];
    int nextY = snakeY[snakeLen - 1];
    if (currentDir == DIR_UP) nextY--;
    else if (currentDir == DIR_DOWN) nextY++;
    else if (currentDir == DIR_LEFT) nextX--;
    else if (currentDir == DIR_RIGHT) nextX++;

    bool ateFood = (nextX == foodX && nextY == foodY);
    bool willGrow = ateFood && (snakeLen < MAX_SNAKE_LEN);

    if (nextX < 0 || nextX >= GRID_COLS || nextY < 0 || nextY >= GRID_ROWS ||
        isSnakeCell(nextX, nextY, willGrow ? 0 : 1)) {
      stopTimer();
      gameState = STATE_GAMEOVER;
      tone(PIN_BUZZER, 180, 300);
      screen.drawMessage("GAME OVER");
      return;
    }
    if (willGrow) {
      snakeLen++;
    } else {
      screen.drawCell(snakeX[0], snakeY[0], ILI9341_BLACK);
      for (uint8_t i = 0; i < snakeLen - 1; i++) {
        snakeX[i] = snakeX[i + 1];
        snakeY[i] = snakeY[i + 1];
      }
    }
    snakeX[snakeLen - 1] = nextX;
    snakeY[snakeLen - 1] = nextY;
    screen.drawCell(nextX, nextY, ILI9341_GREEN);

    if (ateFood) {
      score++;
      tone(PIN_BUZZER, 1000, 60);

      uint8_t newLevel = score / 2 + 1;
      if (newLevel > MAX_LEVEL) newLevel = MAX_LEVEL;
      if (newLevel != level) {
        level = newLevel;
        setupTimer(level);
        tone(PIN_BUZZER, 1320, 120);
      }
      placeFood();
      screen.drawCell(foodX, foodY, ILI9341_RED);
    }
    screen.drawScoreAndLevel(score, level);
  }
public:
  void init(Screen& screen) {
    randomSeed(analogRead(A0) ^ micros());
    pinMode(PIN_BUZZER, OUTPUT);
    score = 0;
    level = 1;
    turnQueuedThisStep = false;
    gameState = STATE_SPLASH;
    stopTimer();
    screen.drawMessage("PRESS KEY");
  }
  void onTimerTick() {
    timerTick = true;
  }
  void update(Screen& screen, Controls& controls) {
    bool rstEdge = controls.isRestartPressed();
    bool pauseEdge = controls.isPausePressed();
    Direction dir = controls.readDirection();

    if (rstEdge) {
      controls.syncStates();
      startNewGame(screen);
      return;
    }
    if (pauseEdge) {
      if (gameState == STATE_PLAY) {
        stopTimer();
        gameState = STATE_PAUSE;
        controls.syncStates();
        screen.drawMessage("PAUSED");
      } else if (gameState == STATE_PAUSE) {
        gameState = STATE_PLAY;
        turnQueuedThisStep = false;
        controls.syncStates();
        redrawGame(screen);
        setupTimer(level);
      }
      return;
    }
    if (gameState == STATE_SPLASH && dir != DIR_NONE) {
      startNewGame(screen);
      return;
    }
    if (gameState == STATE_PLAY) {
      if (!turnQueuedThisStep && dir != DIR_NONE && !isOppositeDir(dir, currentDir)) {
        nextDir = dir;
        turnQueuedThisStep = true;
      }
      if (timerTick) {
        timerTick = false;
        makeStep(screen);
      }
    }
  }
};
Screen screen;
Controls controls;
SnakeGame game;

ISR(TIMER1_COMPA_vect) {
  game.onTimerTick();
}
void setup() {
  screen.init();
  controls.init();
  game.init(screen);
}
void loop() {
  game.update(screen, controls);
}
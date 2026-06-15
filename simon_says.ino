#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <EEPROM.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int BUTTON_PINS[4] = {2, 3, 4, 5};
const int LED_PINS[4]    = {8, 9, 10, 11};
const int BUZZER_PIN     = 12;
const int TONES[4] = {659, 440, 330, 523};   // UP, DOWN, LEFT, RIGHT (A minor)

const int MAX_SEQUENCE = 50;
const int WIN_ROUND    = 15;
int sequence[MAX_SEQUENCE];
int sequenceLength = 0;

const int STATE_IDLE      = 0;
const int STATE_SHOW      = 1;
const int STATE_INPUT     = 2;
const int STATE_GAME_OVER = 3;

int gameState = STATE_IDLE;
int inputIndex = 0;
int lastButtonStates[4] = {HIGH, HIGH, HIGH, HIGH};

int highScore = 0;
const int HS_ADDR = 0;

// --- Forward declarations ---
void showSequence();
void startNewGame();
void gameOver();
void winGame();

// --- Setup ---
void setup() {
  for (int i = 0; i < 4; i++) {
    pinMode(BUTTON_PINS[i], INPUT_PULLUP);
    pinMode(LED_PINS[i], OUTPUT);
  }
  pinMode(BUZZER_PIN, OUTPUT);

  lcd.init();
  lcd.backlight();

  highScore = EEPROM.read(HS_ADDR);
  if (highScore > MAX_SEQUENCE) highScore = 0;   // чисти боклука при първо пускане

  randomSeed(analogRead(A5));

  // startup jingle
  tone(BUZZER_PIN, 330, 150); delay(200);
  tone(BUZZER_PIN, 440, 150); delay(200);
  tone(BUZZER_PIN, 659, 300); delay(400);

  showIdleScreen();
}

// --- Screen helpers ---
void showIdleScreen() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(" SIMON SAYS");
  lcd.setCursor(0, 1);
  lcd.print("High: ");
  lcd.print(highScore);
}

// --- Tone / LED flash ---
void playTone(int index, int dur) {
  digitalWrite(LED_PINS[index], HIGH);
  tone(BUZZER_PIN, TONES[index], dur);
  delay(dur + 100);
  digitalWrite(LED_PINS[index], LOW);
  delay(80);
}

// --- Sequence display ---
void showSequence() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Watch! Round ");
  lcd.print(sequenceLength);

  delay(800);

  // скоростта расте: всеки рунд маха по 25мс, минимум 150мс
  int dur = max(150, 400 - (sequenceLength - 1) * 25);

  for (int i = 0; i < sequenceLength; i++) {
    playTone(sequence[i], dur);
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Your turn!");
  lcd.setCursor(0, 1);
  lcd.print("Score: ");
  lcd.print(sequenceLength - 1);
}

// --- Game flow ---
void addNewStep() {
  sequence[sequenceLength] = random(0, 4);
  sequenceLength++;
}

void startNewGame() {
  sequenceLength = 0;
  inputIndex = 0;
  addNewStep();
  gameState = STATE_SHOW;
  showSequence();
  gameState = STATE_INPUT;
}

void gameOver() {
  gameState = STATE_GAME_OVER;

  int finalScore = sequenceLength - 1;
  if (finalScore > highScore) {
    highScore = finalScore;
    EEPROM.write(HS_ADDR, highScore);   // пишем САМО при нов рекорд (пести EEPROM)
  }

  // losing sweep
  for (int freq = 400; freq > 100; freq -= 20) {
    tone(BUZZER_PIN, freq, 50);
    delay(50);
  }
  noTone(BUZZER_PIN);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("GAME OVER!");
  lcd.setCursor(0, 1);
  lcd.print("Score:");
  lcd.print(finalScore);
  lcd.print(" Hi:");
  lcd.print(highScore);

  delay(2000);
  lcd.setCursor(0, 1);
  lcd.print("Press to retry   ");
}

void winGame() {
  gameState = STATE_GAME_OVER;

  int finalScore = sequenceLength;
  if (finalScore > highScore) {
    highScore = finalScore;
    EEPROM.write(HS_ADDR, highScore);
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("YOU WIN!");
  lcd.setCursor(0, 1);
  lcd.print("Score:");
  lcd.print(finalScore);
  lcd.print(" Hi:");
  lcd.print(highScore);

  // победна мелодия — възходяща
  int win[] = {523, 587, 659, 784, 880, 1047};   // C D E G A C
  for (int i = 0; i < 6; i++) {
    for (int j = 0; j < 4; j++) digitalWrite(LED_PINS[j], HIGH);
    tone(BUZZER_PIN, win[i], 200);
    delay(220);
    for (int j = 0; j < 4; j++) digitalWrite(LED_PINS[j], LOW);
    delay(60);
  }
  noTone(BUZZER_PIN);

  delay(1500);
  lcd.setCursor(0, 1);
  lcd.print("Press to retry   ");
}

// --- Button handler ---
void handleButton(int index) {
  if (gameState == STATE_IDLE || gameState == STATE_GAME_OVER) {
    startNewGame();
    return;
  }

  playTone(index, 200);

  if (gameState == STATE_INPUT) {
    if (sequence[inputIndex] == index) {
      inputIndex++;

      if (inputIndex >= sequenceLength) {
        // победа на рунд 15
        if (sequenceLength >= WIN_ROUND) {
          winGame();
          return;
        }
        delay(500);
        addNewStep();
        inputIndex = 0;
        gameState = STATE_SHOW;
        showSequence();
        gameState = STATE_INPUT;
      }
    } else {
      gameOver();
    }
  }
}

// --- Main loop ---
void loop() {
  for (int i = 0; i < 4; i++) {
    int state = digitalRead(BUTTON_PINS[i]);

    if (lastButtonStates[i] == HIGH && state == LOW) {
      handleButton(i);
    }

    lastButtonStates[i] = state;
  }
}
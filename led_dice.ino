/*
 * Digital LED Dice with Piezo Buzzer (Arduino Uno - Wokwi / Tinkercad)
 *
 * Implements a 7-LED dice display with a push button to roll and a piezo
 * buzzer for roll-tick and result audio feedback, using standard C RNG
 * functions (srand / rand from <stdlib.h>).
 *
 * Physical 7-LED Dice Layout:
 *   (TL) [ ] (TR)     TL = Pin 2,  TR = Pin 6
 *   (ML) (C) (MR)     ML = Pin 3,  C  = Pin 5,  MR = Pin 7
 *   (BL) [ ] (BR)     BL = Pin 4,  BR = Pin 8
 *
 * Other Connections:
 *   - Push Button : Pin 9 to GND (uses internal pull-up resistor)
 *   - Piezo Buzzer: Pin 10 (+) to GND (-)
 */

#include <stdint.h>
#include <stdlib.h>

#define NUM_LEDS          7
#define BUTTON_PIN        9
#define BUZZER_PIN        10
#define ENTROPY_PIN       A0

#define DEBOUNCE_DELAY_MS 50UL
#define ROLL_STEPS        8

/* LED pin order matches bit positions 0..6 in DICE_PATTERNS */
static const uint8_t LED_PINS[NUM_LEDS] = {
  2, /* Bit 0: Top-Left     (TL) */
  3, /* Bit 1: Middle-Left  (ML) */
  4, /* Bit 2: Bottom-Left  (BL) */
  5, /* Bit 3: Center       (C)  */
  6, /* Bit 4: Top-Right    (TR) */
  7, /* Bit 5: Middle-Right (MR) */
  8  /* Bit 6: Bottom-Right (BR) */
};

/*
 * 7-bit face masks for values 1 through 6:
 *   Bit layout: [6:BR][5:MR][4:TR][3:C][2:BL][1:ML][0:TL]
 */
static const uint8_t DICE_PATTERNS[6] = {
  0x08, /* Face 1: C                      (0b0001000) */
  0x41, /* Face 2: TL, BR                 (0b1000001) */
  0x49, /* Face 3: TL, C, BR              (0b1001001) */
  0x55, /* Face 4: TL, BL, TR, BR         (0b1010101) */
  0x5D, /* Face 5: TL, BL, C, TR, BR      (0b1011101) */
  0x77  /* Face 6: TL, ML, BL, TR, MR, BR (0b1110111) */
};

static uint8_t rngSeeded = 0;

/* Lights the LEDs corresponding to dice face 1..6, or 0 to turn all LEDs off. */
void displayFace(uint8_t face) {
  uint8_t pattern = 0x00;

  if (face >= 1 && face <= 6) {
    pattern = DICE_PATTERNS[face - 1];
  }

  for (uint8_t i = 0; i < NUM_LEDS; i++) {
    uint8_t state = (pattern & (1U << i)) ? HIGH : LOW;
    digitalWrite(LED_PINS[i], state);
  }
}

/* Generates a uniform random dice face from 1 to 6 using standard C rand(). */
uint8_t randomDiceFace(void) {
  return (uint8_t)((rand() % 6) + 1);
}

/*
 * Seeds the C PRNG using floating analog noise combined with the exact
 * microsecond timestamp of the user's first button press so rolls vary
 * reliably even in circuit simulators.
 */
void seedRandomOnFirstRoll(void) {
  if (!rngSeeded) {
    unsigned int seed = (unsigned int)analogRead(ENTROPY_PIN) ^ (unsigned int)micros();
    srand(seed);
    rngSeeded = 1;
  }
}

/* Plays a quick visual + audio check at power-on. */
void playStartupSelfTest(void) {
  displayFace(1);
  tone(BUZZER_PIN, 660, 80);
  delay(120);
  displayFace(6);
  tone(BUZZER_PIN, 880, 100);
  delay(180);
  displayFace(0);
}

/* Plays a decelerating roll animation with piezo click feedback. */
void playRollAnimation(void) {
  uint8_t prevFace = 0;

  for (uint8_t step = 0; step < ROLL_STEPS; step++) {
    uint8_t tempFace = randomDiceFace();
    while (tempFace == prevFace) {
      tempFace = randomDiceFace();
    }
    prevFace = tempFace;

    displayFace(tempFace);
    tone(BUZZER_PIN, 450 + (step * 45), 25);
    delay(60 + (step * 15));
  }
}

/* Plays a short confirmation chime when the final face lands. */
void playResultChime(uint8_t face) {
  uint16_t baseFreq = 784 + ((uint16_t)face * 40);
  tone(BUZZER_PIN, baseFreq, 80);
  delay(95);
  tone(BUZZER_PIN, baseFreq + 260, 160);
  delay(170);
  noTone(BUZZER_PIN);
}

/* Executes one full dice roll and displays the final random face. */
void rollDice(void) {
  seedRandomOnFirstRoll();
  playRollAnimation();

  uint8_t result = randomDiceFace();
  displayFace(result);

  Serial.print("Rolled: ");
  Serial.println(result);

  playResultChime(result);
}

/* Returns 1 once per debounced falling edge (press) on the roll button. */
uint8_t isButtonPressed(void) {
  static uint8_t lastStableState = HIGH;
  static uint8_t lastRawState = HIGH;
  static unsigned long lastDebounceTime = 0;

  uint8_t rawState = (uint8_t)digitalRead(BUTTON_PIN);

  if (rawState != lastRawState) {
    lastDebounceTime = millis();
    lastRawState = rawState;
  }

  if ((millis() - lastDebounceTime) >= DEBOUNCE_DELAY_MS) {
    if (rawState != lastStableState) {
      lastStableState = rawState;
      if (lastStableState == LOW) {
        return 1;
      }
    }
  }

  return 0;
}

void setup(void) {
  for (uint8_t i = 0; i < NUM_LEDS; i++) {
    pinMode(LED_PINS[i], OUTPUT);
    digitalWrite(LED_PINS[i], LOW);
  }

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);

  Serial.begin(9600);
  Serial.println("Digital LED Dice ready. Press the button to roll!");

  /* Initial seed from floating analog pin; refined with micros() on first press */
  srand((unsigned int)analogRead(ENTROPY_PIN));

  playStartupSelfTest();
}

void loop(void) {
  if (isButtonPressed()) {
    rollDice();
  }
}


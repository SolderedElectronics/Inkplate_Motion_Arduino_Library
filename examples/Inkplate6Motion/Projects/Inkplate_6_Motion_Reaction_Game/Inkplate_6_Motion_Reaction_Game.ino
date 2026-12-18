/**
 **************************************************
 * @file        Inkplate_6_Motion_Reaction_Game.ino
 * @brief       A reaction game on the Inkplate 6MOTION: press WAKE to start,
 *              wait for both LEDs to light up, then press WAKE again as fast
 *              as you can. The screen shows your time in milliseconds and your
 *              best time. A press before the LEDs light up counts as too
 *              early.
 *
 * @details     Connection: None, the button, the LEDs and the screen are on
 *              the board. Power and upload over USB-C.
 *
 * Requirements:
 * - Board:      Soldered Inkplate 6MOTION
 * - Hardware:   Inkplate 6MOTION, USB cable
 * - Extra:      None
 * - Serial:     Not required
 *
 * How to use:
 * 1) In Boards Manager -> Inkplate MOTION Boards, select "Soldered Inkplate
 *    6MOTION" from Tools -> Board.
 * 2) Upload the sketch to Inkplate 6MOTION.
 * 3) The sketch runs as described above.
 *
 * @note        Inkplate 6MOTION advanced manual:
 *              https://learn.soldered.com/inkplate-6motion-advanced/
 * @note        Want to learn more about Inkplate? Visit
 *              https://docs.soldered.com/inkplate/
 * @note        Looking to get support? Write on our community forum:
 *              https://community.soldered.com/
 *
 * @author      Borna Zelenika @ soldered.com
 * @date        2026-12-18
 * @license     GNU GPL V3
 **************************************************/

// Next 3 lines are a precaution, you can ignore those, and the example would also work without them
#ifndef BOARD_INKPLATE6_MOTION
#error "Wrong board selection for this example, please select Soldered Inkplate 6MOTION in the boards menu."
#endif

// Pull in the Inkplate library
#include <InkplateMotion.h>

// The font from T1
#include "SourceSans3_24.h"

// The object that stands for the screen
Inkplate display;

// The best time so far in milliseconds, 0 until the first round
unsigned long bestTime = 0;

// Prints text in the middle of the screen, across. getTextBounds() measures the text first.
void printCentred(const char *text, int y) {
  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  display.setCursor((1024 - w) / 2, y);
  display.print(text);
}

// Shows a big line and a small line under it, with a partial update
void showScreen(const char *big, const char *small) {
  display.clearDisplay();
  display.setTextSize(4);
  printCentred(big, 300);
  display.setTextSize(2);
  printCentred(small, 480);
  display.partialUpdate(true);
}

// Both LEDs white when on is true, off when it is false
void setLeds(bool on) {
  int level = on ? 255 : 0;
  display.led.setPixelColor(0, level, level, level);
  display.led.setPixelColor(1, level, level, level);
  display.led.show();
}

// Waits until WAKE is pressed and let go again
void waitForWake() {
  while (digitalRead(INKPLATE_WAKE) == HIGH) {
    delay(1);
  }
  while (digitalRead(INKPLATE_WAKE) == LOW) {
    delay(1);
  }
}

// setup() runs once, right after the board powers on or resets
void setup() {
  Serial.begin(115200);
  display.begin(INKPLATE_BLACKWHITE);
  display.setFont(&SourceSans3_24);
  display.setTextColor(BLACK);
  pinMode(INKPLATE_WAKE, INPUT_PULLUP);

  // The LEDs have their own power switch, as in T11
  display.peripheralState(INKPLATE_PERIPHERAL_WS_LED, true);
  display.led.begin();
  setLeds(false);

  display.clearDisplay();
  display.display(true);
  display.setFullUpdateTreshold(29);
  showScreen("Reaction game", "Press WAKE to start");
}

// loop() runs over and over: one round each time
void loop() {
  waitForWake();

  // How long you pressed WAKE for is different every time, so it makes a good start for random()
  randomSeed(micros());

  // Wait a random 2 to 5 seconds. A press during the wait is too early.
  showScreen("Get ready", "Press WAKE when the LEDs light up");
  unsigned long waitTime = random(2000, 5000);
  unsigned long waitStart = millis();
  bool tooEarly = false;
  while (millis() - waitStart < waitTime) {
    if (digitalRead(INKPLATE_WAKE) == LOW) {
      tooEarly = true;
      break;
    }
  }

  if (tooEarly) {
    // Wait for the button to be let go, so the same press does not start the next round
    while (digitalRead(INKPLATE_WAKE) == LOW) {
      delay(1);
    }
    showScreen("Too early!", "Press WAKE to try again");
    return;
  }

  // The LEDs are the signal. The screen stays as it is, because a screen update takes longer
  // than a fast reaction, and the clock starts the moment the LEDs light up.
  setLeds(true);
  unsigned long lightTime = millis();
  while (digitalRead(INKPLATE_WAKE) == HIGH) {
  }
  unsigned long reaction = millis() - lightTime;
  setLeds(false);
  while (digitalRead(INKPLATE_WAKE) == LOW) {
    delay(1);
  }

  // A new best time, or the first round
  if (bestTime == 0 || reaction < bestTime) {
    bestTime = reaction;
  }

  char big[24];
  char small[48];
  sprintf(big, "%lu ms", reaction);
  sprintf(small, "Best: %lu ms.  Press WAKE to play again", bestTime);
  showScreen(big, small);
}

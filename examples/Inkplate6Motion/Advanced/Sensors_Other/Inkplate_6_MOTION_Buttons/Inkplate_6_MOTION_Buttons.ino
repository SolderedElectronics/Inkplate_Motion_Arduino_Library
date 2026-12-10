/**
 **************************************************
 * @file        Inkplate_6_MOTION_Buttons.ino
 * @brief       Count the presses of the three buttons on the Inkplate 6MOTION and
 *              show the counts on the screen.
 *
 * @details     Connection: none, the buttons and the screen are on the board.
 *              Power and upload over USB-C.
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
 * @note        Quick start guide:
 *              https://docs.soldered.com/inkplate/6motion/quick-start-guide/
 * @note        Want to learn more about Inkplate? Visit
 *              https://docs.soldered.com/inkplate/
 * @note        Looking to get support? Write on our community forum:
 *              https://community.soldered.com/
 *
 * @author      Borna Zelenika @ soldered.com
 * @date        2026-12-09
 * @license     GNU GPL V3
 **************************************************/

// Next 3 lines are a precaution, you can ignore those, and the example would also work without them
#ifndef BOARD_INKPLATE6_MOTION
#error "Wrong board selection for this example, please select Soldered Inkplate 6MOTION in the boards menu."
#endif

// Pull in the Inkplate library, then the font file that sits next to this sketch
#include <InkplateMotion.h>
#include "SourceSans3_24.h"

// The object that stands for the screen
Inkplate display;

// The three buttons, their names on the screen, and how often each one was pressed
const int buttonPins[3] = {INKPLATE_USER1, INKPLATE_USER2, INKPLATE_WAKE};
const char *buttonNames[3] = {"USER1", "USER2", "WAKE"};
int presses[3] = {0, 0, 0};

// Draws the three names with their counts, one per line
void drawCounts() {
  display.clearDisplay();
  for (int i = 0; i < 3; i++) {
    display.setCursor(100, 150 + i * 150);
    display.print(buttonNames[i]);
    display.print(": ");
    display.print(presses[i]);
  }
}

// setup() runs once, right after the board powers on or resets
void setup() {
  display.begin(INKPLATE_BLACKWHITE);
  display.setFont(&SourceSans3_24);
  display.setTextColor(BLACK, WHITE);
  display.setTextSize(3);

  // A button pin reads HIGH while the button is up and LOW while it is pressed.
  // INPUT_PULLUP is what holds it HIGH when nothing presses it.
  for (int i = 0; i < 3; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
  }

  // Draw the starting counts with a full refresh
  drawCounts();
  display.display();
}

// loop() runs over and over
void loop() {
  for (int i = 0; i < 3; i++) {
    // A press is the moment the pin goes LOW
    if (digitalRead(buttonPins[i]) == LOW) {
      presses[i] = presses[i] + 1;
      drawCounts();
      display.partialUpdate(true);

      // Wait until the button is let go, so one press counts once
      while (digitalRead(buttonPins[i]) == LOW) {
        delay(10);
      }
      delay(50);
    }
  }
}

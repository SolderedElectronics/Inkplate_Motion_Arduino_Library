/**
 **************************************************
 * @file        Inkplate_6_MOTION_Buttons_Menu.ino
 * @brief       A menu of four entries on the Inkplate 6MOTION.
 *
 * @details     USER1 moves the marker up, USER2 moves it down, and WAKE picks the
 *              entry. Connection: none, the buttons and the screen are on the
 *              board. Power and upload over USB-C.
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

// The menu entries, which one the marker is on, and which one was picked (-1 means none yet)
const char *entries[4] = {"Coffee", "Tea", "Water", "Juice"};
int marked = 0;
int picked = -1;

// Draws the menu: a black bar behind the marked entry, and the picked entry on the right
void drawMenu() {
  display.clearDisplay();
  for (int i = 0; i < 4; i++) {
    int top = 100 + i * 120;
    if (i == marked) {
      // White letters on a black bar for the entry the marker is on
      display.fillRect(80, top, 500, 100, BLACK);
      display.setTextColor(WHITE, BLACK);
    } else {
      display.setTextColor(BLACK, WHITE);
    }
    display.setCursor(110, top + 10);
    display.print(entries[i]);
  }

  display.setTextColor(BLACK, WHITE);
  if (picked >= 0) {
    display.setCursor(650, 330);
    display.print(entries[picked]);
  }
}

// Answers true once for each press: when the pin is LOW, it waits for the button to come back up
bool pressed(int pin) {
  if (digitalRead(pin) == HIGH) {
    return false;
  }
  while (digitalRead(pin) == LOW) {
    delay(10);
  }
  delay(50);
  return true;
}

// setup() runs once, right after the board powers on or resets
void setup() {
  display.begin(INKPLATE_BLACKWHITE);
  display.setFont(&SourceSans3_24);
  display.setTextSize(3);

  pinMode(INKPLATE_USER1, INPUT_PULLUP);
  pinMode(INKPLATE_USER2, INPUT_PULLUP);
  pinMode(INKPLATE_WAKE, INPUT_PULLUP);

  drawMenu();
  display.display();
}

// loop() runs over and over
void loop() {
  // USER1 moves the marker up, but not past the first entry
  if (pressed(INKPLATE_USER1) && marked > 0) {
    marked = marked - 1;
    drawMenu();
    display.partialUpdate(true);
  }

  // USER2 moves the marker down, but not past the last entry
  if (pressed(INKPLATE_USER2) && marked < 3) {
    marked = marked + 1;
    drawMenu();
    display.partialUpdate(true);
  }

  // WAKE picks the marked entry
  if (pressed(INKPLATE_WAKE)) {
    picked = marked;
    drawMenu();
    display.partialUpdate(true);
  }
}

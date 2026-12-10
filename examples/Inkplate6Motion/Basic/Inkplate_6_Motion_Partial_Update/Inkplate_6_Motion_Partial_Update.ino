/**
 **************************************************
 * @file        Inkplate_6_Motion_Partial_Update.ino
 * @brief       Scroll a line of text across the Inkplate 6MOTION with partial
 *              updates.
 *
 * @details     Connection: none, the screen is on the board. Power and upload
 *              over USB-C.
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

// The text that scrolls
const char text[] = "Partial updates!";

// Where the text starts on the x axis. It begins left of the screen and slides in.
int offset = -320;

void setup() {
  display.begin(INKPLATE_BLACKWHITE);

  // Start from a clean, fully refreshed screen
  display.clearDisplay();
  display.display();

  // Black letters on white, in the font from T1, twice its normal size
  display.setFont(&SourceSans3_24);
  display.setTextColor(BLACK, WHITE);
  display.setTextSize(2);

  // Do not wrap text onto the next line when it reaches the edge
  display.setTextWrap(false);

  // Make every 30th update a full refresh, to clear the leftovers
  display.setFullUpdateTreshold(29);
}

void loop() {
  // Redraw the text in its new place
  display.clearDisplay();
  display.setCursor(offset, 260);
  display.print(text);

  // Update only what changed. The second argument keeps the screen's power
  // supply on between updates, which makes the next update faster.
  display.partialUpdate(true);

  // Move the text 15 pixels to the right for the next round
  offset += 15;

  // When it has left the screen, bring it back to the left
  if (offset > 1024) {
    offset = -320;
  }

  // Wait half a second between updates
  delay(500);
}

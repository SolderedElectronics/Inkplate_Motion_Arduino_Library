/**
 **************************************************
 * @file        Inkplate_6_Motion_Images_From_SD.ino
 * @brief       Show a picture from the microSD card on the whole Inkplate 6MOTION
 *              screen, in gray mode.
 *
 * @details     Connection: a microSD card, with coastal-town.jpg on it. Power and
 *              upload over USB-C.
 *
 * Requirements:
 * - Board:      Soldered Inkplate 6MOTION
 * - Hardware:   Inkplate 6MOTION, USB cable, microSD card
 * - Extra:      A microSD card in the slot
 * - Serial:     Required, 115200 baud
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

// Pull in the Inkplate library
#include <InkplateMotion.h>

// The object that stands for the screen
Inkplate display;

// setup() runs once, right after the board powers on or resets
void setup() {
  Serial.begin(115200);
  display.begin(INKPLATE_GRAYSCALE);
  display.clearDisplay();
  display.setTextColor(0, 15);
  display.setTextSize(3);

  // Start the card. This answers false when there is no card, or the card cannot be read.
  if (!display.microSDCardInit()) {
    display.setCursor(100, 300);
    display.print("No microSD card");
    display.display();
    Serial.println("No microSD card");
    return;
  }

  // draw() reads the file, turns it into gray levels and draws it with its top left corner at 0, 0.
  // false: do not swap black and white. 1 and FS_KERNEL: spread the rounding error over the
  // neighbouring pixels, so the 16 grays look like smooth shading.
  if (!display.image.draw("coastal-town.jpg", 0, 0, false, 1, FS_KERNEL, FS_KERNEL_SIZE)) {
    display.setCursor(100, 300);
    display.print("Cannot show coastal-town.jpg");
    Serial.print("Image error: ");
    Serial.println(display.image.getError());
  }
  display.display();
}

// loop() runs over and over. This sketch has nothing to repeat.
void loop() {
}

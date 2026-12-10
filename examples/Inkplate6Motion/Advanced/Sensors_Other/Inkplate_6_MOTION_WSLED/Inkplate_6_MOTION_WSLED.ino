/**
 **************************************************
 * @file        Inkplate_6_MOTION_WSLED.ino
 * @brief       Light the two RGB LEDs on the Inkplate 6MOTION red, green and blue
 *              in turn, and name the colour on the screen.
 *
 * @details     Connection: none, the LEDs and the screen are on the board. Power
 *              and upload over USB-C.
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

// The three colours: a name, and how much red, green and blue each one has, from 0 to 255
const char *colourNames[3] = {"Red", "Green", "Blue"};
const int colourValues[3][3] = {
  {150, 0, 0},
  {0, 150, 0},
  {0, 0, 150},
};

// setup() runs once, right after the board powers on or resets
void setup() {
  display.begin(INKPLATE_BLACKWHITE);
  display.setFont(&SourceSans3_24);
  display.setTextColor(BLACK, WHITE);
  display.setTextSize(4);

  // The LEDs have their own power switch on the board. Turn it on, then start them.
  display.peripheralState(INKPLATE_PERIPHERAL_WS_LED, true);
  display.led.begin();

  display.clearDisplay();
  display.display();
}

// loop() runs over and over
void loop() {
  for (int c = 0; c < 3; c++) {
    // The same colour on both LEDs, numbered 0 and 1. show() sends the colours to the LEDs.
    display.led.setPixelColor(0, colourValues[c][0], colourValues[c][1], colourValues[c][2]);
    display.led.setPixelColor(1, colourValues[c][0], colourValues[c][1], colourValues[c][2]);
    display.led.show();

    // Name the colour on the screen
    display.clearDisplay();
    display.setCursor(100, 300);
    display.print(colourNames[c]);
    display.partialUpdate(true);

    delay(1000);
  }
}

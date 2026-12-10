/**
 **************************************************
 * @file        Inkplate_6_MOTION_Battery_Voltage.ino
 * @brief       Show the battery voltage of the Inkplate 6MOTION in big text,
 *              measured again every 10 seconds.
 *
 * @details     Connection: a Li-ion battery on the JST connector on the back.
 *              USB-C for uploading.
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

// setup() runs once, right after the board powers on or resets
void setup() {
  display.begin(INKPLATE_BLACKWHITE);
  display.setFont(&SourceSans3_24);
  display.setTextColor(BLACK, WHITE);
  display.setTextSize(5);

  display.clearDisplay();
  display.display();
}

// loop() runs over and over
void loop() {
  // readBattery() measures the battery and gives back the voltage in volts
  double voltage = display.readBattery();

  // Two decimals are enough: the measurement is not finer than that
  display.clearDisplay();
  display.setCursor(150, 300);
  display.print("Battery: ");
  display.print(voltage, 2);
  display.print(" V");
  display.partialUpdate(true);

  delay(10000);
}

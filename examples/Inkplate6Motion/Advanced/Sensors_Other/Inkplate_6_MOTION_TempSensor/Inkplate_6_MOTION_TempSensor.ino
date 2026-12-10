/**
 **************************************************
 * @file        Inkplate_6_MOTION_TempSensor.ino
 * @brief       Show the temperature and the humidity from the sensor on the
 *              Inkplate 6MOTION, updated every 5 seconds.
 *
 * @details     Connection: none, the sensor and the screen are on the board.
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

// setup() runs once, right after the board powers on or resets
void setup() {
  display.begin(INKPLATE_BLACKWHITE);
  display.setFont(&SourceSans3_24);
  display.setTextColor(BLACK, WHITE);
  display.setTextSize(3);

  // The sensor has its own power switch on the board. Turn it on, give it a moment, then start it.
  display.peripheralState(INKPLATE_PERIPHERAL_SHTC3, true);
  delay(100);
  display.shtc3.begin();

  // A full refresh first, so the partial updates in loop() start from a clean screen
  display.clearDisplay();
  display.display();
}

// loop() runs over and over
void loop() {
  // update() asks the sensor for a new reading. It answers SHTC3_Status_Nominal when the reading worked.
  if (display.shtc3.update() != SHTC3_Status_Nominal) {
    // Say so on the screen, then try again on the next pass
    display.clearDisplay();
    display.setCursor(100, 200);
    display.print("The sensor did not answer");
    display.partialUpdate(true);
    delay(5000);
    return;
  }

  float temperature = display.shtc3.toDegC();
  float humidity = display.shtc3.toPercent();

  // Draw both readings, then show them with a partial update
  display.clearDisplay();
  display.setCursor(100, 200);
  display.print("Temperature: ");
  display.print(temperature, 1);
  display.print(" C");
  display.setCursor(100, 400);
  display.print("Humidity: ");
  display.print(humidity, 1);
  display.print(" %");
  display.partialUpdate(true);

  delay(5000);
}

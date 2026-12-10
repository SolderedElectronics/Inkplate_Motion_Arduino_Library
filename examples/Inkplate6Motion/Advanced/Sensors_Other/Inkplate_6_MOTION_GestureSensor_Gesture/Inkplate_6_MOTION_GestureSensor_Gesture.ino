/**
 **************************************************
 * @file        Inkplate_6_MOTION_GestureSensor_Gesture.ino
 * @brief       Show the direction of a hand waved over the gesture sensor of the
 *              Inkplate 6MOTION.
 *
 * @details     Connection: none, the gesture sensor and the screen are on the
 *              board. Power and upload over USB-C.
 *
 * Requirements:
 * - Board:      Soldered Inkplate 6MOTION
 * - Hardware:   Inkplate 6MOTION, USB cable
 * - Extra:      None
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

// Pull in the Inkplate library, then the font file that sits next to this sketch
#include <InkplateMotion.h>
#include "SourceSans3_24.h"

// The object that stands for the screen
Inkplate display;

// Writes one line of text in the middle of the screen and shows it
void showText(const char *text) {
  display.clearDisplay();
  display.setCursor(100, 330);
  display.print(text);
  display.partialUpdate(true);
}

// setup() runs once, right after the board powers on or resets
void setup() {
  Serial.begin(115200);
  display.begin(INKPLATE_BLACKWHITE);
  display.setFont(&SourceSans3_24);
  display.setTextColor(BLACK, WHITE);
  display.setTextSize(3);

  // The sensor has its own power switch. Turn it on, then start it and its gesture part.
  display.peripheralState(INKPLATE_PERIPHERAL_APDS9960, true);
  delay(100);
  if (!display.apds9960.init() || !display.apds9960.enableGestureSensor(false)) {
    Serial.println("The gesture sensor did not answer");
    while (true) {
      delay(1000);
    }
  }

  display.clearDisplay();
  display.display();
  showText("Wave your hand");
}

// loop() runs over and over
void loop() {
  // isGestureAvailable() answers true once the sensor has seen a whole wave
  if (display.apds9960.isGestureAvailable()) {
    int gesture = display.apds9960.readGesture();
    if (gesture == DIR_UP) {
      showText("Up");
    } else if (gesture == DIR_DOWN) {
      showText("Down");
    } else if (gesture == DIR_LEFT) {
      showText("Left");
    } else if (gesture == DIR_RIGHT) {
      showText("Right");
    }
    Serial.print("Gesture: ");
    Serial.println(gesture);
  }
}

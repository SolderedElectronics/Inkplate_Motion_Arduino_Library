/**
 **************************************************
 * @file        Inkplate_6_Motion_Wave_Gallery.ino
 * @brief       A picture gallery on the Inkplate 6MOTION that you flip with a
 *              wave of your hand. Wave over the gesture sensor from right to
 *              left for the next picture, and from left to right for the
 *              picture before.
 *
 * @details     Connection: None, the gesture sensor and the screen are on the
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

// The four pictures, made with the Soldered Image Converter
#include "images/image1.h"
#include "images/image2.h"
#include "images/image3.h"
#include "images/image4.h"

// The object that stands for the screen
Inkplate display;

// How many pictures there are, and the one on the screen, counting from 0
const int PICTURE_COUNT = 4;
int picture = 0;

// Draws one picture and shows it with a partial update, which is much quicker than a full refresh.
// The screen stays in grayscale for all four pictures, where 0 is black and 15 is white.
void showPicture() {
  display.clearDisplay();
  if (picture == 0) {
    // A photo made of black and white dots only
    display.drawBitmap(0, 0, image1, image1_w, image1_h, 0);
  } else if (picture == 1) {
    // The Soldered logo, drawn in white on a black screen
    display.fillRect(0, 0, 1024, 758, 0);
    display.drawBitmap(331, 342, image2, image2_w, image2_h, 15);
  } else if (picture == 2) {
    // A photo in 16 shades of gray
    display.drawBitmap4Bit(0, 0, image3, image3_w, image3_h);
  } else {
    // All 16 shades side by side
    display.drawBitmap4Bit(112, 279, image4, image4_w, image4_h);
  }
  display.partialUpdate(true);
  Serial.print("Picture ");
  Serial.println(picture + 1);
}

// setup() runs once, right after the board powers on or resets
void setup() {
  Serial.begin(115200);
  display.begin(INKPLATE_GRAYSCALE);

  // The gesture sensor from T14
  display.peripheralState(INKPLATE_PERIPHERAL_APDS9960, true);
  delay(100);
  if (!display.apds9960.init() || !display.apds9960.enableGestureSensor(false)) {
    Serial.println("The gesture sensor did not answer");
    while (true) {
      delay(1000);
    }
  }

  // Start from a clean screen, and make every 10th change a full refresh,
  // which clears what the partial updates leave behind
  display.display(true);
  display.setFullUpdateTreshold(9);
  showPicture();
}

// loop() runs over and over
void loop() {
  if (display.apds9960.isGestureAvailable()) {
    int gesture = display.apds9960.readGesture();
    if (gesture == DIR_LEFT) {
      // A wave from right to left shows the next picture, and after the last one the first again
      picture = (picture + 1) % PICTURE_COUNT;
      showPicture();
    } else if (gesture == DIR_RIGHT) {
      // A wave from left to right goes back one picture, and from the first to the last
      picture = (picture + PICTURE_COUNT - 1) % PICTURE_COUNT;
      showPicture();
    }
  }
}

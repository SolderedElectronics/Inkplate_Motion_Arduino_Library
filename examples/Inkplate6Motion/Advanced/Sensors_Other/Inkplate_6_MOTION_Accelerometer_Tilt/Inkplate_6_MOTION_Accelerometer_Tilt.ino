/**
 **************************************************
 * @file        Inkplate_6_MOTION_Accelerometer_Tilt.ino
 * @brief       Measure the tilt of the Inkplate 6MOTION: a ball that rolls
 *              towards the side you tilt the board to.
 *
 * @details     Connection: none, the accelerometer and the screen are on the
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

// Pull in the Inkplate library
#include <InkplateMotion.h>

// The object that stands for the screen
Inkplate display;

// The middle of the screen, and how many pixels the ball moves for each m/s² of tilt
const int middleX = 512;
const int middleY = 379;
const int pixelsPerUnit = 100;

// setup() runs once, right after the board powers on or resets
void setup() {
  Serial.begin(115200);
  display.begin(INKPLATE_BLACKWHITE);

  // The accelerometer has its own power switch. Turn it on, give it a moment, then start it.
  display.peripheralState(INKPLATE_PERIPHERAL_LSM6DSO32, true);
  delay(100);
  if (display.lsm6dso32.begin(LSM6DSO_VARIANT_LSM6DSO32) != LSM6DSO_OK ||
      display.lsm6dso32.enableAccelerator() != LSM6DSO_OK) {
    Serial.println("The accelerometer did not answer");
    while (true) {
      delay(1000);
    }
  }

  display.clearDisplay();
  display.display();
}

// loop() runs over and over
void loop() {
  // getAcceleratorAxes() reads the acceleration along x, y and z in thousandths of g
  int32_t accel[3];
  display.lsm6dso32.getAcceleratorAxes(accel);

  // Lying flat, x and y are close to 0. Tilt the board and gravity pulls along x or y.
  // 1000 thousandths of g are 9.81 m/s².
  float tiltX = accel[0] * 9.81 / 1000.0;
  float tiltY = accel[1] * 9.81 / 1000.0;
  Serial.print("x: ");
  Serial.print(tiltX, 2);
  Serial.print("  y: ");
  Serial.println(tiltY, 2);

  // The sensor is turned a quarter turn against the screen: its y runs across the screen
  // and its x runs up and down. The ball sits in the middle when the board is flat,
  // and moves towards the lower side.
  int ballX = middleX - tiltY * pixelsPerUnit;
  int ballY = middleY + tiltX * pixelsPerUnit;

  // Keep the ball on the screen
  ballX = constrain(ballX, 40, 1023 - 40);
  ballY = constrain(ballY, 40, 757 - 40);

  // Draw a cross in the middle as the target, and the ball
  display.clearDisplay();
  display.drawFastHLine(middleX - 60, middleY, 120, BLACK);
  display.drawFastVLine(middleX, middleY - 60, 120, BLACK);
  display.fillCircle(ballX, ballY, 40, BLACK);
  display.partialUpdate(true);
}

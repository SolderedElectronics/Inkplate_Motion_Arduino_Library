/**
 **************************************************
 * @file        Inkplate_6_Motion_Tilt_Cube.ino
 * @brief       Spin a cube by tilting the Inkplate 6MOTION: a wire cube in 3D
 *              that turns as you tilt the board, with the two tilt angles
 *              written under it.
 *
 * @details     Connection: None, the accelerometer and the screen are on the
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

// The font from T1
#include "SourceSans3_24.h"

// The object that stands for the screen
Inkplate display;

// The eight corners of a cube, 2 units wide, with its middle at 0, 0, 0
const float corners[8][3] = {
  {-1, -1, -1}, {1, -1, -1}, {1, 1, -1}, {-1, 1, -1},
  {-1, -1, 1},  {1, -1, 1},  {1, 1, 1},  {-1, 1, 1},
};

// The twelve edges, each as the numbers of the two corners it joins
const int edges[12][2] = {
  {0, 1}, {1, 2}, {2, 3}, {3, 0},
  {4, 5}, {5, 6}, {6, 7}, {7, 4},
  {0, 4}, {1, 5}, {2, 6}, {3, 7},
};

// Where the middle of the cube sits on the screen, and how big it is drawn
const int middleX = 512;
const int middleY = 340;
const float scale = 600;

// How far away the cube is. A smaller number makes the near side look bigger.
const float distance = 5;

// A fixed turn, in radians, so the cube shows three sides while the board lies flat
const float viewPitch = 0.5;
const float viewRoll = 0.6;

// The corners after turning, in screen pixels
int screenX[8];
int screenY[8];

// Draws a line 3 pixels thick, so it stays easy to see on the screen
void thickLine(int x0, int y0, int x1, int y1) {
  for (int d = -1; d <= 1; d++) {
    display.drawLine(x0 + d, y0, x1 + d, y1, BLACK);
    display.drawLine(x0, y0 + d, x1, y1 + d, BLACK);
  }
}

// Turns every corner by the two angles, in radians, then works out where it lands on the screen
void turnCube(float pitch, float roll) {
  for (int i = 0; i < 8; i++) {
    float x = corners[i][0];
    float y = corners[i][1];
    float z = corners[i][2];

    // Turn around the x axis by the pitch: y and z change, x stays
    float y1 = y * cos(pitch) - z * sin(pitch);
    float z1 = y * sin(pitch) + z * cos(pitch);

    // Turn around the y axis by the roll: x and z change, y stays
    float x2 = x * cos(roll) + z1 * sin(roll);
    float z2 = -x * sin(roll) + z1 * cos(roll);

    // Perspective: the further away a corner is, the closer to the middle it lands
    float factor = scale / (distance + z2);
    screenX[i] = middleX + x2 * factor;
    screenY[i] = middleY + y1 * factor;
  }
}

// setup() runs once, right after the board powers on or resets
void setup() {
  Serial.begin(115200);
  display.begin(INKPLATE_BLACKWHITE);
  display.setFont(&SourceSans3_24);
  display.setTextColor(BLACK);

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
  display.display(true);
  display.setFullUpdateTreshold(99);
}

// loop() runs over and over
void loop() {
  // getAcceleratorAxes() reads the acceleration along x, y and z in thousandths of g.
  // 1000 thousandths of g are 9.81 m/s².
  int32_t accel[3];
  display.lsm6dso32.getAcceleratorAxes(accel);
  float ax = accel[0] * 9.81 / 1000.0;
  float ay = accel[1] * 9.81 / 1000.0;
  float az = accel[2] * 9.81 / 1000.0;

  // Gravity always points down, so the share of it on each axis gives the tilt.
  // As in T13, the sensor's x runs up and down the screen and its y runs across it.
  // Lying flat with the screen up, z reads about -9.8, hence the minus.
  float pitch = atan2(ax, -az);
  float roll = atan2(ay, sqrt(ax * ax + az * az));

  turnCube(viewPitch + pitch, viewRoll + roll);

  display.clearDisplay();
  for (int i = 0; i < 12; i++) {
    int a = edges[i][0];
    int b = edges[i][1];
    thickLine(screenX[a], screenY[a], screenX[b], screenY[b]);
  }

  // The angles in degrees, under the cube, in the middle across. getTextBounds() measures the text.
  String angles = "Forward " + String(pitch * 180 / PI, 0) + "   Sideways " + String(roll * 180 / PI, 0);
  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(angles.c_str(), 0, 0, &x1, &y1, &w, &h);
  display.setCursor((1024 - w) / 2, 700);
  display.print(angles);
  display.partialUpdate(true);
}

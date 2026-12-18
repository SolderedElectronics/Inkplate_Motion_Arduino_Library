/**
 **************************************************
 * @file        Inkplate_6_Motion_Play_Animation.ino
 * @brief       Play an animation on the Inkplate 6MOTION: full-screen frames
 *              copied straight into the screen memory, with the frames per
 *              second written in the corner. USER1 pauses and restarts the
 *              animation.
 *
 * @details     Connection: None, the screen and the button are on the board.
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

// The frames of the animation, and animationFramesTotal, how many there are
#include "animationFrames.h"

// The font from T1
#include "SourceSans3_24.h"

// The object that stands for the screen
Inkplate display;

// Which frame comes next
int frame = 0;

// Frames shown since the last count, and when that count started
int framesCounted = 0;
unsigned long countStart = 0;

// The last count, written in the corner of every frame
int framesPerSecond = 0;

// true while the animation is stopped
bool paused = false;

// setup() runs once, right after the board powers on or resets
void setup() {
  Serial.begin(115200);
  display.begin(INKPLATE_BLACKWHITE);
  pinMode(INKPLATE_USER1, INPUT_PULLUP);

  display.setFont(&SourceSans3_24);
  display.setTextColor(BLACK, WHITE);

  // A full refresh clears the screen. true leaves the screen's power supply on.
  display.display(true);

  // Every 100th update is a full refresh, which clears what partial updates leave behind
  display.setFullUpdateTreshold(99);
  countStart = millis();
}

// loop() runs over and over
void loop() {
  // USER1 stops the animation, and the next press starts it again
  if (digitalRead(INKPLATE_USER1) == LOW) {
    paused = !paused;
    while (digitalRead(INKPLATE_USER1) == LOW) {
      delay(10);
    }
  }
  if (paused) {
    return;
  }

  // Copy one whole frame into the screen memory, all 1024 x 758 pixels at once
  display.drawBitmapFast(animationFrames[frame]);

  // The frame is now ordinary screen memory, so you can draw on top of it
  display.setCursor(20, 720);
  display.print(framesPerSecond);
  display.print(" frames per second");

  // Show it, and keep the power supply on for the next frame
  display.partialUpdate(true);

  // Move to the next frame, and back to the first after the last one
  frame++;
  if (frame >= animationFramesTotal) {
    frame = 0;
  }

  // Once a second, keep the count and start a new one
  framesCounted++;
  if (millis() - countStart >= 1000) {
    framesPerSecond = framesCounted;
    Serial.print(framesPerSecond);
    Serial.println(" frames per second");
    framesCounted = 0;
    countStart = millis();
  }
}

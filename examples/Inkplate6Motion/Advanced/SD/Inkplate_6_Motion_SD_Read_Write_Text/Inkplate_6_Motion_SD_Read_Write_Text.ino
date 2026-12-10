/**
 **************************************************
 * @file        Inkplate_6_Motion_SD_Read_Write_Text.ino
 * @brief       Keep a log on the microSD card of the Inkplate 6MOTION: add one
 *              line each time the board starts, then show how many lines and
 *              bytes the file has.
 *
 * @details     Connection: a microSD card. Power and upload over USB-C.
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

// Pull in the Inkplate library, then the font file that sits next to this sketch
#include <InkplateMotion.h>
#include "SourceSans3_24.h"

// The object that stands for the screen
Inkplate display;

// Writes one line of text at the given height and moves on
void showLine(int y, const char *label, long value) {
  display.setCursor(100, y);
  display.print(label);
  display.print(value);
}

// setup() runs once, right after the board powers on or resets
void setup() {
  Serial.begin(115200);
  display.begin(INKPLATE_BLACKWHITE);
  display.setFont(&SourceSans3_24);
  display.setTextColor(BLACK, WHITE);
  display.setTextSize(3);
  display.clearDisplay();

  // Start the card. This answers false when there is no card, or the card cannot be read.
  if (!display.microSDCardInit()) {
    display.setCursor(100, 300);
    display.print("No microSD card");
    display.display();
    Serial.println("No microSD card");
    return;
  }

  // Open example.txt for adding at the end. O_CREAT makes the file if it is not there yet.
  File file = display.sdFat.open("example.txt", O_CREAT | O_WRONLY | O_APPEND);
  if (!file) {
    display.setCursor(100, 300);
    display.print("Cannot open example.txt");
    display.display();
    return;
  }
  file.println("Hello from Inkplate!");
  file.close();

  // Open the file again for reading, and count the lines: every line ends with a '\n'
  file = display.sdFat.open("example.txt", O_RDONLY);
  long lines = 0;
  long bytes = file.size();
  while (file.available()) {
    if (file.read() == '\n') {
      lines = lines + 1;
    }
  }
  file.close();

  Serial.print("Lines: ");
  Serial.print(lines);
  Serial.print(", bytes: ");
  Serial.println(bytes);

  showLine(200, "Lines in example.txt: ", lines);
  showLine(350, "Bytes in example.txt: ", bytes);
  display.display();
}

// loop() runs over and over. This sketch has nothing to repeat.
void loop() {
}

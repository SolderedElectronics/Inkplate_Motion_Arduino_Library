/**
 **************************************************
 * @file        Inkplate_6_Motion_Image_From_Web.ino
 * @brief       Download a picture from the web and show it on the whole Inkplate
 *              6MOTION screen, in gray mode.
 *
 * @details     Connection: none. Needs a Wi-Fi network.
 *
 * Requirements:
 * - Board:      Soldered Inkplate 6MOTION
 * - Hardware:   Inkplate 6MOTION, USB cable, Wi-Fi network
 * - Extra:      Wi-Fi network name and password, set in the sketch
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

// The name and the password of your Wi-Fi network
#define ssid ""
#define pass ""

// The picture to show: a JPG of 1024 x 758 pixels fills the screen exactly
const char *pictureUrl = "https://learn.soldered.com/inkplate-6motion/files/coastal-town.jpg";

// The object that stands for the screen
Inkplate display;

// setup() runs once, right after the board powers on or resets
void setup() {
  Serial.begin(115200);
  display.begin(INKPLATE_GRAYSCALE);
  display.clearDisplay();
  display.setTextColor(0, 15);
  display.setTextSize(3);

  // Wi-Fi runs on a second chip on the board. Start it, then join the network.
  WiFi.init();
  WiFi.setMode(INKPLATE_WIFI_MODE_STA);
  WiFi.begin((char *)ssid, (char *)pass);
  while (!WiFi.connected()) {
    delay(500);
  }

  // draw() downloads the picture, turns it into gray levels and draws it at 0, 0, as in T20
  if (!display.image.draw(pictureUrl, 0, 0, false, 1, FS_KERNEL, FS_KERNEL_SIZE)) {
    display.setCursor(100, 300);
    display.print("Cannot show the picture");
    Serial.print("Image error: ");
    Serial.println(display.image.getError());
  }
  display.display();
}

// loop() runs over and over. This sketch has nothing to repeat.
void loop() {
}

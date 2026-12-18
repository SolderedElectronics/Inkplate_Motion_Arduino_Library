/**
 **************************************************
 * @file        Inkplate_6_Motion_Colour_Hunt.ino
 * @brief       A colour hunt on the Inkplate 6MOTION: the screen asks for a
 *              colour, and you find something of that colour and hold it over
 *              the sensor at the top of the board. Each find scores a point. A
 *              game lasts 60 seconds, USER1 skips a colour you cannot find,
 *              and WAKE starts a new game.
 *
 * @details     Connection: None, the sensor, the buttons, the LEDs and the
 *              screen are on the board. Power and upload over USB-C.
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

// The four colours, their names and the LED colour that goes with each
const int COLOURS = 4;
const char *colourNames[COLOURS] = {"red", "green", "blue", "yellow"};
const int ledColours[COLOURS][3] = {
  {255, 0, 0},
  {0, 255, 0},
  {0, 0, 255},
  {255, 160, 0},
};

// How close an object has to be, from 0 (nothing) to 255 (touching the sensor)
const int closeEnough = 100;

// How long a game lasts, in milliseconds
const unsigned long gameLength = 60000;

// The room's light, read when the game starts. Each colour is measured against it,
// so the light in your room does not decide the colour.
float roomRed = 1;
float roomGreen = 1;
float roomBlue = 1;

// The game
int target = 0;
int score = 0;
unsigned long gameStart = 0;
int shownSeconds = -1;

// How many readings in a row matched the colour to find
int matches = 0;

// Prints text in the middle of the screen, across. getTextBounds() measures the text first.
void printCentred(const char *text, int y) {
  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  display.setCursor((1024 - w) / 2, y);
  display.print(text);
}

// Both LEDs in one colour
void setLeds(int red, int green, int blue) {
  display.led.setPixelColor(0, red, green, blue);
  display.led.setPixelColor(1, red, green, blue);
  display.led.show();
}

// true once when the button on pin is pressed, after it is let go
bool pressed(int pin) {
  if (digitalRead(pin) == HIGH) {
    return false;
  }
  while (digitalRead(pin) == LOW) {
    delay(10);
  }
  return true;
}

// Picks a new colour to find, never the same one twice in a row
void newTarget() {
  int next = random(COLOURS - 1);
  if (next >= target) {
    next++;
  }
  target = next;
  setLeds(ledColours[target][0], ledColours[target][1], ledColours[target][2]);
}

// Draws the colour to find, the score and the seconds left
void drawGame(int secondsLeft) {
  char text[40];
  display.clearDisplay();
  display.setTextSize(2);
  printCentred("Find something", 200);
  display.setTextSize(5);
  printCentred(colourNames[target], 380);
  display.setTextSize(2);
  sprintf(text, "Score: %d     %d s left", score, secondsLeft);
  printCentred(text, 560);
  display.setTextSize(1);
  printCentred("Hold it over the sensor at the top.  USER1 skips this colour.", 680);
  display.partialUpdate(true);
}

// Reads the colour of the object over the sensor: 0 to 3 for the four colours, -1 for none of them
int readColour() {
  uint16_t red = 0;
  uint16_t green = 0;
  uint16_t blue = 0;
  display.apds9960.readRedLight(red);
  display.apds9960.readGreenLight(green);
  display.apds9960.readBlueLight(blue);

  // Each colour against the same colour in the room's light
  float r = red / roomRed;
  float g = green / roomGreen;
  float b = blue / roomBlue;

  // A hand that covers the sensor leaves it almost dark, and a dark reading says nothing about colour
  if (max(r, max(g, b)) < 0.25) {
    return -1;
  }

  // Yellow: red and green both well above blue
  if (r > 1.3 * b && g > 1.3 * b) {
    return 3;
  }
  // Otherwise the colour that stands out most from the other two
  if (r > 1.3 * g && r > 1.3 * b) {
    return 0;
  }
  if (g > 1.2 * r && g > 1.2 * b) {
    return 1;
  }
  if (b > 1.2 * r && b > 1.2 * g) {
    return 2;
  }
  return -1;
}

// Waits for WAKE, reads the room's light and starts a game
void startGame() {
  display.clearDisplay();
  display.setTextSize(4);
  printCentred("Colour hunt", 280);
  display.setTextSize(2);
  printCentred("Keep the sensor uncovered and press WAKE", 460);
  display.partialUpdate(true);
  while (!pressed(INKPLATE_WAKE)) {
    delay(10);
  }

  uint16_t red = 0;
  uint16_t green = 0;
  uint16_t blue = 0;
  display.apds9960.readRedLight(red);
  display.apds9960.readGreenLight(green);
  display.apds9960.readBlueLight(blue);
  roomRed = max((int)red, 1);
  roomGreen = max((int)green, 1);
  roomBlue = max((int)blue, 1);

  randomSeed(micros());
  score = 0;
  shownSeconds = -1;
  newTarget();
  gameStart = millis();
}

// setup() runs once, right after the board powers on or resets
void setup() {
  Serial.begin(115200);
  display.begin(INKPLATE_BLACKWHITE);
  display.setFont(&SourceSans3_24);
  display.setTextColor(BLACK);
  pinMode(INKPLATE_USER1, INPUT_PULLUP);
  pinMode(INKPLATE_WAKE, INPUT_PULLUP);

  // The sensor and the LEDs have their own power switches
  display.peripheralState(INKPLATE_PERIPHERAL_APDS9960, true);
  display.peripheralState(INKPLATE_PERIPHERAL_WS_LED, true);
  delay(100);
  display.led.begin();
  setLeds(0, 0, 0);
  if (!display.apds9960.init() || !display.apds9960.enableLightSensor(false) ||
      !display.apds9960.enableProximitySensor(false)) {
    Serial.println("The sensor did not answer");
    while (true) {
      delay(1000);
    }
  }

  display.clearDisplay();
  display.display(true);
  display.setFullUpdateTreshold(29);
  startGame();
}

// loop() runs over and over
void loop() {
  unsigned long played = millis() - gameStart;

  // Time is up: show the score, then wait for a new game
  if (played >= gameLength) {
    char text[30];
    setLeds(0, 0, 0);
    display.clearDisplay();
    display.setTextSize(4);
    printCentred("Time is up!", 260);
    sprintf(text, "Score: %d", score);
    printCentred(text, 420);
    display.partialUpdate(true);
    delay(3000);
    startGame();
    return;
  }

  // USER1 skips the colour, with no point
  if (pressed(INKPLATE_USER1)) {
    newTarget();
    shownSeconds = -1;
  }

  // Something is close to the sensor: check its colour. Three matching readings in a row score,
  // so an object passing by on its way does not count.
  uint8_t closeness = 0;
  display.apds9960.readProximity(closeness);
  if (closeness > closeEnough && readColour() == target) {
    matches++;
  } else {
    matches = 0;
  }
  if (matches >= 3) {
    matches = 0;
    score++;

    // Both LEDs blink white for a found colour
    for (int i = 0; i < 3; i++) {
      setLeds(255, 255, 255);
      delay(100);
      setLeds(0, 0, 0);
      delay(100);
    }
    newTarget();
    shownSeconds = -1;
  }

  // Redraw when the score, the colour or the seconds change
  int secondsLeft = (gameLength - played + 999) / 1000;
  if (secondsLeft != shownSeconds) {
    drawGame(secondsLeft);
    shownSeconds = secondsLeft;
  }
}

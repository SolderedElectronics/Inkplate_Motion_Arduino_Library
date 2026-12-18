/**
 **************************************************
 * @file        Inkplate_6_Motion_Tilt_Maze_Levels.ino
 * @brief       A tilt maze with three levels on the Inkplate 6MOTION: tilt the
 *              board to roll the ball through the maze to the goal. Levels 2
 *              and 3 have traps: a ball that rolls over one goes back to the
 *              start. When the ball reaches the goal, the screen shows how
 *              long it took. Press WAKE for the next level.
 *
 * @details     Connection: None, the accelerometer, the button and the screen
 *              are on the board. Power and upload over USB-C.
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

// The walls, each as x, y, width and height: the frame around the screen and four walls inside it
const int WALL_COUNT = 8;
const int walls[WALL_COUNT][4] = {
  {0, 0, 1024, 16},
  {0, 742, 1024, 16},
  {0, 0, 16, 758},
  {1008, 0, 16, 758},
  {200, 0, 20, 540},
  {400, 220, 20, 538},
  {600, 0, 20, 540},
  {800, 220, 20, 538},
};

// The goal, in the far corner: x, y, width and height
const int goal[4] = {860, 600, 120, 120};

// The traps, each as x and y of its middle. Level 2 has the first three, level 3 all six.
const int TRAP_COUNT = 6;
const int traps[TRAP_COUNT][2] = {
  {70, 420},
  {350, 380},
  {560, 300},
  {110, 640},
  {300, 120},
  {710, 400},
};
const int trapRadius = 30;
const int LAST_LEVEL = 3;

// Where the ball starts, and its radius
const float startX = 100;
const float startY = 100;
const int radius = 20;

// How strongly the tilt speeds the ball up, how much speed it keeps from one pass to the next,
// and its top speed in pixels per pass. One step is always shorter than a wall plus the ball,
// so the ball can never jump over a wall in one pass.
const float push = 6;
const float keep = 0.9;
const float topSpeed = 50;

// The ball's position and speed
float ballX = startX;
float ballY = startY;
float speedX = 0;
float speedY = 0;

// When this round started, and which level it is
unsigned long roundStart = 0;
int level = 1;

// true if a ball at x, y would overlap any wall
bool hitsWall(float x, float y) {
  for (int i = 0; i < WALL_COUNT; i++) {
    if (x + radius > walls[i][0] && x - radius < walls[i][0] + walls[i][2] &&
        y + radius > walls[i][1] && y - radius < walls[i][1] + walls[i][3]) {
      return true;
    }
  }
  return false;
}

// How many traps this level has: none on level 1, three more on each level after it
int trapsInLevel() {
  return (level - 1) * 3;
}

// true if the middle of a ball at x, y is over a trap
bool inTrap(float x, float y) {
  for (int i = 0; i < trapsInLevel(); i++) {
    float dx = x - traps[i][0];
    float dy = y - traps[i][1];
    if (dx * dx + dy * dy < trapRadius * trapRadius) {
      return true;
    }
  }
  return false;
}

// Draws the walls, the goal and the ball into the frame buffer
void drawMaze() {
  display.clearDisplay();
  for (int i = 0; i < WALL_COUNT; i++) {
    display.fillRect(walls[i][0], walls[i][1], walls[i][2], walls[i][3], BLACK);
  }
  for (int d = 0; d < 4; d++) {
    display.drawRect(goal[0] + d, goal[1] + d, goal[2] - 2 * d, goal[3] - 2 * d, BLACK);
  }
  display.setCursor(goal[0] + 34, goal[1] + 46);
  display.print("Goal");
  display.setCursor(goal[0] + 24, goal[1] + 90);
  display.print("Level ");
  display.print(level);

  // Each trap is a ring, 4 pixels thick
  for (int i = 0; i < trapsInLevel(); i++) {
    for (int d = 0; d < 4; d++) {
      display.drawCircle(traps[i][0], traps[i][1], trapRadius - d, BLACK);
    }
  }
  display.fillCircle(ballX, ballY, radius, BLACK);
}

// Puts the ball back at the start and starts the clock again
void newRound() {
  ballX = startX;
  ballY = startY;
  speedX = 0;
  speedY = 0;
  drawMaze();
  display.display(true);
  roundStart = millis();
}

// setup() runs once, right after the board powers on or resets
void setup() {
  Serial.begin(115200);
  display.begin(INKPLATE_BLACKWHITE);
  display.setFont(&SourceSans3_24);
  display.setTextColor(BLACK);
  pinMode(INKPLATE_WAKE, INPUT_PULLUP);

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

  display.setFullUpdateTreshold(99);
  newRound();
}

// loop() runs over and over
void loop() {
  // getAcceleratorAxes() reads the acceleration along x, y and z in thousandths of g.
  // 1000 thousandths of g are 9.81 m/s².
  int32_t accel[3];
  display.lsm6dso32.getAcceleratorAxes(accel);
  float ax = accel[0] * 9.81 / 1000.0;
  float ay = accel[1] * 9.81 / 1000.0;

  // The tilt speeds the ball up towards the lower side, as the ball in T13 moved
  speedX = (speedX - ay * push) * keep;
  speedY = (speedY + ax * push) * keep;
  speedX = constrain(speedX, -topSpeed, topSpeed);
  speedY = constrain(speedY, -topSpeed, topSpeed);

  // Move across and down separately. If a move would end in a wall, the ball stays and stops on that side,
  // so it slides along a wall instead of sticking to it.
  if (hitsWall(ballX + speedX, ballY)) {
    speedX = 0;
  } else {
    ballX += speedX;
  }
  if (hitsWall(ballX, ballY + speedY)) {
    speedY = 0;
  } else {
    ballY += speedY;
  }

  // The ball rolled over a trap: it goes back to the start, and the clock keeps running
  if (inTrap(ballX, ballY)) {
    ballX = startX;
    ballY = startY;
    speedX = 0;
    speedY = 0;
  }

  drawMaze();
  display.partialUpdate(true);

  // The middle of the ball is inside the goal: the round is over
  if (ballX > goal[0] && ballX < goal[0] + goal[2] && ballY > goal[1] && ballY < goal[1] + goal[3]) {
    unsigned long seconds = (millis() - roundStart) / 1000;
    Serial.print("Goal in ");
    Serial.print(seconds);
    Serial.println(" s");

    display.clearDisplay();
    display.setTextSize(3);
    display.setCursor(200, 250);
    display.print("Goal in ");
    display.print(seconds);
    display.print(" s");
    display.setTextSize(1);
    display.setCursor(380, 520);
    if (level < LAST_LEVEL) {
      display.print("Press WAKE for level ");
      display.print(level + 1);
    } else {
      display.print("Press WAKE to play again");
    }
    display.display(true);

    // Wait for WAKE, then start the next level, or level 1 again after the last one
    while (digitalRead(INKPLATE_WAKE) == HIGH) {
      delay(10);
    }
    while (digitalRead(INKPLATE_WAKE) == LOW) {
      delay(10);
    }
    if (level < LAST_LEVEL) {
      level++;
    } else {
      level = 1;
    }
    newRound();
  }
}

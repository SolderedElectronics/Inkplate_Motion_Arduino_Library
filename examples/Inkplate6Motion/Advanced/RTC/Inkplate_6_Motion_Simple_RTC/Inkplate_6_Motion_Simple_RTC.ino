/**
 **************************************************
 * @file        Inkplate_6_Motion_Simple_RTC.ino
 * @brief       Show a clock on the Inkplate 6MOTION, using the real-time clock in
 *              its microcontroller.
 *
 * @details     The clock is set to the time at which the sketch was compiled.
 *              Connection: none, the clock is inside the board. Power and upload
 *              over USB-C.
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

// The time library, to work out the weekday from the date
#include <time.h>

// The object that stands for the screen
Inkplate display;

// The names of the weekdays. The clock numbers them from 1 for Monday to 7 for Sunday.
const char *weekdayNames[] = {"", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"};

// Print a number with a leading zero, so 7 shows as 07
void printTwoDigits(int value) {
  if (value < 10) {
    display.print('0');
  }
  display.print(value);
}

// setup() runs once, right after the board powers on or resets
void setup() {
  display.begin(INKPLATE_BLACKWHITE);
  display.clearDisplay();
  display.display();

  // Black text on a white background, in the font from T1, five times its normal size
  display.setFont(&SourceSans3_24);
  display.setTextColor(BLACK, WHITE);
  display.setTextSize(5);

  // Make every sixtieth update a full refresh, about once a minute, to clear the leftovers
  display.setFullUpdateTreshold(59);

  // Start the clock in 24-hour format
  display.rtc.begin(RTC_HOURFORMAT_24);

  // The compiler fills __DATE__ and __TIME__ with the moment the sketch was compiled,
  // for example "Dec  8 2026" and "14:05:09". sscanf() reads the numbers out of that text.
  char monthName[4];
  int day, year, hour, minute, second;
  sscanf(__DATE__, "%3s %d %d", monthName, &day, &year);
  sscanf(__TIME__, "%d:%d:%d", &hour, &minute, &second);

  // The month is a name. Its place in this list, three letters each, gives its number.
  const char *months = "JanFebMarAprMayJunJulAugSepOctNovDec";
  int month = (strstr(months, monthName) - months) / 3 + 1;

  // mktime() works out the weekday from the date. It counts 0 for Sunday, the clock counts 7.
  struct tm compiled = {0};
  compiled.tm_mday = day;
  compiled.tm_mon = month - 1;
  compiled.tm_year = year - 1900;
  compiled.tm_hour = 12;
  mktime(&compiled);
  int weekday = compiled.tm_wday;
  if (weekday == 0) {
    weekday = 7;
  }

  // Send the time and the date to the clock. The year is the last two digits.
  display.rtc.setTime(hour, minute, second, 0);
  display.rtc.setDate(day, month, year - 2000, weekday);
}

// loop() runs over and over
void loop() {
  // Read the time and the date back from the clock
  uint8_t hour, minute, second, day, month, year, weekday;
  uint32_t subSeconds;
  display.rtc.getTime(&hour, &minute, &second, &subSeconds, NULL, NULL);
  display.rtc.getDate(&day, &month, &year, &weekday);

  display.clearDisplay();

  // The time
  display.setCursor(242, 149);
  printTwoDigits(hour);
  display.print(':');
  printTwoDigits(minute);
  display.print(':');
  printTwoDigits(second);

  // The weekday
  display.setCursor(242, 329);
  display.print(weekdayNames[weekday]);

  // The date
  display.setCursor(242, 509);
  printTwoDigits(day);
  display.print('.');
  printTwoDigits(month);
  display.print(".20");
  printTwoDigits(year);

  // Send only what changed
  display.partialUpdate(true);

  // An update takes a fraction of a second, so a fixed delay would let the clock drift
  // and skip seconds. Instead, keep asking the clock until the second has changed.
  uint8_t shownSecond = second;
  while (second == shownSecond) {
    display.rtc.getTime(&hour, &minute, &second, &subSeconds, NULL, NULL);
  }
}

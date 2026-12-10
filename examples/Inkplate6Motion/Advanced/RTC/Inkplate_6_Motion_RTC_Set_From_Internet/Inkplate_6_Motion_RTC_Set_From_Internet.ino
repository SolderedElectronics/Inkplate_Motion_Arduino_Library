/**
 **************************************************
 * @file        Inkplate_6_Motion_RTC_Set_From_Internet.ino
 * @brief       Set the clock of the Inkplate 6MOTION from the internet, then show
 *              the time, the weekday and the date.
 *
 * @details     Connection: none. Needs a Wi-Fi network.
 *
 * Requirements:
 * - Board:      Soldered Inkplate 6MOTION
 * - Hardware:   Inkplate 6MOTION, USB cable, Wi-Fi network
 * - Extra:      Wi-Fi network name and password, set in the sketch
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

// Pull in the libraries: Inkplate, the font file that sits next to this sketch, and JSON
#include <InkplateMotion.h>
#include "SourceSans3_24.h"
#include <ArduinoJson.h>

// The name and the password of your Wi-Fi network
#define ssid ""
#define pass ""

// Your time zone, as the time service names it
const char *timeZone = "Europe/Zagreb";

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

// Ask a web address for JSON and read the answer into the document.
// Returns false if anything goes wrong.
bool getJson(String address, JsonDocument &document) {
  WiFiClient client;
  if (!client.begin(address.c_str()) || !client.GET()) {
    client.end();
    return false;
  }

  // The answer arrives in pieces. Collect them all into one piece of text.
  String answer = "";
  char piece[512];
  while (client.available()) {
    int length = client.read(piece, sizeof(piece));
    for (int i = 0; i < length; i++) {
      answer += piece[i];
    }
  }
  client.end();

  // The answer is JSON text. Turn it into something you can pick values out of.
  DeserializationError error = deserializeJson(document, answer);
  return !error;
}

// setup() runs once, right after the board powers on or resets
void setup() {
  display.begin(INKPLATE_BLACKWHITE);
  display.clearDisplay();
  display.setFont(&SourceSans3_24);
  display.setTextColor(BLACK, WHITE);
  display.setTextSize(3);

  // Wi-Fi runs on a second chip on the board. Start it, then join the network.
  WiFi.init();
  WiFi.setMode(INKPLATE_WIFI_MODE_STA);
  WiFi.begin((char *)ssid, (char *)pass);
  while (!WiFi.connected()) {
    delay(500);
  }

  // Ask the time service for the time in your time zone. Try again if the service is busy.
  JsonDocument now;
  String address = "https://timeapi.io/api/Time/current/zone?timeZone=" + String(timeZone);
  while (!getJson(address, now)) {
    delay(2000);
  }

  // The service names the weekday. Find its number, 1 for Monday to 7 for Sunday.
  int weekday = 1;
  for (int i = 1; i <= 7; i++) {
    if (String(weekdayNames[i]) == String((const char *)now["dayOfWeek"])) {
      weekday = i;
    }
  }

  // Set the clock, then turn the Wi-Fi off: the clock keeps the time by itself
  display.rtc.begin(RTC_HOURFORMAT_24);
  display.rtc.setTime(now["hour"], now["minute"], now["seconds"], 0);
  display.rtc.setDate(now["day"], now["month"], (int)now["year"] - 2000, weekday);
  WiFi.power(false);

  // From here on, the clock as in T18, five times the normal size
  display.setTextSize(5);
  display.setFullUpdateTreshold(59);
  display.display();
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

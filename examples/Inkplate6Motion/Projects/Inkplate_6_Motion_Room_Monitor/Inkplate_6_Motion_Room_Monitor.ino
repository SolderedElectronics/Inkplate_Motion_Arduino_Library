/**
 **************************************************
 * @file        Inkplate_6_Motion_Room_Monitor.ino
 * @brief       A room monitor on the Inkplate 6MOTION that sleeps between
 *              readings. Every 10 minutes it wakes, shows the temperature and
 *              humidity with a graph of the last six hours, and sends one
 *              alert to your phone through ntfy.sh when the room gets too warm
 *              or too dry.
 *
 * @details     Connection: None. Needs a Wi-Fi network with internet access
 *              for the alerts.
 *
 * Requirements:
 * - Board:      Soldered Inkplate 6MOTION
 * - Hardware:   Inkplate 6MOTION, USB cable
 * - Extra:      Wi-Fi network with internet access, ntfy app or ntfy.sh
 * - Serial:     Not required
 *
 * How to use:
 * 1) In Boards Manager -> Inkplate MOTION Boards, select "Soldered Inkplate
 *    6MOTION" from Tools -> Board.
 * 2) Fill in your Wi-Fi name and password, and pick your own ntfy topic.
 * 3) Upload the sketch to Inkplate 6MOTION.
 * 4) The sketch runs as described above.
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

// The name and the password of your Wi-Fi network
#define WIFI_SSID ""
#define WIFI_PASS ""

// Your topic on ntfy.sh, as in A7
const char *topicUrl = "https://ntfy.sh/inkplate-6motion-change-this-name";

// The limits: warmer than maxTemperature or drier than minHumidity sends an alert
const float maxTemperature = 26.0;
const float minHumidity = 30.0;

// Minutes between two readings
const int sleepMinutes = 10;

// How many readings the graph shows: 36 readings, 10 minutes apart, are six hours
const int HISTORY = 36;

// Everything that has to last through sleep, kept together so it fits in the backup RAM in one piece
struct Memory {
  int count;                  // How many readings are stored, up to HISTORY
  float temperatures[HISTORY]; // The readings, oldest first
  bool alertSent;             // true once an alert has gone out, until the room is back within the limits
};
Memory memory;

// The object that stands for the screen
Inkplate display;

// Puts the whole board into its deepest sleep, as in T15
void goToSleep() {
  display.peripheralState(INKPLATE_PERIPHERAL_ALL, false);
  HAL_PWREx_EnterSTANDBYMode(PWR_D3_DOMAIN);
  HAL_PWREx_EnterSTANDBYMode(PWR_D2_DOMAIN);
  HAL_PWREx_EnterSTANDBYMode(PWR_D1_DOMAIN);
}

// Joins the network and sends one message, as in A7. Wi-Fi is only switched on when there is
// something to send, which saves the battery.
bool sendAlert(String text) {
  WiFi.init();
  WiFi.setMode(INKPLATE_WIFI_MODE_STA);
  WiFi.begin((char *)WIFI_SSID, (char *)WIFI_PASS);
  unsigned long start = millis();
  while (!WiFi.connected()) {
    // Give up after 30 seconds and try again on the next wake-up
    if (millis() - start > 30000) {
      return false;
    }
    delay(500);
  }
  WiFiClient client;
  bool sent = client.begin((char *)topicUrl) && client.addHeader((char *)"Title: Room alert") &&
              client.POST(text.c_str(), text.length());
  char piece[256];
  while (client.available()) {
    client.read(piece, sizeof(piece));
  }
  client.end();
  return sent;
}

// Draws the stored temperatures as a line, with the lowest and highest written on the left
void drawGraph() {
  const int left = 160;
  const int right = 960;
  const int top = 380;
  const int bottom = 660;

  // Find the lowest and the highest reading, so the line fills the height of the graph
  float lowest = memory.temperatures[0];
  float highest = memory.temperatures[0];
  for (int i = 1; i < memory.count; i++) {
    lowest = min(lowest, memory.temperatures[i]);
    highest = max(highest, memory.temperatures[i]);
  }
  // Keep at least one degree between them, so small changes do not look huge
  if (highest - lowest < 1.0) {
    highest = lowest + 1.0;
  }

  display.drawRect(left, top, right - left, bottom - top, BLACK);
  display.setTextSize(1);
  display.setCursor(60, top);
  display.print(highest, 1);
  display.setCursor(60, bottom - 24);
  display.print(lowest, 1);
  display.setCursor(left, bottom + 10);
  display.print("Last 6 hours");

  // One point every (right - left) / (HISTORY - 1) pixels, joined by lines 3 pixels thick
  for (int i = 1; i < memory.count; i++) {
    int x0 = left + (i - 1) * (right - left) / (HISTORY - 1);
    int x1 = left + i * (right - left) / (HISTORY - 1);
    int y0 = bottom - (memory.temperatures[i - 1] - lowest) * (bottom - top) / (highest - lowest);
    int y1 = bottom - (memory.temperatures[i] - lowest) * (bottom - top) / (highest - lowest);
    for (int d = -1; d <= 1; d++) {
      display.drawLine(x0, y0 + d, x1, y1 + d, BLACK);
    }
  }

  // A dot on the newest reading, so even the first one shows
  int last = memory.count - 1;
  int xLast = left + last * (right - left) / (HISTORY - 1);
  int yLast = bottom - (memory.temperatures[last] - lowest) * (bottom - top) / (highest - lowest);
  display.fillCircle(xLast, yLast, 6, BLACK);
}

// setup() runs once, right after the board powers on, resets or wakes up
void setup() {
  Serial.begin(115200);
  display.begin(INKPLATE_BLACKWHITE);
  display.setFont(&SourceSans3_24);
  display.setTextColor(BLACK);

  // As in T15: after a wake-up the memory comes from the backup RAM, otherwise it starts empty
  bool wokeFromSleep = __HAL_PWR_GET_FLAG(PWR_FLAG_SB);
  __HAL_PWR_CLEAR_FLAG(PWR_FLAG_SB);
  display.rtc.begin(RTC_HOURFORMAT_24);
  // The alarm needs a clock that has been set once. Any time will do, because the alarm only counts minutes from now.
  if (!display.rtc.isRTCSet()) {
    display.rtc.setTime(0, 0, 0, 0);
    display.rtc.setDate(1, 1, 26, 4);
  }
  if (wokeFromSleep) {
    display.rtc.readFromBackupRAM(0, &memory, sizeof(memory));
  } else {
    memory.count = 0;
    memory.alertSent = false;
  }

  // Take a reading, as in T12
  display.peripheralState(INKPLATE_PERIPHERAL_SHTC3, true);
  delay(100);
  display.shtc3.begin();
  display.shtc3.update();
  float temperature = display.shtc3.toDegC();
  float humidity = display.shtc3.toPercent();

  // Add it to the end of the list. When the list is full, everything moves one place
  // towards the start, and the oldest reading drops off.
  if (memory.count == HISTORY) {
    for (int i = 1; i < HISTORY; i++) {
      memory.temperatures[i - 1] = memory.temperatures[i];
    }
    memory.count--;
  }
  memory.temperatures[memory.count] = temperature;
  memory.count++;

  // Too warm or too dry? Send one alert, and no more until the room is back within the limits.
  bool tooWarm = temperature > maxTemperature;
  bool tooDry = humidity < minHumidity;
  String status = "Within the limits";
  if (tooWarm || tooDry) {
    String text = "";
    if (tooWarm) {
      text += "Too warm: " + String(temperature, 1) + " C. ";
    }
    if (tooDry) {
      text += "Too dry: " + String(humidity, 0) + " %.";
    }
    status = text;
    if (!memory.alertSent) {
      memory.alertSent = sendAlert(text);
      Serial.println(memory.alertSent ? "Alert sent" : "The alert did not go out");
    }
  } else {
    memory.alertSent = false;
  }

  // Draw the readings, the status and the graph
  display.clearDisplay();
  display.setTextSize(4);
  display.setCursor(60, 40);
  display.print(temperature, 1);
  display.print(" C");
  display.setCursor(560, 40);
  display.print(humidity, 0);
  display.print(" %");
  display.setTextSize(1);
  display.setCursor(60, 250);
  display.print(status);
  if (memory.alertSent) {
    display.print("  (alert sent)");
  }
  drawGraph();
  display.display();

  // Keep the memory for the next wake-up
  display.rtc.writeToBackupRAM(0, &memory, sizeof(memory));

  // Wake again sleepMinutes from now. The mask compares only the minutes and seconds.
  uint8_t hour, minute, second;
  uint32_t subSeconds;
  display.rtc.getTime(&hour, &minute, &second, &subSeconds, NULL, NULL);
  int alarmMinute = (minute + sleepMinutes) % 60;
  display.rtc.checkForAlarm(true);
  display.rtc.enableAlarm(0, 0, alarmMinute, second, RTC_ALARM_A, RTC_ALARMMASK_DATEWEEKDAY | RTC_ALARMMASK_HOURS);
  display.rtc.enableAlarmInterrupt(NULL);

  goToSleep();
}

// loop() never runs: every wake-up starts the sketch from setup() again
void loop() {
}

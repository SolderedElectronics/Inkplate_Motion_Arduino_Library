/**
 **************************************************
 * @file        Inkplate_6_Motion_Deep_Sleep.ino
 * @brief       Show the wake-up count and why the Inkplate 6MOTION woke up, then
 *              sleep again until 30 seconds pass or WAKE is pressed.
 *
 * @details     Connection: none. Power and upload over USB-C.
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

// The object that stands for the screen
Inkplate display;

// How long to sleep, in seconds. Up to 59, because the alarm below only looks at the seconds.
const int sleepSeconds = 30;

// Puts the whole board into its deepest sleep. The sketch stops here, and the next
// wake-up starts it again from the top, as if the board had just been switched on.
void goToSleep() {
  display.peripheralState(INKPLATE_PERIPHERAL_ALL, false);
  HAL_PWREx_EnterSTANDBYMode(PWR_D3_DOMAIN);
  HAL_PWREx_EnterSTANDBYMode(PWR_D2_DOMAIN);
  HAL_PWREx_EnterSTANDBYMode(PWR_D1_DOMAIN);
}

// setup() runs once, right after the board powers on, resets or wakes up
void setup() {
  display.begin(INKPLATE_BLACKWHITE);
  display.setFont(&SourceSans3_24);
  display.setTextColor(BLACK, WHITE);
  display.setTextSize(5);

  // The microcontroller remembers whether it is waking from sleep. After switching on or
  // an upload it is not. Read that, then clear it for the next time.
  bool wokeFromSleep = __HAL_PWR_GET_FLAG(PWR_FLAG_SB);
  __HAL_PWR_CLEAR_FLAG(PWR_FLAG_SB);

  // The clock keeps running in sleep, and so does a small memory next to it, the backup RAM.
  // The counter lives there. It starts at 0 and goes up by one on every wake-up.
  display.rtc.begin(RTC_HOURFORMAT_24);
  int counter = 0;
  if (wokeFromSleep) {
    display.rtc.readFromBackupRAM(0, &counter, sizeof(counter));
    counter = counter + 1;
  }
  display.rtc.writeToBackupRAM(0, &counter, sizeof(counter));

  // The clock remembers whether its alarm went off. If not, the WAKE button woke the board.
  bool byTimer = display.rtc.checkForAlarm(true);

  // Show the counter and the reason
  display.clearDisplay();
  display.setCursor(250, 230);
  display.print("Woken: ");
  display.print(counter);
  display.setCursor(250, 430);
  if (counter == 0) {
    display.print("First start");
  } else if (byTimer) {
    display.print("Timer");
  } else {
    display.print("WAKE button");
  }
  display.display();

  // Set the alarm sleepSeconds from now. The mask tells the clock to compare only the
  // seconds, so the alarm goes off when the seconds reach that value.
  uint8_t hour, minute, second;
  uint32_t subSeconds;
  display.rtc.getTime(&hour, &minute, &second, &subSeconds, NULL, NULL);
  int alarmSecond = (second + sleepSeconds) % 60;
  display.rtc.enableAlarm(0, 0, 0, alarmSecond, RTC_ALARM_A,
                          RTC_ALARMMASK_DATEWEEKDAY | RTC_ALARMMASK_HOURS | RTC_ALARMMASK_MINUTES);
  display.rtc.enableAlarmInterrupt(NULL);

  // The WAKE button can wake the board too. It is wake-up pin 4, and a press pulls it low.
  // Disarm it first, which clears what is left from the last wake-up, then arm it again.
  HAL_PWR_DisableWakeUpPin(PWR_WAKEUP_PIN4);
  HAL_PWR_EnableWakeUpPin(PWR_WAKEUP_PIN4_LOW);

  goToSleep();
}

// loop() never runs: every wake-up starts the sketch from setup() again
void loop() {
}

/**
 **************************************************
 * @file        Inkplate_6_Motion_Phone_Message.ino
 * @brief       Send the room's temperature and humidity from the Inkplate
 *              6MOTION to your phone. The screen shows the readings on two
 *              cards, with a thermometer and a drop. Press WAKE and they
 *              arrive on your phone as a notification, through ntfy.sh, a free
 *              service that needs no account.
 *
 * @details     Connection: None. Needs a Wi-Fi network with internet access.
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

// Your topic on ntfy.sh. Anyone who knows the name can read it, so pick one nobody will guess,
// and subscribe to the same name in the ntfy app on your phone.
const char *topicUrl = "https://ntfy.sh/inkplate-6motion-change-this-name";

// The object that stands for the screen
Inkplate display;

// The last readings, and how many messages have been sent
float temperature = 0;
float humidity = 0;
int sentCount = 0;

// When the readings were last taken
unsigned long lastReading = 0;

// Reads the sensor from T12
void readSensor() {
  display.shtc3.update();
  temperature = display.shtc3.toDegC();
  humidity = display.shtc3.toPercent();
  lastReading = millis();
}

// Prints text so that it ends at x. getTextBounds() measures the text first.
void printRight(const char *text, int x, int y) {
  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  display.setCursor(x - w, y);
  display.print(text);
}

// A card: a frame with round corners, 3 pixels thick
void drawCard(int x, int y) {
  for (int d = 0; d < 3; d++) {
    display.drawRoundRect(x + d, y + d, 430 - 2 * d, 400 - 2 * d, 24 - d, BLACK);
  }
}

// A thermometer with its middle at x and its top at y. The column rises from 0 C at the bottom to 40 C at the top.
void drawThermometer(int x, int y) {
  for (int d = 0; d < 3; d++) {
    display.drawRoundRect(x - 20 + d, y + d, 40 - 2 * d, 230 - 2 * d, 20 - d, BLACK);
  }
  display.fillCircle(x, y + 250, 38, BLACK);
  int height = constrain(temperature, 0, 40) * 200 / 40;
  display.fillRect(x - 10, y + 215 - height, 20, height + 20, BLACK);
}

// A drop with its tip at x, y: a triangle on top of a circle
void drawDrop(int x, int y) {
  display.fillTriangle(x, y, x - 46, y + 110, x + 46, y + 110, BLACK);
  display.fillCircle(x, y + 130, 50, BLACK);
}

// Draws the two cards and the line at the bottom, which shows status
void drawScreen(const char *status) {
  char text[20];
  display.clearDisplay();

  // The heading, with a line under it
  display.setTextSize(2);
  display.setCursor(60, 90);
  display.print("In this room");
  display.fillRect(60, 134, 904, 3, BLACK);

  // The temperature card
  drawCard(60, 150);
  drawThermometer(140, 200);
  display.setTextSize(3);
  display.setCursor(210, 360);
  display.print(temperature, 1);
  display.print(" C");
  display.setTextSize(1);
  display.setCursor(210, 420);
  display.print("Temperature");

  // The humidity card
  drawCard(534, 150);
  drawDrop(630, 250);
  display.setTextSize(3);
  display.setCursor(720, 360);
  display.print(humidity, 0);
  display.print(" %");
  display.setTextSize(1);
  display.setCursor(720, 420);
  display.print("Humidity");

  // The line at the bottom: what WAKE does, or that a message is on its way, and the count
  display.setTextSize(2);
  display.setCursor(60, 650);
  display.print(status);
  sprintf(text, "Sent: %d", sentCount);
  printRight(text, 964, 650);
  display.partialUpdate(true);
}

// Sends one message to the topic. The text of the message is the body of a POST request,
// and the Title header puts a title above it in the notification.
bool sendMessage() {
  String body = "Room: " + String(temperature, 1) + " C, " + String(humidity, 0) + " % humidity";

  WiFiClient client;
  bool sent = client.begin((char *)topicUrl) && client.addHeader((char *)"Title: Inkplate 6MOTION") &&
              client.POST(body.c_str(), body.length());
  // Read the answer to the end, even though this sketch does not need it
  char piece[256];
  while (client.available()) {
    client.read(piece, sizeof(piece));
  }
  client.end();
  return sent;
}

// setup() runs once, right after the board powers on or resets
void setup() {
  display.begin(INKPLATE_BLACKWHITE);
  display.setFont(&SourceSans3_24);
  display.setTextColor(BLACK);
  pinMode(INKPLATE_WAKE, INPUT_PULLUP);

  // The temperature and humidity sensor from T12
  display.peripheralState(INKPLATE_PERIPHERAL_SHTC3, true);
  delay(100);
  display.shtc3.begin();

  // Join the network, as in T21
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(100, 330);
  display.print("Joining the Wi-Fi...");
  display.display(true);
  WiFi.init();
  WiFi.setMode(INKPLATE_WIFI_MODE_STA);
  WiFi.begin((char *)WIFI_SSID, (char *)WIFI_PASS);
  while (!WiFi.connected()) {
    delay(500);
  }

  display.setFullUpdateTreshold(29);
  readSensor();
  drawScreen("Press WAKE to send");
}

// loop() runs over and over
void loop() {
  if (digitalRead(INKPLATE_WAKE) == LOW) {
    drawScreen("Sending...");
    // Count the message only when it went out, and say so on the screen when it did not
    const char *status = "Press WAKE to send";
    if (sendMessage()) {
      sentCount++;
    } else {
      status = "Not sent, press WAKE again";
    }
    readSensor();
    drawScreen(status);
    while (digitalRead(INKPLATE_WAKE) == LOW) {
      delay(10);
    }
  }

  // Fresh readings on the screen every 30 seconds
  if (millis() - lastReading > 30000) {
    readSensor();
    drawScreen("Press WAKE to send");
  }
}

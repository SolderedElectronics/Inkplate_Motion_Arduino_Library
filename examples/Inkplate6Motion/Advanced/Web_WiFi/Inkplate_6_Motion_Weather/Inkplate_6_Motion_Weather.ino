/**
 **************************************************
 * @file        Inkplate_6_Motion_Weather.ino
 * @brief       Show the current weather in a city on the Inkplate 6MOTION, from
 *              the free Open-Meteo service.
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

// The city to show the weather for. Use only its name, without spaces.
const char *city = "Osijek";

// The object that stands for the screen
Inkplate display;

// Turn the weather code of Open-Meteo into a few words
const char *describe(int code) {
  if (code == 0) return "Clear sky";
  if (code <= 3) return "Partly cloudy";
  if (code <= 48) return "Fog";
  if (code <= 57) return "Drizzle";
  if (code <= 67) return "Rain";
  if (code <= 77) return "Snow";
  if (code <= 82) return "Rain showers";
  if (code <= 86) return "Snow showers";
  return "Thunderstorm";
}

// Stop with a message on the screen
void fail(const char *message) {
  display.println(message);
  display.display();
  while (true) {
    delay(1000);
  }
}

// Ask a web address for JSON once and read the answer into the document.
// Returns false if anything goes wrong.
bool tryGetJson(String address, JsonDocument &document) {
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

// A web service sometimes does not answer, so ask up to three times, 2 seconds apart
bool getJson(String address, JsonDocument &document) {
  for (int attempt = 1; attempt <= 3; attempt++) {
    if (tryGetJson(address, document)) {
      return true;
    }
    delay(2000);
  }
  return false;
}

// setup() runs once, right after the board powers on or resets
void setup() {
  display.begin(INKPLATE_BLACKWHITE);
  display.clearDisplay();
  display.setFont(&SourceSans3_24);
  display.setTextColor(BLACK, WHITE);
  display.setTextSize(2);
  display.setCursor(50, 50);

  // Wi-Fi runs on a second chip on the board. Start it, then join the network.
  WiFi.init();
  WiFi.setMode(INKPLATE_WIFI_MODE_STA);
  WiFi.begin((char *)ssid, (char *)pass);
  while (!WiFi.connected()) {
    delay(500);
  }

  // Ask Open-Meteo's search for the position of the city
  JsonDocument place;
  if (!getJson("https://geocoding-api.open-meteo.com/v1/search?count=1&name=" + String(city), place)) {
    fail("Could not look up the city");
  }
  if (place["results"].isNull()) {
    fail("City not found");
  }
  float latitude = place["results"][0]["latitude"];
  float longitude = place["results"][0]["longitude"];

  // Ask Open-Meteo for the current weather at that position
  JsonDocument weather;
  String weatherUrl = "https://api.open-meteo.com/v1/forecast?latitude=" + String(latitude, 4) +
                      "&longitude=" + String(longitude, 4) +
                      "&current=temperature_2m,relative_humidity_2m,wind_speed_10m,weather_code&timezone=auto";
  if (!getJson(weatherUrl, weather)) {
    fail("Could not get the weather");
  }

  // Pick out the values we want
  float temperature = weather["current"]["temperature_2m"];
  int humidity = weather["current"]["relative_humidity_2m"];
  float wind = weather["current"]["wind_speed_10m"];
  int code = weather["current"]["weather_code"];

  // Draw the card: one line for each value, all in the same size
  display.clearDisplay();
  display.setTextSize(4);

  display.setCursor(106, 73);
  display.print(city);

  display.setCursor(106, 203);
  display.print("Temperature: ");
  display.print(temperature, 1);
  display.print(" C");

  display.setCursor(106, 333);
  display.print(describe(code));

  display.setCursor(106, 463);
  display.print("Humidity: ");
  display.print(humidity);
  display.print(" %");

  display.setCursor(106, 593);
  display.print("Wind: ");
  display.print(wind, 1);
  display.print(" km/h");

  // Send the frame buffer to the screen
  display.display();
}

// loop() runs over and over. This sketch has nothing to repeat.
void loop() {
}

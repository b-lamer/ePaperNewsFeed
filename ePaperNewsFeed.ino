#include <TFT_eSPI.h>

#include <TFT_eSPI.h>

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiMulti.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "TFT_eSPI.h"

WiFiMulti wifiMulti;
HTTPClient http;

#ifdef EPAPER_ENABLE
EPaper epaper;
#endif

struct Article {
  String title;
  String desc;
};

int padding = 10; //Verticle padding
int artCount = 2; //Number of articles

void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.println();

  epaper.begin();
  delay(8000);

  wifiMulti.addAP("SSID", "Password");
}

void loop() {
  epaper.fillScreen(TFT_WHITE);
  epaper.drawFastVLine(epaper.width() / 2, padding + 5, epaper.height() - padding * 2 - 10, TFT_BLACK);
  String payload = "";
  if ((wifiMulti.run() == WL_CONNECTED)) {
    Serial.print("[HTTP] begin...\n");
    http.begin("https://www.bleepingcomputer.com/feed/");

    int httpCode = http.GET();
    if (httpCode > 0) {
      Serial.printf("[HTTP] GET... code: %d\n", httpCode);
      if (httpCode == HTTP_CODE_OK) {
        payload = http.getString();
        //Serial.println(payload);
      }
    } else {
      Serial.printf("[HTTP] GET... failed, error: %s\n", http.errorToString(httpCode).c_str());
    }
    http.end();
  }

  Article articles[artCount];
  int startIndex = payload.indexOf("<item>") + 6;
  for (int i = 0; i < artCount;){
    int endIndex = payload.indexOf("</item>", startIndex);
    if(payload.substring(payload.indexOf("<dc:creator>", startIndex) + 12, payload.indexOf("<dc:creator>", startIndex) + 24) != "Sponsored by"){ //Filters out sponsored articles
      articles[i] = {payload.substring(payload.indexOf("<title>", startIndex) + 7, payload.indexOf("</title>", startIndex)), payload.substring(payload.indexOf("<description>", startIndex) + 22, payload.indexOf("[...]", startIndex)) };
      box(20, epaper.height() / artCount * i + padding, articles[i]);
      i++;
    }
    startIndex = endIndex + 7;
  }

  Serial.print("[HTTP] begin column 2...\n");
  http.begin("https://www.cisa.gov/sites/default/files/feeds/known_exploited_vulnerabilities.json");  //HTTP

  int httpCode = http.GET();
  if (httpCode > 0) {
    Serial.printf("[HTTP] GET... code: %d\n", httpCode);
    if (httpCode == HTTP_CODE_OK) {
      Stream& stream = http.getStream();
      Article cArticles[artCount];
      for (int i = 0; i < artCount; i++) {
        stream.find("\"vulnerabilityName\": \"");
        cArticles[i].title = stream.readStringUntil('"');
        stream.find("\"shortDescription\": \"");
        cArticles[i].desc = stream.readStringUntil('"');
        box(epaper.width() / 2 + 20, epaper.height() / artCount * i + padding, cArticles[i]);
      }
    } else {
      Serial.printf("[HTTP] GET... failed, error: %s\n", http.errorToString(httpCode).c_str());
    }
    http.end();
  }
  epaper.update();
  delay(100000);
  ESP.deepSleep(3600e6); // Sleeps for 1 hr (Measured in microseconds)
}

void wrap(String words, int maxwidth, int x, int y) {
  epaper.setCursor(x, epaper.getCursorY());
  words.trim();
  String newline = "";
  while (words.length() > 0) {
    if (epaper.textWidth(newline + words.substring(0, words.indexOf(" "))) <= maxwidth) {
      newline = newline + words.substring(0, words.indexOf(" ") + 1);
      if (words.indexOf(" ") != -1) {
        words = words.substring(words.indexOf(" ") + 1);
      } else {
        newline = newline + words;
        words = "";
      }
    } else {
      epaper.println(newline);
      epaper.setCursor(x, epaper.getCursorY());
      newline = "";
    }
  }
  epaper.println(newline);
  epaper.setTextFont(2);
  epaper.println("");
}

void box(int x, int y, const Article& article) {
  int boxWidth = epaper.width()/2-40;
  epaper.drawRoundRect(x, y, boxWidth, epaper.height() / artCount - padding * 2, 10, TFT_BLACK);
  epaper.setCursor(x + 5, y + 10);
  epaper.setTextFont(4);
  wrap(article.title, boxWidth, x + 5, 0);
  epaper.drawFastHLine(x, epaper.getCursorY() - epaper.fontHeight(), boxWidth, TFT_BLACK);
  wrap(article.desc, boxWidth, x + 5, 0);
  epaper.update();
}
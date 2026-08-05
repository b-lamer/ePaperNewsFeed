## Overview
This gets BleepingComputer news articles and CISA KEV's (Known Exploited Vulnerabilities) and prints them out in 2 columns on an arduino epaper display. Updates hourly, turns off between updates to save battery and have a clean reset.<br>
<br>
This will likely only work on the [seeed studio 7.5" epaper display](https://www.seeedstudio.com/XIAO-7-5-ePaper-Panel-p-6416.html?srsltid=AfmBOooSh9fRKcHceLUfRFF2jxdQrHNs_HA2Ys6neEd3Rk_9zRFfFAYr) due to driver differences, so if you can work through that you may be able to get it working on other devices. <br>

[This article](https://wiki.seeedstudio.com/xiao_075inch_epaper_panel_arduino/) should be consulted before trying to set up this specific board. If you'd rather not, these steps are needed:
* Install Arduino IDE
* Download [Seeed GFX library](https://github.com/Seeed-Studio/Seeed_Arduino_LCD) zip

### Setup:<br>
1. In Arduino IDE, add the following URL to File > Preferences > Additional Board Manager URLs: `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
2. Add Seeed GFX library in Sketch > Include Library > Add ZIP library
3. In Tools: set Port to your COM port for the connected board, and set Board to "XIAO_ESP32C3"
4. Finally, update your local wifi settings in the ePaperNewsFeed.ino file under the setup(), after uploading you should be good to go.

--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
## Example
<br>
<br>
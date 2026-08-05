## Overview
This gets BleepingComputer news articles and CISA KEV's (Known Exploited Vulnerabilities) and prints them out in 2 columns on an arduino epaper display. Updates hourly, turns off between updates to save battery and have a clean reset.<br>
<br>
This will likely only work on the [seeed studio 7.5" epaper display](https://www.seeedstudio.com/XIAO-7-5-ePaper-Panel-p-6416.html?srsltid=AfmBOooSh9fRKcHceLUfRFF2jxdQrHNs_HA2Ys6neEd3Rk_9zRFfFAYr) due to the driver specifying that board. If you can work through that you may be able to get it working on other devices. Besides the board specific code, it should (hypothetically) work on any TFT_eSPI board. <br>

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
Here is how it looks on the seeed Studio's 7.5" ePaper display. No cords needed besides very rarely charging the battery.
<br>
<img width="1458" height="1080" alt="image0 (1)" src="https://github.com/user-attachments/assets/2f87b6ea-89a0-4c24-ae9e-67131a74949c" />
<br>

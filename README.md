# ESP32 LED Web Server

A simple web server running on an ESP32 (WROOM) that lets you control the onboard LED from your phone's browser over your local WiFi network.

## Features

- ESP32 connects to your home WiFi network
- Hosts a lightweight webpage with ON / OFF buttons
- Tapping a button toggles the onboard LED in real time (no page reload)
- Access it from any device on the same network — phone, laptop, tablet, etc.

## Hardware

- ESP32 WROOM dev board
- Onboard LED on **GPIO2** (default for most ESP32 WROOM boards — check your specific board if the LED doesn't respond)

## Requirements

- [VS Code](https://code.visualstudio.com/)
- [PlatformIO IDE extension](https://platformio.org/install/ide?install=vscode)
- A 2.4GHz WiFi network (ESP32 does not support 5GHz networks)

## Setup

1. Clone this repository:
   ```bash
   git clone https://github.com/YOUR_USERNAME/esp32-led-webserver.git
   ```

2. Open the project folder in VS Code with PlatformIO installed.

3. Open `src/main.cpp` and update your WiFi credentials:
   ```cpp
   const char* ssid = "YOUR_WIFI_SSID";
   const char* password = "YOUR_WIFI_PASSWORD";
   ```

4. Connect your ESP32 via USB, then build and upload using PlatformIO:
   - Click the **checkmark** icon (Build) in the PlatformIO toolbar, or
   - Click the **arrow** icon (Upload)

5. Open the Serial Monitor (baud rate: `115200`) to view connection status. If nothing appears, press the **EN/RESET** button on the board.

6. Once connected, the Serial Monitor will print the ESP32's IP address:
   ```
   Connected! IP address: 192.168.1.42
   ```

7. On your phone (connected to the **same WiFi network**), open a browser and go to:
   ```
   http://192.168.1.42
   ```
   (using the IP address printed in your own Serial Monitor)

8. Tap **ON** / **OFF** to control the LED.

## Notes

- Your ESP32's IP address may change after a reboot unless you set a static IP or configure a DHCP reservation on your router.
- If using Chrome, make sure to type the full address including `http://` — Chrome may otherwise try to force HTTPS or treat the input as a search query.
- Do not commit your real WiFi credentials to a public repository. Consider moving them to a separate config file excluded via `.gitignore` if you plan to share this repo publicly.

## License

MIT — feel free to use and modify.

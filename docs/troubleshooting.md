# Troubleshooting

## Common Issues
-   **No OLED display:** Check the board selection in the Arduino IDE. It should be "Heltec WiFi LoRa 32(V3)".
-   **Short range:** Verify the antenna connection. Increase the spreading factor in `firmware/config.h`.
-   **GPS not working:** Check the wiring and ensure the GPS module has a clear view of the sky.
-   **Messages lost:** Reduce the distance between devices and check the frequency settings in `firmware/config.h`.

## Debug Commands
You can uncomment the following lines in `firmware/LoRa_Messenger.ino` to print debug information to the serial monitor:

```cpp
Serial.println("RSSI: " + String(radio.getRSSI()));
Serial.println("Battery: " + String(getBatteryVoltage()));
Serial.println("GPS: " + getLocation());
```

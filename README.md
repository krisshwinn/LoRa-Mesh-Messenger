# LoRa Mesh Messenger

## 🎯 Project Brief
Build a long-range text messaging system that works without any infrastructure (no Wi-Fi, no cellular). Devices communicate directly using LoRa radio waves and form a mesh network to extend range.

## 📦 Hardware Components
- Heltec WiFi LoRa 32 V3 (x3) - Main board
- NEO-6M GPS Module (x3) - Optional for location sharing
- Lithium Battery (x3) - 18650 or LiPo
- USB-C Cables - For programming/power

## 🚀 Quick Start Guide
1.  **Flash Devices:**
    -   Connect Heltec board via USB.
    -   Select board: "Heltec WiFi LoRa 32(V3)".
    -   Upload `firmware/LoRa_Messenger.ino` to each device.
    -   Change `deviceID` in `firmware/config.h` to a unique name (e.g., NODE_A, NODE_B, NODE_C).
2.  **Test Communication:**
    -   Power all devices.
    -   Press the USER button on Device A.
    -   The message appears on Devices B and C.
    -   Move devices apart to test the range.
3.  **Add GPS (Optional):**
    -   Connect GPS modules.
    -   Uncomment GPS code sections in `firmware/LoRa_Messenger.ino`.
    -   Messages will include location data.

## Demo Presentation
-   **Mesh Network:** Remove the middle device, and the message still delivers.
-   **Long Range:** Test across a building or parking lot.
-   **GPS Integration:** Show location on a map.
-   **Power Efficiency:** Demonstrate sleep mode.
-   **No Infrastructure:** Highlight independence from Wi-Fi/cellular.

## 💰 Cost Breakdown
-   Heltec WiFi LoRa 32 V3: $15 × 3 = $45
-   GPS Modules: $10 × 3 = $30 (optional)
-   Batteries: $5 × 3 = $15
-   **Total:** ~$90 (with GPS), ~$60 (without GPS)

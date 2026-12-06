<h1 align="center">🚦 Smart Toll Plaza</h1>

<p align="center">
  <b>A working model of an automatic toll gate — tap an RFID card, the balance is deducted and the barrier opens.</b>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Arduino%20Nano-00878F?style=for-the-badge&logo=arduino&logoColor=white" />
  <img src="https://img.shields.io/badge/RFID-RC522-1E90FF?style=for-the-badge" />
  <img src="https://img.shields.io/badge/ESP32--CAM-E7352C?style=for-the-badge&logo=espressif&logoColor=white" />
  <img src="https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" />
</p>

<p align="center">
  <img src="images/toll-plaza-2.jpg" width="48%" alt="Smart Toll Plaza model" />
  &nbsp;
  <img src="images/toll-plaza.jpg" width="48%" alt="Smart Toll Plaza" />
</p>

---

## 📖 About

A scale model of an automatic toll plaza. Each vehicle carries an **RFID card** with a stored balance. When it reaches the gate, the system reads the card, checks and deducts the toll, shows the result on an **OLED screen** and lifts a **servo-driven barrier**. An **ESP32-CAM** captures an image of the vehicle.

I designed the full circuit myself (Arduino Nano based) and 3D-printed a speed breaker for the model.

## ✨ Features

- 📇 **MFRC522 RFID reader** over SPI for card identification
- 💾 **Card balances in EEPROM** — they survive power loss
- 🖥️ **OLED status display** (balance, paid, insufficient funds)
- 🚧 **Servo barrier gates** and a traffic-light signal
- 📷 **ESP32-CAM image capture** with a built-in web server
- 🗂️ SD card logging
- 🛠️ Full circuit diagram, component list and cost breakdown included

## 🧩 How it works

```mermaid
flowchart TD
    C[🚗 Vehicle taps card] --> R[RC522 reads UID]
    R --> K{Known card?}
    K -- No --> X[OLED: Unknown card<br/>🔴 Gate stays closed]
    K -- Yes --> BAL{Balance ≥ toll?}
    BAL -- No --> Y[OLED: Low balance<br/>🔴 Gate stays closed]
    BAL -- Yes --> D[Deduct toll<br/>save to EEPROM]
    D --> G[OLED: Paid + new balance<br/>🟢 Servo opens gate]
    G --> CAM[📷 ESP32-CAM captures image]
```

## 🔌 Wiring (Arduino Nano)

| Module | Pins |
|---|---|
| MFRC522 RFID | SS → D10, RST → D9, MOSI → D11, MISO → D12, SCK → D13 |
| SH1106 OLED (I²C) | SDA → A4, SCL → A5 |
| Gate servo | D6 |
| Power | 7805 regulator → 5 V rail |

Full schematic: **[hardware/circuit_diagram.pdf](hardware/circuit_diagram.pdf)**

<p align="center">
  <img src="images/toll-plaza-circuit.jpg" width="70%" alt="Circuit" />
</p>

## 📁 Project structure

```
smart-toll-plaza/
├── firmware/
│   ├── toll_plaza_final/     # ⭐ Final version: RFID + EEPROM balances + OLED + servo
│   ├── toll_plaza_v1/        # First version
│   ├── read_rfid/            # Read card UIDs (use this to register your cards)
│   └── esp32_cam_capture/    # ESP32-CAM image capture web server
├── hardware/
│   ├── circuit_diagram.pdf
│   ├── circuit_diagram_2.pdf
│   ├── component_list.pdf
│   ├── cost_breakdown.pdf
│   └── speed_breaker.gcode   # 3D-printed speed breaker
└── images/
```

## 🚀 Getting started

1. Install libraries: `MFRC522` · `Adafruit GFX` · `Adafruit SH110X` · `Servo`
2. Upload `firmware/read_rfid` and note the UID of each card.
3. Add each card to the `users[]` list (name, card UID, phone) and its starting balance to `initialBalance[]` in `firmware/toll_plaza_final/toll_plaza_final.ino`, then upload it to the Arduino Nano.
4. *(Optional)* Open `firmware/esp32_cam_capture`, set your Wi-Fi, and flash it to the ESP32-CAM using an FTDI adapter.

---

<p align="center">
  Made with ❤️ by <a href="https://github.com/K-Mahabub"><b>Mahabub Alam</b></a> ·
  <a href="https://mdmahabub.com">Portfolio</a> ·
  <a href="https://www.linkedin.com/in/mdmahabub-alam">LinkedIn</a>
</p>

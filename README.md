# Smart Classroom Automation System (Bluetooth Controlled)

An Arduino Nano–based embedded prototype designed to reduce wasted electricity from lights and fans left running in empty classrooms. Built and validated for **FUSION 2026** (24-Hour Hardware Hackathon) at **KPR Institute of Engineering and Technology (KPRIET)**.

- **Theme:** Smart Campus and Automation
- **Problem Statement:** Lights and fans left running in empty classrooms
- **Event:** FUSION 2026 — KPRIET, Arasur, Coimbatore
- **Team Members:**
  - Gokul S V S (`26EC076`)
  - Kishorkumar V (`26EC089`)
  - Neshitha D (`26CE041`)
  - Rahini K (`26BM041`)
  - Thaksitha S.S (`26BM054`)

---

## Key Features
- **Bidirectional Occupancy Counting:** Dual IR sensors track people entering and exiting to maintain a live headcount.
- **Daylight-Aware Lighting:** An LDR sensor keeps lights off when natural ambient light is already sufficient.
- **Automated Load Control:** A 2-channel 5V relay module automatically switches light and fan loads based on occupancy and light level.
- **HC-05 Bluetooth Control:** Smartphone control for `Light ON/OFF`, `Fan ON/OFF`, and `Auto Mode` without needing Wi-Fi or internet.
- **OLED Status Display & Buzzer:** A 0.96" I2C SSD1306 OLED shows occupancy count, active mode, and load status, paired with a buzzer for alerts.
- **Manual Override:** A physical push button provides a direct backup switch.

---

## Bill of Materials
| Component | Specification / Role |
| :--- | :--- |
| Microcontroller | Arduino Nano (ATmega328P) |
| Occupancy Sensors | 2× IR Obstacle Sensors (Entry / Exit) |
| Light Sensor | LDR Sensor Module |
| Display | 0.96" I2C OLED Display (SSD1306) |
| Switching | 2-Channel 5V Relay Module |
| Wireless Module | HC-05 Bluetooth Module |
| Loads / Actuators | DC Fan Motor w/ blade, 5V LED w/ 220Ω resistor |
| Feedback & Input | Mini Buzzer, Push Button (Manual Override) |
| Power Supply | USB / 18650 Battery Pack w/ TP4056 |

---

## How It Works
1. **Occupancy = 0:** Both light and fan relays automatically turn **OFF**.
2. **Occupancy > 0 (Auto Mode):**
   - **Fan:** Turns **ON**.
   - **Light:** Turns **ON** only when the LDR detects low ambient daylight.
3. **Bluetooth / Manual Override:** Loads can be toggled anytime through the HC-05 Bluetooth app or the physical push button, and switched back to Auto Mode.

---

## Prototype Gallery

### Project Poster
![Project Poster](poster.jpeg)

### Working Prototype
![Smart Classroom Prototype](prototype_image.jpeg)

### Demo Video
<video src="prototype_video.mp4" controls width="100%"></video>

*(If the video does not play inline on your browser, click [`prototype_video.mp4`](prototype_video.mp4) to view or download it.)*

---

## Project Files
| File | Description |
| :--- | :--- |
| [`smart_classroom.ino`](smart_classroom.ino) | Arduino Nano source code |
| [`project_report.pdf`](project_report.pdf) | Full FUSION 2026 project report |
| [`circuit diagram.txt`](circuit%20diagram.txt) | Text-based circuit wiring & connection notes |
| [`poster.jpeg`](poster.jpeg) | Project showcase poster |
| [`prototype_image.jpeg`](prototype_image.jpeg) | Hardware prototype photo |
| [`prototype_video.mp4`](prototype_video.mp4) | Working demo video |

---

## Future Scope
- Multi-room monitoring dashboard with energy-usage logging
- Custom PCB design to replace jumper/breadboard wiring
- Higher-rated relay/SSR stages for full-scale AC classroom lights and fans
-

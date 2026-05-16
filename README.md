# SmartParkingIOT Starter (ESP32 + Ultrasonic + React Frontend)

This repository contains starter firmware for an ESP32 that reads distance from an ultrasonic sensor and sends it as JSON to an HTTP endpoint.

The intended architecture is:

- **ESP32 firmware (this repo)** reads distance values
- **React frontend** receives or fetches parking status from your backend/API
- **Backend/API** acts as the bridge between ESP32 and React UI

> Current firmware posts to: `http://172.31.153.23:5173/api/distance`

---

## 1) What is in this repository

- `sketch_aug19a.ino`:
  - Connects ESP32 to Wi-Fi
  - Reads ultrasonic sensor distance on pins:
    - `TRIG_PIN = 26`
    - `ECHO_PIN = 33`
  - Sends `POST` request every 5 seconds with payload:

```json
{"distance": 123.45}
```

---

## 2) Hardware and software requirements

- ESP32 board
- HC-SR04 (or compatible) ultrasonic sensor
- Jumper wires / breadboard
- Arduino IDE (or PlatformIO)
- A backend/API endpoint reachable from ESP32 and frontend
- Node.js (for React frontend)

---

## 3) Configure and upload ESP32 firmware

Open `sketch_aug19a.ino` and update these values:

- `ssid`
- `password`
- `serverUrl` (should point to your backend/API endpoint)

Then:

1. Connect ESP32 via USB
2. Select board and port in Arduino IDE
3. Upload sketch
4. Open Serial Monitor at `115200` baud
5. Confirm you see:
   - Wi-Fi connected
   - Distance readings
   - HTTP response codes

---

## 4) Backend/API contract for React integration

The ESP32 sends:

- **Method:** `POST`
- **Path:** `/api/distance` (or whatever you set in `serverUrl`)
- **Content-Type:** `application/json`
- **Body:** `{ "distance": number }`

Your backend should:

1. Accept and validate incoming distance values
2. Store latest value (memory or database)
3. Expose an endpoint React can read (example: `GET /api/parking-status`)
4. Optionally expose live updates with WebSockets/SSE

Recommended response for React:

```json
{
  "distance": 18.2,
  "occupied": true,
  "updatedAt": "2026-05-16T18:00:00Z"
}
```

---

## 5) Create React frontend

You can scaffold a frontend with Vite:

```bash
npm create vite@latest smart-parking-frontend -- --template react
cd smart-parking-frontend
npm install
npm run dev
```

In the React app:

1. Create a service to call your API (e.g. `GET /api/parking-status`)
2. Poll every few seconds or subscribe to live updates
3. Show parking state in UI:
   - **Occupied** when distance is below a threshold (example: `< 25 cm`)
   - **Available** otherwise
4. Display last update time and raw distance for debugging

---

## 6) End-to-end test flow

1. Start backend/API
2. Start React frontend
3. Power ESP32 and ensure it reaches Wi-Fi
4. Watch backend logs for incoming `POST /api/distance`
5. Confirm React updates when object distance changes in front of sensor

---

## 7) Notes

- Make sure ESP32 and backend are reachable on the same network (or publicly routed if secure).
- For production use, add authentication, input validation, and HTTPS/TLS.
- Keep secrets out of source control (move Wi-Fi credentials to safer configuration management where possible).


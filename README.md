# Chennai Flight: ESP32 joystick flight game

Fly a plane over Chennai at sunset, steered by a real joystick wired to an ESP32. The game is a single web page (Three.js) that reads the ESP32 over USB using Chrome's Web Serial. No app, no server-side code.

![Gameplay](docs/screenshot.png)

- Weave past buildings and gopurams, duck under flyovers, fly over Marina beach
- Fly through gold rings for points; consecutive rings build a combo up to x5
- 60 seconds, 3 lives, boost by pressing the stick
- Sound effects generated in the browser (no audio files)
- Arrow keys work too, so you can play without the hardware

## Parts

| Part | Notes |
|---|---|
| ESP32 dev board (30-pin, micro-USB) | Any ESP32 DevKit works |
| Joystick module (KY-023 style: GND, +5V, VRx, VRy, SW) | Comes in most "37 in 1" Arduino sensor kits |
| 5 jumper wires | Female-to-male if using a breadboard, female-to-female if not |
| Breadboard (optional) | |
| Micro-USB **data** cable | Charge-only cables won't work |

## Step 1: Wire it

With the ESP32 on a breadboard, USB pointing toward you, the wide board usually covers every hole on one side. That's fine: **all five wires go on the left side**.

| Wire | Joystick pin | ESP32 pin | Job |
|---|---|---|---|
| Red | +5V | **D33** | Power. The code sets D33 to 3.3V |
| Black | GND | **GND** | Ground |
| Yellow | VRx | **D34** | Left / right |
| Blue | VRy | **D35** | Up / down |
| Green | SW | **D32** | Stick press (button) |

> **Never connect the joystick to VIN.** VIN is 5V and can damage the ESP32's input pins.
> If you have a free hole beside **3V3**, you can use 3V3 for power instead of D33. The code works either way.

New to breadboards? Open `docs/wiring-trainer.html` in a browser. It's an interactive lesson: tap holes to see which ones are connected, tap the ESP32's legs to learn what each does, and practise placing the wires.

## Step 2: Install the tools

Option A, **Arduino IDE 2** (easiest):
1. Install Arduino IDE 2 from arduino.cc.
2. **Settings → Additional boards manager URLs**: `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
3. **Boards Manager** → install **esp32 by Espressif Systems**.
4. **Tools → Board → ESP32 Dev Module**, and **Tools → Port** → the `usbserial` / `COM` port.

Option B, **arduino-cli** (terminal):
```bash
brew install arduino-cli            # macOS; see arduino.cc for Windows/Linux
arduino-cli config init
arduino-cli config add board_manager.additional_urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli core update-index
arduino-cli core install esp32:esp32
```

If the port doesn't show up: try another cable first, then install the CP210x or CH340 driver (whichever chip is next to the board's USB port).

## Step 3: Upload the controller code

Arduino IDE: open `controller/controller.ino` and click **Upload**.

arduino-cli:
```bash
arduino-cli compile -b esp32:esp32:esp32 controller
arduino-cli upload  -b esp32:esp32:esp32:UploadSpeed=115200 -p <your-port> controller
```

- Stuck on `Connecting....`? Hold the **BOOT** button until the upload starts.
- Upload fails partway with "No more data to read"? Use the slower upload speed (`UploadSpeed=115200`, or **Tools → Upload Speed → 115200** in the IDE).

## Step 4: Test the joystick

Open the Serial Monitor at **115200** baud. Don't touch the stick while the board starts (it measures the centre). You should see:

```
0.0,0.0,0        <- at rest
45.0,0.0,0       <- pushed fully right
0.0,-45.0,0      <- pushed fully down
0.0,0.0,1        <- stick pressed
```

Values stuck at 0 even when you move it? Upload `tools/rawtest/rawtest.ino`. At rest it should print X and Y around 1500–2200. Readings near 0 mean the red (power) wire isn't connected; jumpy readings mean a loose signal wire.

**Close the Serial Monitor before playing:** only one program can use the port at a time.

## Step 5: Play

Web Serial needs Chrome (or Edge) and a page served from `localhost`:

```bash
cd chennai-flight-esp32
python3 -m http.server 8765
```

Open **http://localhost:8765/game.html** in Chrome, click **Connect controller**, choose the ESP32's port, then press the stick to start.

| Control | Action |
|---|---|
| Stick left / right | Steer |
| Stick up / down | Climb / dive |
| Hold stick pressed (or Space) | Boost |
| Arrow keys / WASD | Steer without the ESP32 |
| M | Sound on / off |

Up/down feels backwards? Tick **Invert up/down** on the start screen.

## How it works

```
Joystick --(analog voltages)--> ESP32 --(USB serial, "roll,pitch,button" 50x/sec)--> Chrome (Web Serial) --> Three.js game
```

- `controller/controller.ino` reads the two joystick axes (12-bit ADC), measures the centre at startup, applies a deadzone, scales each axis to −45…45 and prints `roll,pitch,button` every 20 ms.
- `game.html` opens the port with `navigator.serial`, parses each line, smooths the input and flies the plane. The city is generated in 200-unit segments ahead of the plane and removed behind it.
- The ±45 output range is the same a tilt sensor would give, so you can swap the joystick for an MPU6050 gyro later by changing only the firmware.

## Files

| File | What it is |
|---|---|
| `game.html` | The whole game |
| `controller/controller.ino` | ESP32 joystick firmware |
| `tools/rawtest/rawtest.ino` | Raw-reading diagnostic sketch |
| `docs/wiring-trainer.html` | Interactive breadboard and wiring lesson |

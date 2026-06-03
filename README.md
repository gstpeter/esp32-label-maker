# ESP32 Label Maker

Firmware for an ESP32-based thermal label printer using UART/ESC-POS commands. Build reproducibly with Docker and PlatformIO.

## Hardware

| Component | Default assumption |
|-----------|-------------------|
| MCU | ESP32 Dev Module |
| Printer | TTL UART thermal (ESC/POS), e.g. PNP-500 / GOOJPRT class |
| UART | ESP32 UART2 — GPIO 16 (RX2), GPIO 17 (TX2) |
| Baud rate | 19200 (change in `platformio.ini` if your printer uses 9600) |
| Printer power | Separate 5–9 V supply — do not power the print head from the ESP32 |

### Wiring

- ESP32 **GPIO 17 (TX2)** → printer **RX**
- ESP32 **GPIO 16 (RX2)** → printer **TX**
- **GND** common between ESP32 and printer
- Printer **VCC** from its own power supply

## Quick start

### Build with Docker (recommended)

```powershell
cd "C:\Users\gstpeter\Desktop\DFE Docs\ESP32"
.\scripts\build.ps1
```

Interactive dev shell:

```powershell
.\scripts\build.ps1 -Action dev
```

Or directly:

```powershell
docker compose -f docker/docker-compose.yml run --rm build
```

Firmware output: `.pio/build/esp32dev/firmware.bin`

### Flash from host (Windows)

USB flashing from Docker on Windows is unreliable. Install [PlatformIO](https://platformio.org/) locally, then:

```powershell
pio run -t upload
pio device monitor
```

### Serial commands (USB debug @ 115200)

After upload, open the serial monitor and type:

| Command | Example |
|---------|---------|
| `HELP` | Show commands |
| `TEST` | Print smoke-test label + QR |
| `TEXT <msg>` | `TEXT Hello World` |
| `FEED [n]` | `FEED 3` |
| `BARCODE <text>` | `BARCODE ESP32-LABEL` |

On boot, a smoke-test label is printed automatically.

## Project layout

```
ESP32/
├── docker/           # Dockerfile + compose
├── scripts/          # build.ps1 helper
├── src/main.cpp      # Firmware
├── platformio.ini    # Board, libs, pins
└── .github/workflows # CI
```

## GitHub

After installing the GitHub CLI (`winget install GitHub.cli`):

```powershell
gh auth login
.\scripts\setup-github.ps1
```

Use `-Visibility private` for an internal-only repo.

## CI

GitHub Actions builds firmware in Docker on every push/PR to `main`.

## Roadmap

- Label templates (fixed layouts)
- Wi-Fi API for remote print jobs
- Web label designer

## License

MIT — see [LICENSE](LICENSE).

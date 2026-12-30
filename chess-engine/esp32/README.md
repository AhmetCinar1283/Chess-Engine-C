# ESP32 firmware

Stage 3 prototype: the chess engine on an ESP32-S3, played over USB serial.

- Board: YD-ESP32-23 v1.3, ESP32-S3-N16R8 (16 MB flash, 8 MB octal PSRAM).
- Toolchain: ESP-IDF v6.1.1 in `C:\esp\v6.1.1\esp-idf`.
- Use the USB-C port marked **COM** (CH343 USB-to-serial chip): `printf` comes out there.

## Every new terminal

```powershell
. C:\esp\v6.1.1\esp-idf\export.ps1
cd C:\Dev\MyProjects\Board-Games\chess-engine\esp32
```

`export.ps1` puts `idf.py` and the compiler on PATH, for this terminal only.

## Find the board's COM port

Device Manager → Ports (COM & LPT) → **USB-Enhanced-SERIAL CH343 (COMx)**.
Ignore the "Bluetooth" ports. Or in PowerShell:

```powershell
Get-CimInstance Win32_PnPEntity | Where-Object { $_.Name -match 'CH34' } | Select-Object Name
```

Last seen as **COM11**. The number can change on another USB socket.

## Commands

| Command | When |
|---|---|
| `idf.py build` | compile only (board not needed) |
| `idf.py -p COM11 flash` | write only to board |
| `idf.py -p COM11 flash monitor` | compile, write to the board, watch the output |
| `idf.py -p COM11 monitor` | watch only (code unchanged) |
| `idf.py menuconfig` | change settings (saved in `sdkconfig`) |
| `idf.py fullclean` | delete `build/` after strange build errors |

The program stays in flash after unplugging: reflash only after changing code.

## Inside the monitor

| Keys | Action |
|---|---|
| `Ctrl+]` | quit |
| `Ctrl+T` `Ctrl+R` | reset the board |
| `Ctrl+T` `Ctrl+F` | build and flash without leaving |
| `Ctrl+T` `Ctrl+H` | all shortcuts |

## If flashing fails to connect

Hold **BOOT**, press **RST** once, release BOOT, run the command again.

## Settings changed from the defaults (`sdkconfig`, commit it)

- Serial flasher config → Flash size: 16 MB
- Component config → ESP PSRAM → enabled, mode: Octal
- Compiler options → Optimization Level: performance (`-O2`)
- Component config → ESP System Settings → CPU frequency: 240 MHz
- Component config → ESP System Settings → Main task stack size: 32768
- Component config → ESP System Settings → Watch CPU0 Idle Task: off

## Source files (`main/`)

| File | Contents |
|---|---|
| `main.c` | `app_main` only |
| `console.c/.h` | keyboard input, screen codes (no chess) |
| `chess_tui.c/.h` | two-player game loop |
| `bench.c/.h` | perft speed test (type `perft` in the game) |

A new `.c` file goes into `SRCS` in `main/CMakeLists.txt`.

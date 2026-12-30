# Flashing the ESP-01S with the LC Technology adapter

The adapter normally has neither a flash button nor automatic reset. The module only enters flash mode if GPIO0 is connected to GND when it powers up.

## Module pins

```
GND   GPIO2   GPIO0   RX
TX    CH_PD   RST     VCC
```

GND and VCC are in diagonally opposite corners. Check against the markings on the board before adding the jumper, so that you do not short VCC.

## Steps

Run the commands in the project's folder (e.g. `blink/`), in the dev container.

1. Unplug the adapter from the USB port.
2. Connect GPIO0 to GND with a jumper or a push button.
3. Plug in the adapter. The module starts in flash mode and the LED does not blink.
4. Remove the jumper after a second or so; it is only needed during boot.
5. Check that the port is visible, usually as `/dev/ttyUSB0`:
   ```sh
   pio device list
   ```
6. Build and flash:
   ```sh
   pio run -t upload
   ```
   If the wrong port is selected, add `--upload-port /dev/ttyUSB0`.
7. Unplug the adapter, make sure the jumper is removed, and plug it in again.
8. Check that the program is running (in `blink` the LED blinks) and read the output (quit with Ctrl+C):
   ```sh
   pio device monitor
   ```

Steps 1–7 are needed every time you flash. A small button or switch between GPIO0 and GND makes it easier.

## Testing the connection to the board

`pio device list` only shows that the USB adapter works, not that the module responds. Query the module directly. The command only reads and changes nothing on the board.

1. Run `pio run` once in the project's folder, so that the tools are downloaded.
2. Put the module in flash mode (steps 1–3 above). Preferably keep GPIO0 connected to GND until the board has responded.
3. Run:
   ```sh
   pio pkg exec -p tool-esptoolpy -- esptool.py --port /dev/ttyUSB0 flash_id
   ```

This is what it looks like when it works:

```
Chip is ESP8266EX
...
MAC: AA:BB:CC:12:34:56
...
Detected flash size: 1MB
```

If you get `Timed out waiting for packet header`, see the troubleshooting section below. Put the module in flash mode again before flashing.

## Troubleshooting

- **`Timed out waiting for packet header`**: the module is probably not in flash mode. Check the jumper and start over from step 1. Rule of thumb: **one start in flash mode = one command**. If you have already run e.g. `flash_id`, you must unplug the adapter and start in flash mode again before flashing.
- **The program does not start after flashing**: the jumper is still in place, or the module has not been restarted. Repeat step 7.
- **The port is busy**: close `pio device monitor` before flashing.
- **The port is missing or `Permission denied`**: see the troubleshooting section in the [main README](../README.md).

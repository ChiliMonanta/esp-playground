# ESP-01S (ESP8266)

Projects for the ESP-01S in a "USB to ESP8266" adapter from LC Technology.

- [`blink/`](blink/): blinks the LED on GPIO2 and writes to the serial port (115200 baud)
- [`ota/`](ota/): template for flashing over wifi (OTA)
- [`ping/`](ping/): sends status to a server on your computer over HTTP

Run `pio run` in the project's folder to build. See [FLASHING.md](FLASHING.md) for how to flash.

Read the board's logs through the USB adapter (quit with Ctrl+C):

```sh
pio device monitor
```

Add `-f time -f log2file` to get timestamps and save the log to a file. Close the monitor before flashing, otherwise the port is busy.

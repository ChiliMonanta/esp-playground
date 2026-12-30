# esp32-playground

Experiments with ESP32 and ESP8266, built with [PlatformIO](https://platformio.org/) in a VS Code dev container.

- [`esp8266-s01/`](esp8266-s01/): projects for the ESP-01S (ESP8266)

## Getting started (Linux)

1. Install Podman, VS Code and the **Dev Containers** extension. Select Podman in your VS Code user settings (`settings.json`):
   ```json
   "dev.containers.dockerPath": "podman"
   ```
   Your user on the host must be in the group that owns the serial port, normally `dialout`. Check with `id`. If it is missing, run `sudo usermod -aG dialout $USER`, then log out and back in.
2. Install PlatformIO's udev rules on the **host** (once), so that regular users can access the USB serial ports:
   ```sh
   curl -fsSL https://raw.githubusercontent.com/platformio/platformio-core/develop/platformio/assets/system/99-platformio-udev.rules \
     | sudo tee /etc/udev/rules.d/99-platformio-udev.rules
   sudo udevadm control --reload-rules && sudo udevadm trigger
   ```
3. Open the folder in VS Code and choose **Reopen in Container**.
4. Plug in the board and check that it is visible in the container:
   ```sh
   ls /dev/ttyUSB* /dev/ttyACM*
   pio device list
   ```

The first build downloads the toolchain (a few hundred MB). It is stored in the `esp32-platformio` volume and is kept when the container is rebuilt.

## Troubleshooting

- **Permission denied on `/dev/ttyUSB0`**: run `ls -l /dev/ttyUSB0` and `id` on the **host**. You must be in the group that owns the port (`dialout`, or `uucp` on e.g. Arch). Add yourself as in step 1, log out and in, and restart the container. The container inherits your groups through `--group-add=keep-groups`. It is normal for the group to show as `nogroup` inside the container.
- **Docker instead of Podman**: `--group-add=keep-groups` only exists in Podman. The configuration in `.devcontainer/devcontainer.json` must be adapted for Docker.
- **No port at all**: check `dmesg | tail` on the host after plugging in the board. Some boards (CH340) just need a better USB cable; many cables are charge-only.

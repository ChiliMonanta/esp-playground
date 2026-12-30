# OTA: flashing over wifi

Template for projects that are updated wirelessly. Blinks the LED while waiting for updates.

## First time (through the adapter)

1. Create `secrets.h` and fill in your wifi details and an OTA password of your own:
   ```sh
   cp include/secrets.example.h include/secrets.h
   ```
2. Flash as described in [FLASHING.md](../FLASHING.md).
3. Restart the board: unplug the adapter and plug it in again **without** a jumper or pressed button. Releasing the button is not enough, because the board only reads it at power-up. Without a restart, OTA is refused with `Invalid bootstrapping state`.
4. Run `pio device monitor` and note the IP address after `Ready for OTA at`.

## Finding the board's IP address

The address is only printed once, when the board connects to wifi. If you missed it, run one of these:

| Where | Command |
|---|---|
| In the dev container | `getent hosts ESP-123456` |
| On the computer | `ping ESP-123456` |
| On the computer, if the router does not know the name | `ping esp8266-123456.local` |

Replace `123456` with the last six characters of your board's MAC address. It is shown by `flash_id`, see [FLASHING.md](../FLASHING.md#testing-the-connection-to-the-board).

## Firewall

During OTA the computer invites the board, which then connects back to the computer and downloads the program. If the computer has a firewall, it must let the board in:

| Port on the computer | Used for |
|---|---|
| TCP 8266 | the board downloads new code during OTA |

With `ufw`, run on the **computer**:

```sh
sudo ufw allow from 192.168.1.0/24 to any port 8266 proto tcp
```

Replace `192.168.1.0/24` with your own home network if it is different (shown by `ip route`). Check the rules with `sudo ufw status`. Do not open the ports in your router.

## After that (over wifi)

```sh
pio run -e ota -t upload --upload-port <IP address>
```

If your router knows the board's name, you can use that instead of the IP address, e.g. `--upload-port ESP-123456`.

The board then only needs power and wifi. The computer must be on the same network.

## Good to know

- Every new version must include the OTA code. Otherwise the next flash has to be done through the adapter.
- The program can be at most about 500 kB, because the old and new versions must fit at the same time.
- The ESP8266 only supports 2.4 GHz wifi.
- The board connects back to the computer on TCP port 8266. Rebuild the dev container if it was created before the port was added, and see [Firewall](#firewall) if the transfer does not start.
- Consider giving the board a fixed IP address in your router.

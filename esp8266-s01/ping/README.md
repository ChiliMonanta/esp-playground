# Ping: send status to a server

Every ten seconds the board sends a small JSON message to a server on your computer. The LED is lit as long as the latest ping succeeded. The project also includes OTA.

## 1. Start the server

Run on the **computer**, not in the dev container (only requires Python 3):

```sh
python3 server/server.py
```

Test the server from another terminal on the computer. The command looks up the computer's IP address by itself:

```sh
curl -d '{"device": "test"}' "http://$(hostname -I | awk '{print $1}'):8080/ping"
```

The response should be `ok`, and the message should appear in the server's terminal.

Show the IP address, which is also needed for `SERVER_URL` in step 2:

```sh
hostname -I
```

If several addresses are shown, the test uses the first one. Choose the one that belongs to your home network, often `192.168.x.x`.

### Firewall

If the computer has a firewall, it must let the board in on two ports:

| Port on the computer | Used for |
|---|---|
| TCP 8080 | the board sends pings to the server |
| TCP 8266 | the board downloads new code during OTA |

With `ufw`, run on the **computer**:

```sh
sudo ufw allow from 192.168.1.0/24 to any port 8080 proto tcp
sudo ufw allow from 192.168.1.0/24 to any port 8266 proto tcp
```

Replace `192.168.1.0/24` with your own home network if it is different (shown by `ip route`). Check the rules with `sudo ufw status`. Do not open the ports in your router.

## 2. Configure and flash the board

Run in the dev container, in the `ping/` folder.

1. Create `secrets.h` and fill in wifi, OTA password and `SERVER_URL` (the computer's IP address from step 1):
   ```sh
   cp include/secrets.example.h include/secrets.h
   ```
   If the board is already running `ota/`, you must use the **same OTA password** as there.

2. Find the board's IP address with one of these:

   | Where | Command |
   |---|---|
   | In the dev container | `getent hosts ESP-123456` |
   | On the computer | `ping ESP-123456` |
   | On the computer, if the router does not know the name | `ping esp8266-123456.local` |

   Replace `123456` with the last six characters of your board's MAC address. It is shown by `flash_id`, see [FLASHING.md](../FLASHING.md#testing-the-connection-to-the-board).

3. Flash over wifi:
   ```sh
   pio run -e ota -t upload --upload-port <board's IP>
   ```
   If your router knows the board's name, you can use that instead, e.g. `--upload-port ESP-123456`.

If the board has no OTA code yet, flash through the adapter instead of steps 2 and 3: put the board in flash mode as described in [FLASHING.md](../FLASHING.md), run `pio run -t upload`, and then restart the board **without** a jumper or pressed button.

The server should now show a line every ten seconds:

```
12:00:00  192.168.1.50  {"device": "esp01s", "uptime_s": 120, "rssi": -61}
```

## What the LED means

| LED | Meaning |
|---|---|
| Steady on | the server responded `ok` to the latest ping |
| Off | the latest ping failed, or no ping has been sent yet |

The LED does not blink for each ping. To test it, stop the server: the LED turns off at the next ping, within about ten seconds, and turns on again once the server is back.

If the board loses wifi, no pings are sent and the LED stays in its last state. It can therefore be lit even though the board is offline.

## Troubleshooting

- **`connection failed`** in `pio device monitor`: check the IP address, that the server is running, and that the [firewall](#firewall) allows TCP port 8080.
- **`connection failed` even though the server is running**: the server is probably running in the dev container (the VS Code terminal), where the board cannot reach it. Stop it, stop forwarding port 8080 in the **Ports** tab in VS Code, and start the server in a regular terminal on the computer.
- **`curl` works but the board does not**: the board may be on a guest network that cannot reach the computer.
- **The computer's IP address changes**: give it a fixed address in your router.

The server has no login or encryption. Only use it on your home network.

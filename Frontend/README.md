# Sentry Controller Monitor

With Node.js installed, run `node serve.mjs`. Open
[the local dashboard](http://127.0.0.1:8000) in desktop Chrome or Edge.
With the updated firmware running, close any serial terminal using the board,
click **Connect**, and choose the board's USB serial port. The dashboard opens
the port at 115200 baud and reads it without sending commands.

The XMC sends newline-delimited JSON on the debug UART. A version 1 PS2
snapshot has this shape:

```json
{"v":1,"type":"ps2","seq":1,"connected":true,"buttons":["R2"],"left":{"x":128,"y":96},"right":{"x":128,"y":128}}
```

Both stick fields are null in digital mode or after a failed poll. The
driver sends a snapshot on button changes, connection changes, and stick
movement of at least three counts since the previous snapshot. It also sends
an idle snapshot every 20 polls. Telemetry works with or without
`ENABLE_PRINTF`. Expand **Debug console** to see the firmware's UART logs
when logging is enabled. The firmware clears the console at the start of
each main-loop iteration. The browser routes JSON frames to the dashboard.

The XMC starts on Home. Use D-pad Left and Right to highlight a page, Cross to
open it, and Circle to return to Home.

In Game 1, aim using the manual stick controls, pulse the LED with R1, and
press SELECT to end the round. Enter a score from 0 to 9999 and then exactly
three letters. Move between keys with the D-pad, use Cross to activate a key,
START to confirm, and SELECT to clear the current input.

Game 2 uses a browser timer. The score starts at 9999 and drops by 50 points
per second, reaching zero at about 200 seconds.

Game 3 · Duos uses the Game 1 controls but adds a time bonus. One player watches the
retroreflective tape and calls out hits while the other aims and pulses the
LED. Each hit is worth 100 points, plus a time bonus of up to 400 points for
teams with at least one hit. The bonus decreases by one point every half-second. Team scores go to the separate Game 3 leaderboard.

Open Leaderboards from Home to browse all three game tables with L1 and R1.
The browser keeps the highest 16 entries per game in local storage. Use the
same browser profile and dashboard address and stay connected when submitting.

The firmware sends a version 1 compact `s` status snapshot every other main-loop
iteration and on a page or highlight change. The dashboard follows `page` and
`selected` and
shows the firmware's calibrated positions, clamped to −100 through +100, in
both views. Pan runs from right (−100) to left (+100). Tilt runs from down
(−100) to up (+100). In Automatic mode, the
canvas uses the same PixyCam block as the arm controller. Target coordinates
are the center of the block in the 316 × 208 image. The portrait canvas rotates
the frame clockwise so increasing camera X moves down and increasing camera Y
moves left. The gold crosshair marks the firmware alignment point at camera
coordinates (225, 104).

```json
{"v":1,"type":"s","seq":1,"p":"auto","s":"auto","a":2150,"b":1830,"n":-25,"m":-68,"c":"ok","t":{"s":1,"x":158,"y":104,"w":38,"h":24,"p":0}}
```

Status keys `p/s/a/b/n/m/c/t` stand for page, menu selection, pan ADC,
tilt ADC, calibrated pan, calibrated tilt, camera state, and target. Within
the target, `s` is the signature. The browser also accepts the earlier full-length status keys.

`t` is null for an empty detection or camera error. `c` is
`inactive` outside Automatic Mode.

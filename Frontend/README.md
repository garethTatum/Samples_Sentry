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
`ENABLE_PRINTF`. Diagnostic text and invalid frames are ignored.

The XMC starts on Home. Use D-pad Up and Down to highlight Controller
Telemetry, Manual Mode, or Automatic Mode. Press Cross to open the highlighted
page and Circle to return to Home. Home and Controller Telemetry idle the arm.

The firmware sends a version 1 `status` snapshot every other main-loop
iteration and on a page or highlight change. The dashboard follows `page` and
`selected` and
shows the firmware's calibrated positions, clamped to −100 through +100, in
both views. Pan runs from right (−100) to left (+100). Tilt runs from down
(−100) to up (+100). In Automatic mode, the
canvas uses the same PixyCam block as the arm controller. Target coordinates
are the center of the block in the 316 × 208 image.

```json
{"v":1,"type":"status","seq":1,"page":"auto","selected":"auto","pan_adc":2150,"tilt_adc":1830,"pan_position":-25,"tilt_position":-68,"camera":"ok","target":{"signature":1,"x":158,"y":104,"w":38,"h":24}}
```

`target` is null for an empty detection or camera error. `camera` is
`inactive` outside Automatic Mode.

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

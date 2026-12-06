import { BUTTONS, createLineReader, parseSnapshot } from "./protocol.mjs";

const connect = document.querySelector("#connect");
const status = document.querySelector("#status");
const indicators = new Map(BUTTONS.map((name) => {
  const item = document.createElement("li");
  item.textContent = name;
  document.querySelector("#buttons").append(item);
  return [name, item];
}));

let port;
let reader;
let session;
let lastMessage = 0;

function render(snapshot) {
  const available = snapshot?.connected === true;
  for (const [name, indicator] of indicators) {
    indicator.classList.toggle("pressed", available && snapshot.buttons.includes(name));
  }
  for (const side of ["left", "right"]) {
    const plot = document.querySelector(`#${side}`);
    const stick = available ? snapshot[side] : null;
    plot.classList.toggle("active", Boolean(stick));
    if (stick) {
      const dot = plot.querySelector("span");
      dot.style.left = `${stick.x / 255 * 100}%`;
      dot.style.top = `${stick.y / 255 * 100}%`;
    }
    document.querySelector(`#${side}-value`).textContent =
      stick ? `X ${stick.x} · Y ${stick.y}` : "Unavailable";
  }
}

async function listen(serialPort) {
  const decoder = new TextDecoder();
  const consume = createLineReader((line) => {
    const snapshot = parseSnapshot(line);
    if (!snapshot) return;
    lastMessage = performance.now();
    status.textContent = snapshot.connected
      ? `Controller connected · packet ${snapshot.seq}`
      : "Board connected · PS2 controller unavailable";
    render(snapshot);
  });

  let ending = "Disconnected";
  try {
    reader = serialPort.readable.getReader();
    while (true) {
      const { value, done } = await reader.read();
      if (done) break;
      consume(decoder.decode(value, { stream: true }));
    }
  } catch (error) {
    ending = `Serial connection ended · ${error.message}`;
  } finally {
    reader?.releaseLock();
    try {
      await serialPort.close();
    } catch {
      // The operating system may already have removed the port.
    }
    reader = null;
    port = null;
    session = null;
    render(null);
    status.textContent = ending;
    connect.textContent = "Connect";
    connect.disabled = false;
  }
}

connect.addEventListener("click", async () => {
  connect.disabled = true;
  if (session) {
    try {
      await reader?.cancel();
    } catch {
      // A physical disconnect can complete the read first.
    }
    await session;
    return;
  }

  try {
    const selectedPort = await navigator.serial.requestPort();
    await selectedPort.open({ baudRate: 115200 });
    port = selectedPort;
    lastMessage = performance.now();
    status.textContent = "Board connected · waiting for PS2 telemetry";
    connect.textContent = "Disconnect";
    session = listen(selectedPort);
    connect.disabled = false;
  } catch (error) {
    status.textContent = error.name === "NotFoundError" ? "Disconnected" : `Could not open port · ${error.message}`;
    connect.disabled = false;
  }
});

setInterval(() => {
  if (port && performance.now() - lastMessage > 3000) {
    render(null);
    status.textContent = "Board connected · no recent PS2 telemetry";
  }
}, 300);

if (!("serial" in navigator)) {
  connect.disabled = true;
  status.textContent = "Web Serial is unavailable. Open this localhost page in desktop Chrome or Edge.";
}

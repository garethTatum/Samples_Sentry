import { BUTTONS, MENU_PAGES, PIXY_WIDTH, PIXY_HEIGHT, createLineReader, parseSnapshot } from "./protocol.mjs";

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
let lastRobotMessage;
let lastControllerMessage;

function renderController(snapshot) {
  document.querySelector("#controller-status").textContent = snapshot
    ? snapshot.connected ? "PS2 controller connected" : "PS2 controller unavailable"
    : "PS2 controller";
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

function drawCamera(snapshot) {
  const canvas = document.querySelector("#camera");
  const context = canvas.getContext("2d");
  const target = snapshot?.target;
  const cameraStatus = document.querySelector("#camera-status");
  cameraStatus.textContent = target
    ? `Signature ${target.signature} · Center (${target.x}, ${target.y}) · ${target.w} × ${target.h} px`
    : snapshot?.camera === "error" ? "PixyCam read failed"
      : snapshot?.camera === "ok" ? "No block detected" : "Waiting for camera telemetry";

  context.setTransform(canvas.width / PIXY_WIDTH, 0, 0, canvas.height / PIXY_HEIGHT, 0, 0);
  context.fillStyle = "#10141c";
  context.fillRect(0, 0, PIXY_WIDTH, PIXY_HEIGHT);
  context.strokeStyle = "#344157";
  context.lineWidth = 0.5;
  context.beginPath();
  for (let x = 32; x < PIXY_WIDTH; x += 32) {
    context.moveTo(x, 0);
    context.lineTo(x, PIXY_HEIGHT);
  }
  for (let y = 32; y < PIXY_HEIGHT; y += 32) {
    context.moveTo(0, y);
    context.lineTo(PIXY_WIDTH, y);
  }
  context.stroke();

  if (target) {
    const left = target.x - target.w / 2;
    const top = target.y - target.h / 2;
    context.fillStyle = "rgba(120, 227, 191, 0.18)";
    context.fillRect(left, top, target.w, target.h);
    context.strokeStyle = "#78e3bf";
    context.lineWidth = 1.5;
    context.strokeRect(left, top, target.w, target.h);
  }
}

function renderRobot(snapshot) {
  const page = snapshot?.page ?? "home";
  document.querySelector("#home-view").hidden = page !== "home";
  document.querySelector("#sensors").hidden = page !== "auto" && page !== "manual";
  document.querySelector("#home-hint").hidden = page === "home";
  for (const destination of MENU_PAGES) {
    document.querySelector(`#${destination}-view`).hidden = page !== destination;
    const label = document.querySelector(`#menu-${destination}`);
    if (snapshot?.selected === destination) {
      label.setAttribute("aria-current", "true");
    } else {
      label.removeAttribute("aria-current");
    }
  }
  for (const axis of ["pan", "tilt"]) {
    const position = snapshot?.[`${axis}_position`];
    const reading = Number.isInteger(position) ? Math.max(-100, Math.min(100, position)) : undefined;
    const meter = document.querySelector(`#${axis}-meter`);
    meter.hidden = reading === undefined;
    meter.value = reading ?? 0;
    document.querySelector(`#${axis}-position`).textContent =
      reading === undefined ? "Unavailable" : reading > 0 ? `+${reading}` : String(reading);
  }
  drawCamera(snapshot);
}

async function listen(serialPort) {
  const decoder = new TextDecoder();
  const consume = createLineReader((line) => {
    const snapshot = parseSnapshot(line);
    if (!snapshot) return;
    lastMessage = performance.now();
    if (snapshot.type === "status") {
      lastRobotMessage = lastMessage;
      const pageNames = {
        home: "Home",
        telemetry: "Controller Telemetry",
        manual: "Manual Mode",
        auto: "Automatic Mode",
      };
      const controllerLost = document.querySelector("#controller-status").textContent === "PS2 controller unavailable";
      status.textContent = `Board connected · ${pageNames[snapshot.page]}${controllerLost ? " · PS2 controller unavailable" : ""}`;
      renderRobot(snapshot);
    } else {
      lastControllerMessage = lastMessage;
      if (lastRobotMessage === undefined) status.textContent = "Board connected · waiting for page telemetry";
      renderController(snapshot);
    }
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
    lastRobotMessage = undefined;
    lastControllerMessage = undefined;
    renderRobot(null);
    renderController(null);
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
    status.textContent = "Board connected · waiting for telemetry";
    connect.textContent = "Disconnect";
    session = listen(selectedPort);
    connect.disabled = false;
  } catch (error) {
    status.textContent = error.name === "NotFoundError" ? "Disconnected" : `Could not open port · ${error.message}`;
    connect.disabled = false;
  }
});

setInterval(() => {
  if (!port) return;
  const now = performance.now();
  if (lastRobotMessage !== undefined && now - lastRobotMessage > 3000) {
    lastRobotMessage = undefined;
    renderRobot(null);
    status.textContent = "Board connected · page telemetry stale";
  }
  if (lastControllerMessage !== undefined && now - lastControllerMessage > 3000) {
    lastControllerMessage = undefined;
    renderController(null);
  }
  if (now - lastMessage > 3000) {
    status.textContent = "Board connected · no recent telemetry";
  }
}, 300);

if (!("serial" in navigator)) {
  connect.disabled = true;
  status.textContent = "Web Serial is unavailable. Open this localhost page in desktop Chrome or Edge.";
}

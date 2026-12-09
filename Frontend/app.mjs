import { BUTTONS, MENU_PAGES, PIXY_WIDTH, PIXY_HEIGHT, createLineReader, parseSnapshot } from "./protocol.mjs";

// Match PIXY_TARGET_CENTER_X and PIXY_TARGET_CENTER_Y in pixycam_constants.h.
const PIXY_TARGET_X = 225;
const PIXY_TARGET_Y = 104;

const connect = document.querySelector("#connect");
const status = document.querySelector("#status");
const debugOutput = document.querySelector("#debug-output");
const debugLines = [];
const MAX_DEBUG_LINES = 200;
const indicators = new Map(BUTTONS.map((name) => {
  const item = document.createElement("li");
  item.textContent = name;
  document.querySelector("#buttons").append(item);
  return [name, item];
}));

const keyboard = [..."ABCDEFGHIJKLMNOPQRSTUVWXYZ", "Delete", "Submit"].map((key) => {
  const cell = document.createElement("span");
  cell.textContent = key;
  document.querySelector("#leaderboard-keys").append(cell);
  return cell;
});
let leaderboardSnapshot;

function renderLeaderboard(snapshot) {
  if (leaderboardSnapshot && snapshot && leaderboardSnapshot.key === snapshot.key
    && leaderboardSnapshot.initials === snapshot.initials && leaderboardSnapshot.score === snapshot.score
    && leaderboardSnapshot.message === snapshot.message
    && leaderboardSnapshot.entries.join(",") === snapshot.entries.join(",")) return;
  leaderboardSnapshot = snapshot;
  document.querySelector("#leaderboard-initials").textContent =
    (snapshot?.initials ?? "").padEnd(3, "_").split("").join(" ");
  keyboard.forEach((key, index) => {
    if (index === snapshot?.key) key.setAttribute("aria-current", "true");
    else key.removeAttribute("aria-current");
  });
  document.querySelector("#leaderboard-message").textContent = snapshot?.message ?? "";
  const entries = snapshot?.entries ?? [];
  document.querySelector("#leaderboard-names").textContent =
    entries.length ? [...entries].reverse().join(", ") : "No entries yet";
  const rows = entries.map((name, index) => {
    const row = document.createElement("tr");
    for (const value of [index + 1, name, snapshot.score - index]) {
      const cell = document.createElement("td");
      cell.textContent = value;
      row.append(cell);
    }
    return row;
  });
  document.querySelector("#leaderboard-scores").replaceChildren(...rows);
}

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

  // Rotate camera coordinates clockwise: +X is down and +Y is left.
  const scaleX = canvas.width / PIXY_HEIGHT;
  const scaleY = canvas.height / PIXY_WIDTH;
  context.setTransform(0, scaleY, -scaleX, 0, canvas.width, 0);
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

  const armLength = 8;
  context.beginPath();
  context.moveTo(PIXY_TARGET_X - armLength, PIXY_TARGET_Y);
  context.lineTo(PIXY_TARGET_X + armLength, PIXY_TARGET_Y);
  context.moveTo(PIXY_TARGET_X, PIXY_TARGET_Y - armLength);
  context.lineTo(PIXY_TARGET_X, PIXY_TARGET_Y + armLength);
  context.strokeStyle = "#10141c";
  context.lineWidth = 4;
  context.stroke();
  context.strokeStyle = "#ffd179";
  context.lineWidth = 1.5;
  context.stroke();
}

const TRACKING_WINDOW_MS = 10000;
let trackingSamples = [];
let trackingActive = false;
let pidBarRange = 25;

function renderPidBars(snapshot) {
  const extra = snapshot.target && Array.isArray(snapshot.pid_extra_milli)
    && snapshot.pid_extra_milli.length === 5 ? snapshot.pid_extra_milli : [];
  const values = [snapshot.target?.pan_p_milli, ...extra];
  const ids = ["pan-p", "pan-i", "pan-d", "tilt-p", "tilt-i", "tilt-d"];
  for (const value of values) {
    if (Number.isSafeInteger(value)) {
      pidBarRange = Math.max(pidBarRange, Math.ceil(Math.abs(value) / 25000) * 25);
    }
  }
  for (const [index, id] of ids.entries()) {
    const raw = values[index];
    const value = Number.isSafeInteger(raw) ? raw / 1000 : null;
    const bar = document.querySelector(`#pid-bar-${id}`);
    const width = value === null ? 0 : Math.abs(value) / pidBarRange * 50;
    bar.style.left = `${value < 0 ? 50 - width : 50}%`;
    bar.style.width = `${width}%`;
    bar.classList.toggle("is-negative", value < 0);
    document.querySelector(`#pid-value-${id}`).textContent = value === null ? "—" : value.toFixed(3);
  }
  document.querySelector("#pid-bar-scale").textContent =
    `−${pidBarRange} to +${pidBarRange} motor command units`;
}

function drawTrackingError(snapshot) {
  const layout = document.querySelector("#tracking-layout");
  const caption = document.querySelector("#tracking-window");
  if (snapshot?.page !== "auto") {
    trackingActive = false;
    layout.hidden = !trackingSamples.some((sample) => sample.pan !== null);
    layout.classList.toggle("is-paused", true);
    caption.textContent = "Frozen · Last 10 s captured";
    return;
  }

  if (!trackingActive) {
    trackingSamples = [];
    pidBarRange = 25;
  }
  trackingActive = true;
  layout.hidden = false;
  layout.classList.toggle("is-paused", false);
  caption.textContent = "Last 10 s";

  const now = performance.now();
  const start = now - TRACKING_WINDOW_MS;
  const block = snapshot.target;
  // Match the control loop's signs in native camera coordinates.
  const pan = block ? block.y - PIXY_TARGET_Y : null;
  const tilt = block ? PIXY_TARGET_X - block.x : null;
  trackingSamples.push({ time: now, pan, tilt });
  trackingSamples = trackingSamples.filter((sample) => sample.time >= start);

  document.querySelector("#tracking-error").textContent = block
    ? `Pan ${pan} px · Tilt ${tilt} px`
    : snapshot.camera === "error" ? "No camera sample reported" : "No block detected";

  renderPidBars(snapshot);

  const canvas = document.querySelector("#tracking-chart");
  const context = canvas.getContext("2d");
  if (!context) return;
  const left = 58;
  const right = canvas.width - 14;
  const top = 18;
  const bottom = canvas.height - 36;
  const range = Math.ceil(Math.max(25, ...trackingSamples.map(
    (sample) => Math.max(Math.abs(sample.pan ?? 0), Math.abs(sample.tilt ?? 0)),
  )) / 25) * 25;
  const y = (value) => top + ((range - value) / (2 * range)) * (bottom - top);

  context.fillStyle = "#10141c";
  context.fillRect(0, 0, canvas.width, canvas.height);
  context.strokeStyle = "#52657f";
  context.lineWidth = 1;
  context.font = "18px system-ui";
  context.fillStyle = "#aebcd1";
  for (const value of [range, 0, -range]) {
    context.beginPath();
    context.moveTo(left, y(value));
    context.lineTo(right, y(value));
    context.stroke();
    context.fillText(String(value), 8, y(value) + 6);
  }
  context.fillText("10 s ago", left, bottom + 26);
  context.fillText("Now", right - 37, bottom + 26);

  for (const [axis, color] of [["pan", "#78e3bf"], ["tilt", "#ffd179"]]) {
    context.strokeStyle = color;
    context.lineWidth = 2.5;
    context.beginPath();
    let previous;
    for (const sample of trackingSamples) {
      const value = sample[axis];
      if (value === null) {
        previous = undefined;
        continue;
      }
      const x = left + (sample.time - start) / TRACKING_WINDOW_MS * (right - left);
      if (previous !== undefined && sample.time - previous <= 1000) {
        context.lineTo(x, y(value));
      } else {
        context.moveTo(x, y(value));
        context.lineTo(x - 1, y(value));
      }
      previous = sample.time;
    }
    context.stroke();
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
  drawTrackingError(snapshot);
}

async function listen(serialPort) {
  const decoder = new TextDecoder();
  const consume = createLineReader((line) => {
    // A clear can also arrive before a log or JSON frame on older firmware.
    const parts = line.split("\x1b[2J\x1b[H");
    if (parts.length > 1) {
      debugLines.length = 0;
      debugOutput.textContent = "";
    }

    const content = parts.at(-1).trimEnd();
    const snapshot = parseSnapshot(content);
    if (!snapshot) {
      if (content.trimStart() && !content.trimStart().startsWith("{")) {
        debugLines.push(content.replace(/\x1b\[[0-?]*[ -/]*[@-~]/g, ""));
        if (debugLines.length > MAX_DEBUG_LINES) debugLines.shift();
        debugOutput.textContent = debugLines.join("\n");
        debugOutput.scrollTop = debugOutput.scrollHeight;
      }
      return;
    }
    lastMessage = performance.now();
    if (snapshot.type === "leaderboard") {
      renderLeaderboard(snapshot);
      return;
    }
    if (snapshot.type === "status") {
      lastRobotMessage = lastMessage;
      const pageNames = {
        home: "Home",
        telemetry: "Controller Telemetry",
        manual: "Manual Mode",
        auto: "Automatic Mode",
        leaderboard: "Testing Leaderboard",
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
    renderLeaderboard(null);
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
    await selectedPort.open({ baudRate: 230400 });
    port = selectedPort;
    debugLines.length = 0;
    debugOutput.textContent = "";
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

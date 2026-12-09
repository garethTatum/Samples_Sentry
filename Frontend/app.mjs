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

const LEADERBOARD_KEY = "sentry.gameLeaderboard.v1";
const LEADERBOARD_CAPACITY = 16;
const LETTER_KEYS = [..."ABCDEFGHIJKLMNOPQRSTUVWXYZ", "Delete", "Submit"];
const NUMBER_KEYS = [..."0123456789", "Delete", "Submit"];
let leaderboardNotice = "";
let lastLeaderboardMessage;
let displayedGame = 1;
let keyboard = [];
let keyboardPhase;
let timedRoundGame;
let timedRoundStarted;
let timedRoundElapsed;

function timedScore(elapsedMs) {
  return Math.max(0, 9999 - Math.floor(elapsedMs / 20));
}

function duosTimeBonus(elapsedMs, hits) {
  return hits > 0 ? Math.max(0, 400 - Math.floor(elapsedMs / 500)) : 0;
}

function resetTimedRound() {
  timedRoundGame = timedRoundStarted = timedRoundElapsed = undefined;
  for (const game of [2, 3]) {
    document.querySelector(`#game${game}-timer`).textContent = "0.00 s";
  }
}

function formatElapsed(elapsedMs) {
  return `${(elapsedMs / 1000).toFixed(2)} s`;
}

function updateTimedClock(now) {
  if (timedRoundStarted !== undefined && timedRoundElapsed === undefined) {
    document.querySelector(`#game${timedRoundGame}-timer`).textContent = formatElapsed(now - timedRoundStarted);
  }
}

function loadLeaderboard(game) {
  try {
    const entries = JSON.parse(localStorage.getItem(`${LEADERBOARD_KEY}.${game}`) ?? "[]");
    if (Array.isArray(entries)) {
      return entries.filter((entry) => typeof entry?.initials === "string"
        && /^[A-Z]{3}$/.test(entry.initials)
        && Number.isInteger(entry.score) && entry.score >= 0 && entry.score <= (game === 3 ? 1000300 : 9999));
    }
  } catch {
    leaderboardNotice = "Saved scores are unavailable in this browser.";
  }
  return [];
}

const gameEntries = new Map([1, 2, 3].map((game) => [game, loadLeaderboard(game)]));

function saveLeaderboardEntry({ game, initials, score }) {
  const ranked = [{ initials, score }, ...gameEntries.get(game)]
    .sort((a, b) => b.score - a.score).slice(0, LEADERBOARD_CAPACITY);
  gameEntries.set(game, ranked);
  try {
    localStorage.setItem(`${LEADERBOARD_KEY}.${game}`, JSON.stringify(ranked));
    leaderboardNotice = "Score saved in this browser.";
  } catch {
    leaderboardNotice = "Score added for this tab. Browser storage is unavailable.";
  }
  if (game === displayedGame) renderLeaderboardScores();
  document.querySelector("#leaderboard-message").textContent = leaderboardNotice;
}

function renderLeaderboard(snapshot) {
  const phase = snapshot?.phase;
  const editing = phase === "score" || phase === "name";
  if (snapshot && displayedGame !== snapshot.game) {
    displayedGame = snapshot.game;
    renderLeaderboardScores();
  }
  document.querySelector("#leaderboard-title").textContent = `Game ${displayedGame} Leaderboard`;
  let stage = "L1 / R1 to change games";
  if (editing && (snapshot.game === 2 || snapshot.game === 3)) {
    if (timedRoundGame !== snapshot.game || timedRoundElapsed === undefined) {
      stage = `No time captured · Return Home and restart Game ${snapshot.game}`;
    } else if (phase === "score") {
      stage = `Time: ${formatElapsed(timedRoundElapsed)} · Enter your team’s hit count`;
    } else if (snapshot.game === 3) {
      const bonus = duosTimeBonus(timedRoundElapsed, snapshot.score);
      stage = `Time: ${formatElapsed(timedRoundElapsed)} · ${snapshot.score} hits + ${bonus} bonus points · Final score: ${snapshot.score * 100 + bonus} · Enter three initials`;
    } else {
      stage = `Time: ${formatElapsed(timedRoundElapsed)} · Score: ${timedScore(timedRoundElapsed)} · Enter three initials`;
    }
  } else if (phase === "score") {
    stage = "Round complete · Enter your score";
  } else if (phase === "name") {
    stage = `Final score: ${snapshot.score} · Enter three initials`;
  }
  document.querySelector("#leaderboard-stage").textContent = stage;
  document.querySelector("#leaderboard-editor").hidden = !editing;
  if (editing) {
    if (keyboardPhase !== phase) {
      keyboardPhase = phase;
      const grid = document.querySelector("#leaderboard-keys");
      grid.classList.toggle("numeric", phase === "score");
      keyboard = (phase === "score" ? NUMBER_KEYS : LETTER_KEYS).map((label) => {
        const cell = document.createElement("span");
        cell.textContent = label;
        return cell;
      });
      grid.replaceChildren(...keyboard);
    }
    document.querySelector("#leaderboard-initials").textContent =
      snapshot.input.padEnd(phase === "score" ? 4 : 3, "_").split("").join(" ");
    keyboard.forEach((cell, index) => {
      if (index === snapshot.key) cell.setAttribute("aria-current", "true");
      else cell.removeAttribute("aria-current");
    });
  }
  document.querySelector("#leaderboard-message").textContent = snapshot
    ? snapshot.message || leaderboardNotice
    : "Waiting for leaderboard telemetry…";
}

function renderLeaderboardScores() {
  const game = displayedGame;
  const entries = gameEntries.get(game);
  document.querySelector("#leaderboard-names").textContent =
    entries.length ? entries.map((entry) => entry.initials).join(", ") : "No entries yet";
  const rows = entries.map(({ initials, score }, index) => {
    const row = document.createElement("tr");
    for (const value of [index + 1, initials, score]) {
      const cell = document.createElement("td");
      cell.textContent = value;
      row.append(cell);
    }
    const actions = document.createElement("td");
    const remove = document.createElement("button");
    remove.type = "button";
    remove.className = "score-remove";
    remove.textContent = "Remove";
    remove.setAttribute("aria-label", `Remove rank ${index + 1}: ${initials}, ${score} points`);
    remove.addEventListener("click", () => {
      if (!window.confirm(`Remove ${initials}’s ${score}-point entry from Game ${game}?`)) return;

      const remaining = entries.filter((_, entryIndex) => entryIndex !== index);
      try {
        localStorage.setItem(`${LEADERBOARD_KEY}.${game}`, JSON.stringify(remaining));
        gameEntries.set(game, remaining);
        leaderboardNotice = "Score removed.";
        renderLeaderboardScores();
      } catch {
        leaderboardNotice = "Could not remove the saved score. Browser storage is unavailable.";
      }
      document.querySelector("#leaderboard-message").textContent = leaderboardNotice;
    });
    actions.append(remove);
    row.append(actions);
    return row;
  });
  document.querySelector("#leaderboard-scores").replaceChildren(...rows);
}

renderLeaderboardScores();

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

function renderRobot(snapshot) {
  const page = snapshot?.page ?? "home";
  const home = document.querySelector("#home-view");
  const wasHidden = home.hidden;
  home.hidden = page !== "home";
  const tag = document.querySelector("#home-tile-tag");
  tag.hidden = page !== "home" || !snapshot?.selected;
  document.querySelector("#sensors").hidden = page !== "auto" && page !== "manual";
  document.querySelector("#home-hint").hidden = page === "home";
  for (const destination of MENU_PAGES) {
    document.querySelector(`#${destination}-view`).hidden = page !== destination;
    const label = document.querySelector(`#menu-${destination}`);
    if (snapshot?.selected === destination) {
      const selectionChanged = !label.hasAttribute("aria-current");
      label.setAttribute("aria-current", "true");
      if (page === "home") {
        tag.textContent = label.dataset.tag;
        if (selectionChanged || wasHidden) {
          const rail = document.querySelector("#home-tiles");
          rail.scrollLeft = label.offsetLeft + (label.offsetWidth - rail.clientWidth) / 2;
        }
      }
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
    if (snapshot.type === "game_phase") {
      timedRoundGame = snapshot.game;
      timedRoundStarted = lastMessage;
      timedRoundElapsed = undefined;
      updateTimedClock(lastMessage);
      return;
    }
    if (snapshot.type === "leaderboard_entry") {
      if (snapshot.game === 1) {
        saveLeaderboardEntry(snapshot);
      } else if (timedRoundGame === snapshot.game && timedRoundElapsed !== undefined) {
        const score = snapshot.game === 2 ? timedScore(timedRoundElapsed)
          : snapshot.score * 100 + duosTimeBonus(timedRoundElapsed, snapshot.score);
        saveLeaderboardEntry({ ...snapshot, score });
        resetTimedRound();
      } else {
        leaderboardNotice = `No time captured. Restart Game ${snapshot.game} while connected.`;
      }
      return;
    }
    if (snapshot.type === "leaderboard") {
      lastLeaderboardMessage = lastMessage;
      if (snapshot.game === timedRoundGame && snapshot.phase !== "browse"
        && timedRoundStarted !== undefined && timedRoundElapsed === undefined) {
        timedRoundElapsed = lastMessage - timedRoundStarted;
        document.querySelector(`#game${timedRoundGame}-timer`).textContent = formatElapsed(timedRoundElapsed);
      }
      renderLeaderboard(snapshot);
      return;
    }
    if (snapshot.type === "status") {
      lastRobotMessage = lastMessage;
      if (timedRoundGame !== undefined
        && snapshot.page !== `game${timedRoundGame}` && snapshot.page !== "leaderboard") {
        resetTimedRound();
      }
      const pageNames = {
        home: "Home",
        telemetry: "Controller Telemetry",
        manual: "Manual Mode",
        auto: "Automatic Mode",
        game1: "Game 1",
        game2: "Game 2 · Timed",
        game3: "Game 3 · Duos",
        leaderboard: "Leaderboards",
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
    lastLeaderboardMessage = undefined;
    resetTimedRound();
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
    await selectedPort.open({ baudRate: 115200 });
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

setInterval(() => updateTimedClock(performance.now()), 33);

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
  if (lastLeaderboardMessage !== undefined && now - lastLeaderboardMessage > 3000) {
    lastLeaderboardMessage = undefined;
    renderLeaderboard(null);
  }
  if (now - lastMessage > 3000) {
    status.textContent = "Board connected · no recent telemetry";
  }
}, 300);

if (!("serial" in navigator)) {
  connect.disabled = true;
  status.textContent = "Web Serial is unavailable. Open this localhost page in desktop Chrome or Edge.";
}

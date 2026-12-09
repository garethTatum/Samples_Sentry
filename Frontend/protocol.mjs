const MAX_LINE_LENGTH = 1024;
export const PIXY_WIDTH = 316;
export const PIXY_HEIGHT = 208;
export const MENU_PAGES = ["telemetry", "manual", "auto", "game1", "game2", "game3", "leaderboard"];

export const BUTTONS = [
  "SELECT", "L3", "R3", "START", "UP", "RIGHT", "DOWN", "LEFT",
  "L2", "R2", "L1", "R1", "TRIANGLE", "CIRCLE", "X", "SQUARE",
];

function isStick(value) {
  return value === null || (value && [value.x, value.y].every(
    (coordinate) => Number.isInteger(coordinate) && coordinate >= 0 && coordinate <= 255,
  ));
}

function inRange(value, minimum, maximum) {
  return Number.isInteger(value) && value >= minimum && value <= maximum;
}

function isTarget(target) {
  return target === null || (target
    && inRange(target.signature, 1, 65535)
    && inRange(target.x, 0, PIXY_WIDTH - 1)
    && inRange(target.y, 0, PIXY_HEIGHT - 1)
    && inRange(target.w, 1, PIXY_WIDTH)
    && inRange(target.h, 1, PIXY_HEIGHT));
}

export function parseSnapshot(line) {
  try {
    let message = JSON.parse(line);
    if (message?.v !== 1 || !inRange(message.seq, 0, 0xffffffff)) return null;
    if (message.type === "s") {
      const target = message.t;
      message = {
        v: message.v,
        type: "status",
        seq: message.seq,
        page: message.p,
        selected: message.s,
        pan_adc: message.a,
        tilt_adc: message.b,
        pan_position: message.n,
        tilt_position: message.m,
        camera: message.c,
        target: target && {
          signature: target.s,
          x: target.x, y: target.y, w: target.w, h: target.h,
        },
      };
    }
    if (message.type === "game_phase" && (message.game === 2 || message.game === 3) && message.phase === "playing") {
      return message;
    }
    if (message.type === "leaderboard_entry"
      && inRange(message.game, 1, 3)
      && (message.game === 2 ? message.score === undefined : inRange(message.score, 0, 9999))
      && typeof message.initials === "string" && /^[A-Z]{3}$/.test(message.initials)) {
      return message;
    }
    if (message.type === "leaderboard"
      && inRange(message.game, 1, 3) && inRange(message.score, 0, 9999)
      && ["browse", "score", "name"].includes(message.phase)
      && inRange(message.key, 0, message.phase === "score" ? 11 : 27)
      && typeof message.input === "string"
      && (message.phase === "score" ? /^[0-9]{0,4}$/ : /^[A-Z]{0,3}$/).test(message.input)
      && typeof message.message === "string") {
      return message;
    }
    if (message.type === "status") {
      const page = message.page ?? message.mode;
      const selected = message.selected ?? (message.page === undefined ? "telemetry" : null);
      if ((page === "home" || MENU_PAGES.includes(page))
        && MENU_PAGES.includes(selected)
        && (page === "auto" ? ["ok", "error"].includes(message.camera) : message.camera === "inactive")
        && inRange(message.pan_adc, 0, 4095) && inRange(message.tilt_adc, 0, 4095)
        && (message.camera === "ok" ? isTarget(message.target) : message.target === null)) {
        return { ...message, page, selected };
      }
    }
    if (message.type === "ps2" && typeof message.connected === "boolean"
      && Array.isArray(message.buttons) && message.buttons.every((button) => BUTTONS.includes(button))
      && isStick(message.left) && isStick(message.right)) {
      return message;
    }
  } catch {
    // Logs and incomplete or malformed frames do not update the display.
  }
  return null;
}

export function createLineReader(onLine) {
  let pending = "";
  let discarding = false;
  return (chunk) => {
    const parts = chunk.split("\n");
    for (const [index, part] of parts.entries()) {
      if (!discarding && pending.length + part.length <= MAX_LINE_LENGTH) {
        pending += part;
      } else {
        discarding = true;
      }
      if (index < parts.length - 1) {
        if (!discarding) onLine(pending.replace(/\r$/, ""));
        pending = "";
        discarding = false;
      }
    }
  };
}

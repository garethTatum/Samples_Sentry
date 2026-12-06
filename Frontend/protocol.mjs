const MAX_LINE_LENGTH = 1024;

export const BUTTONS = [
  "SELECT", "L3", "R3", "START", "UP", "RIGHT", "DOWN", "LEFT",
  "L2", "R2", "L1", "R1", "TRIANGLE", "CIRCLE", "X", "SQUARE",
];

function isStick(value) {
  return value === null || (value && [value.x, value.y].every(
    (coordinate) => Number.isInteger(coordinate) && coordinate >= 0 && coordinate <= 255,
  ));
}

export function parseSnapshot(line) {
  try {
    const message = JSON.parse(line);
    if (message?.v === 1 && message.type === "ps2"
      && Number.isInteger(message.seq) && message.seq >= 0 && message.seq <= 0xffffffff
      && typeof message.connected === "boolean"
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

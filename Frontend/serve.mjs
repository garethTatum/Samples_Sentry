import { readFile } from "node:fs/promises";
import { createServer } from "node:http";

const host = "127.0.0.1";
const port = 8000;
const assets = new Map([
  ["/", ["index.html", "text/html"]],
  ["/index.html", ["index.html", "text/html"]],
  ["/style.css", ["style.css", "text/css"]],
  ["/app.mjs", ["app.mjs", "text/javascript"]],
  ["/protocol.mjs", ["protocol.mjs", "text/javascript"]],
]);

const server = createServer(async (request, response) => {
  const asset = assets.get(request.url.split("?", 1)[0]);
  if (request.method !== "GET" && request.method !== "HEAD") {
    response.writeHead(405, { Allow: "GET, HEAD" }).end();
    return;
  }
  if (!asset) {
    response.writeHead(404).end();
    return;
  }

  try {
    const [filename, contentType] = asset;
    const body = await readFile(new URL(filename, import.meta.url));
    response.writeHead(200, {
      "Content-Type": `${contentType}; charset=utf-8`,
      "Content-Length": body.length,
      "Cache-Control": "no-store",
    }).end(request.method === "HEAD" ? undefined : body);
  } catch {
    response.writeHead(500).end("Could not read dashboard asset.");
  }
});

server.listen(port, host, () => console.log(`Sentry Controller Monitor: http://${host}:${port}`));

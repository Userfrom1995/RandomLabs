// Tester regression suite for issue #882: the Umbra Shop backup row must
// stay inside narrow viewports and the native file input must wrap instead
// of clipping. Static pins run everywhere; the live layout and hostile
// import checks drive the shipped page in headless Chromium over CDP and
// skip cleanly when no browser is available. No third-party dependencies.
import { describe, it, before, after } from "node:test";
import assert from "node:assert/strict";
import http from "node:http";
import { createReadStream, cpSync, existsSync, mkdtempSync, readFileSync, rmSync, statSync, writeFileSync } from "node:fs";
import { spawn, spawnSync } from "node:child_process";
import { tmpdir } from "node:os";
import { dirname, extname, join } from "node:path";
import { fileURLToPath } from "node:url";

const root = join(dirname(fileURLToPath(import.meta.url)), "..", "..");
const read = (rel) => readFileSync(join(root, rel), "utf8");
const sleep = (ms) => new Promise((resolve) => setTimeout(resolve, ms));

function findBrowser() {
  const candidates = [
    process.env.CHROME_BIN,
    "/usr/bin/chromium",
    "/usr/bin/chromium-browser",
    "/usr/bin/google-chrome",
    "/usr/bin/google-chrome-stable",
    "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome",
  ].filter(Boolean);
  for (const candidate of candidates) if (existsSync(candidate)) return candidate;
  for (const name of ["chromium", "chromium-browser", "google-chrome", "google-chrome-stable"]) {
    const found = spawnSync("which", [name], { encoding: "utf8" });
    if (found.status === 0 && found.stdout.trim() && existsSync(found.stdout.trim())) {
      return found.stdout.trim();
    }
  }
  return null;
}

const browserPath = findBrowser();
const skipLive = !browserPath
  ? "headless Chromium not available"
  : typeof WebSocket !== "function"
    ? "global WebSocket not available in this Node runtime"
    : false;

const MIME = {
  ".html": "text/html; charset=utf-8",
  ".js": "text/javascript; charset=utf-8",
  ".mjs": "text/javascript; charset=utf-8",
  ".css": "text/css; charset=utf-8",
  ".json": "application/json; charset=utf-8",
  ".webmanifest": "application/manifest+json; charset=utf-8",
  ".svg": "image/svg+xml",
  ".png": "image/png",
  ".ico": "image/x-icon",
  ".bin": "application/octet-stream",
  ".wasm": "application/wasm",
};

function startServer(rootDir, cacheControl = "no-store", requestLog = null) {
  const server = http.createServer((req, res) => {
    if (requestLog) {
      requestLog.push({
        url: req.url,
        cacheControl: req.headers["cache-control"] || "",
        pragma: req.headers.pragma || "",
      });
    }
    try {
      const url = new URL(req.url, "http://127.0.0.1");
      let rel = decodeURIComponent(url.pathname);
      if (rel.endsWith("/")) rel += "index.html";
      const abs = join(rootDir, rel);
      if (!abs.startsWith(rootDir)) throw new Error("outside root");
      if (!statSync(abs).isFile()) throw new Error("not a file");
      res.writeHead(200, {
        "content-type": MIME[extname(abs)] || "application/octet-stream",
        "cache-control": cacheControl,
      });
      createReadStream(abs).pipe(res);
    } catch {
      res.writeHead(404, { "content-type": "text/plain" });
      res.end("not found");
    }
  });
  return new Promise((resolve) => {
    server.listen(0, "127.0.0.1", () => resolve(server));
  });
}

function freePort() {
  return new Promise((resolve, reject) => {
    const probe = http.createServer();
    probe.unref();
    probe.on("error", reject);
    probe.listen(0, "127.0.0.1", () => {
      const { port } = probe.address();
      probe.close(() => resolve(port));
    });
  });
}

function preFixTheme() {
  const css = read("umbra/theme.css")
    .replace(
      "  flex-direction: row; align-items: center; flex-wrap: wrap; gap: 8px;\n  max-width: 100%;\n",
      "  flex-direction: row; align-items: center; gap: 8px;\n",
    )
    .replace(
      '.file-btn input[type="file"] { max-width: min(220px, 100%); min-width: 0; color: var(--muted); }',
      '.file-btn input[type="file"] { max-width: 220px; color: var(--muted); }',
    );
  if (css.includes("min(220px, 100%)") || /\.file-btn\s*\{[^}]*flex-wrap:\s*wrap/.test(css)) {
    throw new Error("could not derive the pre-fix stylesheet from theme.css");
  }
  return css;
}

function preFixServiceWorker() {
  const sw = read("umbra/sw.js")
    .replace("umbra-v6", "umbra-v5")
    .replace(
      "cache.addAll(SHELL.map((url) => new Request(url, { cache: 'reload' })))",
      "cache.addAll(SHELL)",
    );
  if (sw.includes("cache: 'reload'") || !sw.includes("umbra-v5")) {
    throw new Error("could not derive the pre-fix service worker from sw.js");
  }
  return sw;
}

class Cdp {
  constructor(socket) {
    this.socket = socket;
    this.nextId = 1;
    this.pending = new Map();
    this.errors = [];
    socket.addEventListener("message", (event) => {
      let message;
      try {
        message = JSON.parse(event.data.toString());
      } catch {
        return;
      }
      if (message.id && this.pending.has(message.id)) {
        const pending = this.pending.get(message.id);
        this.pending.delete(message.id);
        if (message.error) pending.reject(new Error(JSON.stringify(message.error)));
        else pending.resolve(message.result);
        return;
      }
      if (message.method === "Runtime.exceptionThrown") {
        const details = message.params.exceptionDetails || {};
        this.errors.push((details.exception || {}).description || details.text || "exception");
      }
      if (message.method === "Runtime.consoleAPICalled" && message.params.type === "error") {
        this.errors.push(
          (message.params.args || [])
            .map((arg) => (arg.value !== undefined ? String(arg.value) : arg.description || arg.type))
            .join(" "),
        );
      }
    });
  }

  static async connect(wsUrl) {
    const socket = new WebSocket(wsUrl);
    await new Promise((resolve, reject) => {
      socket.addEventListener("open", resolve);
      socket.addEventListener("error", () => reject(new Error("CDP socket failed")));
    });
    return new Cdp(socket);
  }

  send(method, params = {}) {
    const id = this.nextId++;
    return new Promise((resolve, reject) => {
      const timer = setTimeout(() => {
        this.pending.delete(id);
        reject(new Error("CDP timeout: " + method));
      }, 15000);
      this.pending.set(id, {
        resolve: (value) => {
          clearTimeout(timer);
          resolve(value);
        },
        reject: (err) => {
          clearTimeout(timer);
          reject(err);
        },
      });
      this.socket.send(JSON.stringify({ id, method, params }));
    });
  }

  async evaluate(expression) {
    const result = await this.send("Runtime.evaluate", {
      expression,
      returnByValue: true,
      awaitPromise: true,
    });
    if (result.exceptionDetails) {
      const details = result.exceptionDetails;
      throw new Error((details.exception || {}).description || details.text || "page evaluation failed");
    }
    return result.result.value;
  }

  close() {
    try {
      this.socket.close();
    } catch {
      // already closed
    }
  }
}

async function waitForCdp(port, timeoutMs = 25000) {
  const deadline = Date.now() + timeoutMs;
  while (Date.now() < deadline) {
    try {
      const res = await fetch(`http://127.0.0.1:${port}/json/version`);
      if (res.ok) return await res.json();
    } catch {
      // not up yet
    }
    await sleep(200);
  }
  throw new Error("Chromium CDP endpoint never came up");
}

async function waitFor(cdp, expression, timeoutMs = 15000) {
  const deadline = Date.now() + timeoutMs;
  let last;
  while (Date.now() < deadline) {
    last = await cdp.evaluate(expression);
    if (last) return last;
    await sleep(150);
  }
  throw new Error("condition never became true: " + expression + " (last " + JSON.stringify(last) + ")");
}

const METRICS = `(() => {
  const vw = window.innerWidth;
  const de = document.documentElement;
  const visible = (el) => {
    const cs = getComputedStyle(el);
    if (cs.display === "none" || cs.visibility === "hidden") return false;
    if (Number(cs.opacity) === 0) return false;
    const r = el.getBoundingClientRect();
    return r.width > 0 && r.height > 0;
  };
  let worst = null;
  for (const el of document.querySelectorAll("body *")) {
    if (!visible(el)) continue;
    const r = el.getBoundingClientRect();
    if (r.right > vw + 0.5 && (!worst || r.right > worst.right)) {
      worst = { right: r.right, tag: el.tagName, id: el.id, cls: String(el.className) };
    }
  }
  const label = document.getElementById("screen-shop").querySelector(".file-btn");
  const input = label.querySelector('input[type="file"]');
  const lr = label.getBoundingClientRect();
  const ir = input.getBoundingClientRect();
  return {
    viewport: vw,
    scrollWidth: de.scrollWidth,
    clientWidth: de.clientWidth,
    worst,
    label: { left: lr.left, right: lr.right, top: lr.top, width: lr.width, height: lr.height },
    input: { left: ir.left, right: ir.right, top: ir.top, width: ir.width },
    inputBelow: ir.top - lr.top >= 30,
    fileWrap: getComputedStyle(label).flexWrap,
    inputMaxWidth: getComputedStyle(input).maxWidth,
    inputMinWidth: getComputedStyle(input).minWidth,
    inputScrollWidth: input.scrollWidth,
    inputClientWidth: input.clientWidth,
  };
})()`;

const PICK_LONG_FILE = (name) => `(() => {
  const input = document.getElementById("screen-shop").querySelector('.file-btn input[type="file"]');
  const dt = new DataTransfer();
  dt.items.add(new File(["{}"], ${JSON.stringify(name)}, { type: "application/json" }));
  input.files = dt.files;
  const r = input.getBoundingClientRect();
  const l = document.querySelector("#screen-shop .file-btn").getBoundingClientRect();
  const de = document.documentElement;
  return {
    name: input.files[0] ? input.files[0].name : "",
    inputRight: r.right,
    labelRight: l.right,
    scrollWidth: de.scrollWidth,
    clientWidth: de.clientWidth,
    inputScrollWidth: input.scrollWidth,
    inputClientWidth: input.clientWidth,
  };
})()`;

const IMPORT_TEXT = (text, name) => `(() => {
  const input = document.getElementById("screen-shop").querySelector('.file-btn input[type="file"]');
  const dt = new DataTransfer();
  dt.items.add(new File([${JSON.stringify(text)}], ${JSON.stringify(name)}, { type: "application/json" }));
  input.files = dt.files;
  input.dispatchEvent(new Event("change", { bubbles: true }));
  return true;
})()`;

const PROFILE_RAW = `localStorage.getItem("umbra/profile.json")`;

describe("tester issue882: shop backup row static contract", () => {
  it("theme.css wraps the label and lets the file input shrink", () => {
    const css = read("umbra/theme.css");
    const label = css.match(/\.file-btn\s*\{([^}]*)\}/);
    assert.ok(label, ".file-btn rule missing");
    assert.match(label[1], /flex-wrap:\s*wrap/);
    assert.match(label[1], /max-width:\s*100%/);
    const input = css.match(/\.file-btn input\[type="file"\]\s*\{([^}]*)\}/);
    assert.ok(input, ".file-btn input rule missing");
    assert.match(input[1], /max-width:\s*min\(220px,\s*100%\)/);
    assert.match(input[1], /min-width:\s*0/);
  });

  it("the shell keeps a native file input inside the label", () => {
    const html = read("umbra/index.html");
    const label = html.match(/<label class="file-btn"[^>]*>([\s\S]*?)<\/label>/);
    assert.ok(label, "file-btn label missing");
    assert.match(label[1], /<input[^>]+type="file"/);
    assert.doesNotMatch(html, /<textarea/i);
  });

  it("the service worker still delivers v6 and pre-caches theme.css", () => {
    const sw = read("umbra/sw.js");
    assert.match(sw, /UMBRA_CACHE\s*=\s*['"]umbra-v6['"]/);
    assert.doesNotMatch(sw, /UMBRA_CACHE\s*=\s*['"]umbra-v5['"]/);
    assert.match(sw, /['"]\.\/theme\.css['"]/);
    assert.match(sw, /caches\.match\(request/);
    assert.match(sw, /new Request\(url,\s*\{\s*cache:\s*['"]reload['"]\s*\}\)/);
    assert.match(
      sw,
      /cache\.addAll\(\s*SHELL\.map\(\(url\)\s*=>\s*new Request\(url,\s*\{\s*cache:\s*['"]reload['"]\s*\}\s*\)\)\s*\)/,
      "every shell entry, not a single asset, must install with cache: reload",
    );
  });
});

describe("tester issue882: live shop layout over CDP", { skip: skipLive }, () => {
  let server;
  let chrome;
  let cdp;
  let profileDir;
  let debugPort;
  let baseUrl;

  before(async () => {
    server = await startServer(root);
    baseUrl = "http://127.0.0.1:" + server.address().port;
    profileDir = mkdtempSync(join(tmpdir(), "umbra-882-"));
    debugPort = await freePort();
    chrome = spawn(
      browserPath,
      [
        "--headless",
        "--no-sandbox",
        "--disable-gpu",
        "--disable-dev-shm-usage",
        "--no-first-run",
        "--no-default-browser-check",
        "--remote-debugging-port=" + debugPort,
        "--user-data-dir=" + profileDir,
        "about:blank",
      ],
      { stdio: "ignore" },
    );
    await waitForCdp(debugPort);
    const targetRes = await fetch(
      `http://127.0.0.1:${debugPort}/json/new?url=about:blank`,
      { method: "PUT" },
    );
    const target = await targetRes.json();
    cdp = await Cdp.connect(target.webSocketDebuggerUrl);
    await cdp.send("Page.enable");
    await cdp.send("Runtime.enable");
    await cdp.send("Emulation.setDeviceMetricsOverride", {
      width: 390,
      height: 800,
      deviceScaleFactor: 1,
      mobile: false,
    });
    await cdp.send("Page.navigate", { url: baseUrl + "/umbra/?screen=shop" });
    await waitFor(cdp, `document.readyState === "complete"`);
    await waitFor(
      cdp,
      `(() => { const s = document.getElementById("screen-shop"); return !!s && !s.hidden && document.querySelectorAll("#shop-weapons > *").length >= 3; })()`,
    );
  });

  after(async () => {
    if (cdp) cdp.close();
    if (chrome) {
      chrome.kill("SIGKILL");
      await new Promise((resolve) => chrome.once("exit", resolve));
    }
    if (server) await new Promise((resolve) => server.close(resolve));
    if (profileDir) rmSync(profileDir, { recursive: true, force: true });
  });

  for (const width of [280, 300, 320, 340, 360, 390, 414, 480, 768, 1024]) {
    it(`stays inside a ${width}px viewport`, { timeout: 60000 }, async () => {
      await cdp.send("Emulation.setDeviceMetricsOverride", {
        width,
        height: 800,
        deviceScaleFactor: 1,
        mobile: false,
      });
      await sleep(150);
      const m = await cdp.evaluate(METRICS);
      assert.ok(m.scrollWidth <= m.clientWidth + 1, `${width}px: scrollWidth ${m.scrollWidth} > clientWidth ${m.clientWidth}`);
      assert.equal(m.worst, null, `${width}px: element crosses viewport: ${JSON.stringify(m.worst)}`);
      assert.ok(m.label.right <= m.viewport + 0.5, `${width}px: file label right ${m.label.right} > viewport ${m.viewport}`);
      assert.ok(m.input.right <= m.viewport + 0.5, `${width}px: file input right ${m.input.right} > viewport ${m.viewport}`);
      assert.equal(m.fileWrap, "wrap", `${width}px: file label is not wrapping`);
      if (width <= 414) {
        assert.ok(m.inputBelow, `${width}px: file input should wrap to its own line`);
      }
      if (width >= 480) {
        assert.ok(!m.inputBelow, `${width}px: desktop file input should stay on the label line`);
      }
      if (width === 1024) {
        assert.ok(m.label.width > 350, `desktop label width collapsed to ${m.label.width}`);
      }
    });
  }

  it("keeps a long selected filename inside the label at 320px", { timeout: 60000 }, async () => {
    await cdp.send("Emulation.setDeviceMetricsOverride", {
      width: 320,
      height: 800,
      deviceScaleFactor: 1,
      mobile: false,
    });
    await sleep(150);
    const name = "shadow-".repeat(11) + "profile.json";
    const m = await cdp.evaluate(PICK_LONG_FILE(name));
    assert.equal(m.name, name);
    assert.ok(m.scrollWidth <= m.clientWidth + 1, `long filename overflow: ${m.scrollWidth} > ${m.clientWidth}`);
    assert.ok(m.inputRight <= 320.5, `long filename input right ${m.inputRight} crosses viewport`);
    assert.ok(m.labelRight <= 320.5, `long filename label right ${m.labelRight} crosses viewport`);
    assert.ok(m.inputScrollWidth <= m.inputClientWidth + 1, "file input grew past its own box");
    await cdp.evaluate(`document.getElementById("screen-shop").querySelector('.file-btn input[type="file"]').value = ""`);
  });

  it("rejects hostile import bundles without mutating the stored profile", { timeout: 60000 }, async () => {
    const beforeRaw = await cdp.evaluate(PROFILE_RAW);
    const cases = [
      ["not-json", "Import rejected: bad-json."],
      [JSON.stringify({ kind: "not-umbra", version: 1, profile: {} }), "Import rejected: bad-kind."],
      [JSON.stringify({ kind: "umbra-profile", version: 999, profile: {} }), "Import rejected: bad-version."],
    ];
    for (const [text, expected] of cases) {
      const sent = await cdp.evaluate(IMPORT_TEXT(text, "hostile.json"));
      assert.equal(sent, true);
      await waitFor(cdp, `document.getElementById("status-line").textContent.includes("Import rejected")`);
      const status = await cdp.evaluate(`document.getElementById("status-line").textContent`);
      assert.equal(status, expected, "unexpected rejection reason");
      const afterRaw = await cdp.evaluate(PROFILE_RAW);
      assert.equal(afterRaw, beforeRaw, "hostile import mutated the stored profile");
    }
  });

  it("loads the shop without uncaught page errors", { timeout: 60000 }, async () => {
    assert.deepEqual(cdp.errors, [], "page console errors or exceptions: " + cdp.errors.join(" | "));
  });
});

describe("tester issue882: returning-user cache delivery", { skip: skipLive }, () => {
  let server;
  let chrome;
  let cdp;
  let deployRoot;
  let profileDir;
  let baseUrl;
  let cachedOldCss;
  let requestLog;

  const launch = async () => {
    const debugPort = await freePort();
    chrome = spawn(
      browserPath,
      [
        "--headless",
        "--no-sandbox",
        "--disable-gpu",
        "--disable-dev-shm-usage",
        "--no-first-run",
        "--no-default-browser-check",
        "--remote-debugging-port=" + debugPort,
        "--user-data-dir=" + profileDir,
        "about:blank",
      ],
      { stdio: "ignore" },
    );
    await waitForCdp(debugPort);
    const targetRes = await fetch(
      `http://127.0.0.1:${debugPort}/json/new?url=about:blank`,
      { method: "PUT" },
    );
    const target = await targetRes.json();
    cdp = await Cdp.connect(target.webSocketDebuggerUrl);
    await cdp.send("Page.enable");
    await cdp.send("Runtime.enable");
    await cdp.send("Emulation.setDeviceMetricsOverride", {
      width: 320,
      height: 800,
      deviceScaleFactor: 1,
      mobile: false,
    });
  };

  const shutdown = async () => {
    if (cdp) {
      cdp.close();
      cdp = null;
    }
    if (chrome) {
      const exited = new Promise((resolve) => chrome.once("exit", resolve));
      chrome.kill("SIGKILL");
      await exited;
      chrome = null;
    }
  };

  const openShop = async () => {
    await cdp.send("Page.navigate", { url: baseUrl + "/umbra/?screen=shop" });
    await waitFor(cdp, `document.readyState === "complete"`);
  };

  before(async () => {
    deployRoot = mkdtempSync(join(tmpdir(), "umbra-882-http-cache-"));
    cpSync(join(root, "umbra"), join(deployRoot, "umbra"), { recursive: true });
    writeFileSync(join(deployRoot, "umbra", "theme.css"), preFixTheme());
    writeFileSync(join(deployRoot, "umbra", "sw.js"), preFixServiceWorker());
    requestLog = [];
    server = await startServer(deployRoot, "public, max-age=600", requestLog);
    baseUrl = "http://127.0.0.1:" + server.address().port;
    profileDir = mkdtempSync(join(tmpdir(), "umbra-882-http-cache-profile-"));
    await launch();
    await openShop();
    await waitFor(cdp, `navigator.serviceWorker.controller !== null`);
    await waitFor(cdp, `caches.keys().then((keys) => keys.length === 1 && keys[0] === "umbra-v5")`);
    cachedOldCss = await cdp.evaluate(
      `caches.open("umbra-v5").then((cache) => cache.match(new Request(location.origin + "/umbra/theme.css"))).then((res) => res.text())`,
    );
    await shutdown();
  });

  after(async () => {
    await shutdown();
    if (server) await new Promise((resolve) => server.close(resolve));
    if (profileDir) rmSync(profileDir, { recursive: true, force: true });
    if (deployRoot) rmSync(deployRoot, { recursive: true, force: true });
  });

  it("delivers the fixed stylesheet after a v5 to v6 update without clearing the HTTP cache", { timeout: 90000 }, async () => {
    assert.doesNotMatch(cachedOldCss, /min\(220px, 100%\)/, "pre-fix fixture unexpectedly carries the new rule");

    writeFileSync(join(deployRoot, "umbra", "sw.js"), read("umbra/sw.js"));
    writeFileSync(join(deployRoot, "umbra", "theme.css"), read("umbra/theme.css"));
    const logStart = requestLog.length;

    await launch();
    await openShop();
    // Force the worker script update to be seen while the HTTP cache still
    // holds the pre-deploy assets; the v6 install must bypass that cache.
    await cdp.evaluate(`(() => { navigator.serviceWorker.register('./sw.js', { scope: './', updateViaCache: 'none' }); return true; })()`);
    await waitFor(
      cdp,
      `caches.keys().then((keys) => keys.includes("umbra-v6") && !keys.includes("umbra-v5"))`,
      30000,
    );

    const freshCss = await cdp.evaluate(
      `caches.open("umbra-v6").then((cache) => cache.match(new Request(location.origin + "/umbra/theme.css"))).then((res) => res.text())`,
    );
    assert.match(freshCss, /min\(220px, 100%\)/, "v6 cache kept the HTTP-cached pre-deploy stylesheet");
    assert.match(freshCss, /flex-wrap: wrap/, "v6 cache is missing the wrap fix");
    assert.equal(freshCss, read("umbra/theme.css"), "v6 cache must hold the deployed stylesheet byte-for-byte");

    const installThemeRequests = requestLog
      .slice(logStart)
      .filter((entry) => entry.url.includes("/umbra/theme.css"));
    assert.ok(installThemeRequests.length >= 1, "v6 install did not fetch theme.css over the network");
    assert.ok(
      installThemeRequests.some((entry) => /no-cache/i.test(entry.cacheControl) || /no-cache/i.test(entry.pragma)),
      "v6 install request did not bypass the HTTP cache: " + JSON.stringify(installThemeRequests),
    );

    await openShop();
    await waitFor(
      cdp,
      `(() => { const s = document.getElementById("screen-shop"); return !!s && !s.hidden && document.querySelectorAll("#shop-weapons > *").length >= 3; })()`,
    );
    await sleep(150);
    const m = await cdp.evaluate(METRICS);
    assert.ok(m.scrollWidth <= m.clientWidth + 1, `returning user still overflows: ${m.scrollWidth} > ${m.clientWidth}`);
    assert.equal(m.worst, null, `returning user: element crosses viewport: ${JSON.stringify(m.worst)}`);
    assert.ok(m.label.right <= 320.5, `returning user: label right ${m.label.right} crosses viewport`);
    assert.equal(m.inputBelow, true, "returning user: file input did not wrap");
  });
});

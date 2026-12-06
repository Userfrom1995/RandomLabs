// Thunderline responsive mixer probe (node stdlib + global WebSocket, no deps).
//
// Usage: node cdp_layout.mjs <page-url> <cdp-port> <widths-csv> [scrollbar-px]
//
// Drives a CDP-enabled headless Chrome through the real player, then resizes
// the viewport across the given widths and measures the stems grid: whether
// the page or a row overflows, whether any control leaves the Stems fieldset
// or its own row, and whether two rows collide across columns. A positive
// scrollbar-px injects a classic ::-webkit-scrollbar of that width so the
// layout viewport shrinks exactly like a desktop browser with wide scrollbars.
// Prints one JSON line; exit 2 on driver errors.
const sleep = (ms) => new Promise((r) => setTimeout(r, ms));

async function main() {
  const [pageUrl, portArg, widthsArg, scrollArg] = process.argv.slice(2);
  if (!pageUrl || !portArg || !widthsArg) {
    console.error("usage: node cdp_layout.mjs <url> <port> <widths> [scrollbar]");
    process.exit(2);
  }
  const port = Number(portArg);
  const widths = widthsArg.split(",").map(Number);
  const scrollbarWidth = Number(scrollArg || 0);

  const list = await (await fetch("http://127.0.0.1:" + port + "/json/list")).json();
  const page = list.find((t) => t.type === "page");
  if (!page) { console.error("no page target"); process.exit(2); }
  const ws = new WebSocket(page.webSocketDebuggerUrl);
  await new Promise((res, rej) => {
    ws.addEventListener("open", res);
    ws.addEventListener("error", (e) => rej(new Error("ws: " + e.message)));
  });

  let nextId = 1;
  const pending = new Map();
  const exceptions = [];
  const consoleErrors = [];
  ws.addEventListener("message", (ev) => {
    let m;
    try { m = JSON.parse(ev.data.toString()); } catch (e) { return; }
    if (m.id && pending.has(m.id)) {
      const p = pending.get(m.id);
      pending.delete(m.id);
      clearTimeout(p.timer);
      if (m.error) { p.reject(new Error(JSON.stringify(m.error))); }
      else { p.resolve(m.result); }
      return;
    }
    if (m.method === "Runtime.exceptionThrown") {
      const d = m.params.exceptionDetails || {};
      exceptions.push((d.exception && d.exception.description) || d.text || "exception");
    } else if (m.method === "Runtime.consoleAPICalled" && m.params.type === "error") {
      const args = (m.params.args || []).map((a) => a.value !== undefined ? String(a.value) : (a.description || a.type));
      consoleErrors.push(args.join(" "));
    }
  });
  function rpc(method, params) {
    return new Promise((resolve, reject) => {
      const id = nextId++;
      const timer = setTimeout(() => { pending.delete(id); reject(new Error("rpc timeout " + method)); }, 30000);
      pending.set(id, { resolve, reject, timer });
      ws.send(JSON.stringify({ id, method, params: params || {} }));
    });
  }
  async function ev(expression) {
    const r = await rpc("Runtime.evaluate", { expression, returnByValue: true, awaitPromise: true });
    if (r.exceptionDetails) { throw new Error("evaluate: " + JSON.stringify(r.exceptionDetails)); }
    return r.result.value;
  }

  const STATE = `(() => {
    const t = document.getElementById('transport');
    const seek = document.getElementById('seek');
    return {
      ready: !!(t && !t.hidden),
      result: window.__selftestResult || '',
      detail: window.__selftestDetail || '',
      empty: !!(document.getElementById('state-empty') && !document.getElementById('state-empty').hidden),
      error: !!(document.getElementById('state-error') && !document.getElementById('state-error').hidden),
      errorMsg: (document.getElementById('errorMsg') || {}).textContent || '',
      seekValue: seek ? parseFloat(seek.value) : null,
      seekMax: seek ? parseFloat(seek.max) : null
    };
  })()`;

  const MEASURE = `(() => {
    const doc = document.documentElement;
    const fieldset = document.querySelector('.stems');
    const player = document.querySelector('.player');
    const cs = getComputedStyle(fieldset);
    const fr = fieldset.getBoundingClientRect();
    const pr = player.getBoundingClientRect();
    const contentLeft = fr.left + parseFloat(cs.borderLeftWidth) + parseFloat(cs.paddingLeft);
    const contentRight = fr.right - parseFloat(cs.borderRightWidth) - parseFloat(cs.paddingRight);
    const rectOf = (el) => {
      const r = el.getBoundingClientRect();
      return {left: +r.left.toFixed(2), top: +r.top.toFixed(2), right: +r.right.toFixed(2),
              bottom: +r.bottom.toFixed(2), width: +r.width.toFixed(2), height: +r.height.toFixed(2)};
    };
    const overlap = (a, b) => {
      const w = Math.min(a.right, b.right) - Math.max(a.left, b.left);
      const h = Math.min(a.bottom, b.bottom) - Math.max(a.top, b.top);
      return (w > 0.5 && h > 0.5) ? +(w * h).toFixed(2) : 0;
    };
    const rows = new Map();
    const stems = [...document.querySelectorAll('.stem')].map((s, i) => {
      const r = rectOf(s);
      const key = Math.round(r.top);
      if (!rows.has(key)) { rows.set(key, []); }
      rows.get(key).push(i);
      const kids = [...s.querySelectorAll('.stem-name, button')].map((k) => ({
        id: k.id || k.className, ...rectOf(k)
      }));
      return {
        index: i, rect: r,
        clientWidth: s.clientWidth, scrollWidth: s.scrollWidth,
        internalOverflow: s.scrollWidth > s.clientWidth + 0.5,
        kids,
        outsideFieldset: kids.some((k) => k.left < contentLeft - 0.5 || k.right > contentRight + 0.5),
        outsidePlayer: kids.some((k) => k.left < pr.left - 0.5 || k.right > pr.right + 0.5),
        kidOutsideStem: kids.some((k) => k.left < r.left - 0.5 || k.right > r.right + 0.5)
      };
    });
    const collisions = [];
    for (let a = 0; a < stems.length; a++) {
      for (let b = a + 1; b < stems.length; b++) {
        if (overlap(stems[a].rect, stems[b].rect) > 0.5) {
          collisions.push({a: a, b: b, kind: 'stem'});
        }
        for (const ka of stems[a].kids) {
          for (const kb of stems[b].kids) {
            if (overlap(ka, kb) > 0.5) {
              collisions.push({a: a, b: b, ka: ka.id, kb: kb.id, kind: 'child'});
            }
          }
        }
      }
    }
    return {
      innerWidth: window.innerWidth,
      clientWidth: doc.clientWidth,
      scrollWidth: doc.scrollWidth,
      docOverflow: doc.scrollWidth > doc.clientWidth,
      scrollbar: window.innerWidth - doc.clientWidth,
      gridTemplateColumns: cs.gridTemplateColumns,
      fieldsetContentLeft: +contentLeft.toFixed(2),
      fieldsetContentRight: +contentRight.toFixed(2),
      rowCount: rows.size,
      stems,
      anyInternalOverflow: stems.some((x) => x.internalOverflow),
      anyOutsideFieldset: stems.some((x) => x.outsideFieldset),
      anyOutsidePlayer: stems.some((x) => x.outsidePlayer),
      anyKidOutsideStem: stems.some((x) => x.kidOutsideStem),
      collisions
    };
  })()`;

  async function waitReady() {
    const deadline = Date.now() + 60000;
    let last = null;
    while (Date.now() < deadline) {
      last = await ev(STATE);
      if (last.ready && (last.result || !pageUrl.includes("selftest=1"))) { return last; }
      if (last.empty || last.error) { return last; }
      await sleep(250);
    }
    throw new Error("page never settled: " + JSON.stringify(last));
  }

  const result = {
    config: { widths, scrollbarWidth }, exceptions, consoleErrors, samples: []
  };
  try {
    await rpc("Runtime.enable");
    await rpc("Page.enable");
    if (scrollbarWidth > 0) {
      await rpc("Page.addScriptToEvaluateOnNewDocument", {
        source: `document.addEventListener('DOMContentLoaded', function () {` +
          `var s = document.createElement('style');` +
          `s.textContent = '::-webkit-scrollbar { width: ${scrollbarWidth}px; }';` +
          `document.head.appendChild(s); });`
      });
    }
    await rpc("Emulation.setDeviceMetricsOverride", {
      width: widths[0], height: 900, deviceScaleFactor: 1, mobile: false,
      screenWidth: widths[0], screenHeight: 900
    });
    await rpc("Page.navigate", { url: pageUrl });
    result.ready = await waitReady();
    for (const width of widths) {
      await rpc("Emulation.setDeviceMetricsOverride", {
        width, height: 900, deviceScaleFactor: 1, mobile: false,
        screenWidth: width, screenHeight: 900
      });
      await ev("window.dispatchEvent(new Event('resize'))");
      await sleep(300);
      result.samples.push(await ev(MEASURE));
    }
  } catch (e) {
    result.error = String((e && e.stack) || e);
  } finally {
    result.exceptions = exceptions;
    result.consoleErrors = consoleErrors;
    console.log(JSON.stringify(result));
    ws.close();
  }
  if (result.error) { process.exitCode = 1; }
}

main().catch((e) => { console.error("driver error: " + (e && e.message)); process.exit(2); });

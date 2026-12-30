// Phase 7 E2E: drive the real page in headless chromium over CDP with
// node's built-in WebSocket. Proves: boot with zero console errors,
// title panel visible, Start click enters play, real keyboard turns Pip
// (score advances), pause/resume, touch swipe, canvas pixels non-blank,
// mobile viewport renders the board, scores panel restores a persisted
// row across reload and clears it in-page.
const fs = require('fs');
const os = require('os');

// Usage: node web/e2e/browser-e2e.js [page-url] [debug-port]
//   page-url defaults to http://localhost:8931/index.html
//   (serve maze-chase/ first: `python3 -m http.server 8931` inside it;
//   Windows: `python -m http.server 8931`)
//   debug-port defaults to 9331: launch chromium first with
//   `--headless=new --remote-debugging-port=9331 --window-size=1280,900 <page-url>`
const DEBUG_PORT = Number(process.argv[3] || 9331);
const PAGE = process.argv[2] || 'http://localhost:8931/index.html';
const SHOT_DIR = os.tmpdir();

if (typeof WebSocket === 'undefined') {
  console.error('BROWSER-E2E FAIL: global WebSocket not found; run with Node 22+ (`node --version`), no extra packages needed.');
  process.exit(1);
}

const sleep = (ms) => new Promise((r) => setTimeout(r, ms));
let nextId = 1;
const pending = new Map();
function send(ws, method, params) {
  return new Promise((resolve, reject) => {
    const id = nextId++;
    pending.set(id, { resolve, reject });
    ws.send(JSON.stringify({ id, method, params: params || {} }));
  });
}
function connect(url) {
  return new Promise((resolve, reject) => {
    const ws = new WebSocket(url);
    ws.addEventListener('open', () => resolve(ws));
    ws.addEventListener('error', (e) => reject(e));
    ws.addEventListener('message', (ev) => {
      let msg;
      try { msg = JSON.parse(ev.data); } catch (e) { return; }
      if (msg.id && pending.has(msg.id)) {
        const p = pending.get(msg.id);
        pending.delete(msg.id);
        if (msg.error) p.reject(new Error(JSON.stringify(msg.error)));
        else p.resolve(msg.result);
      } else if (msg.method === 'Runtime.consoleAPICalled' && onConsole) {
        onConsole(msg.params);
      } else if (msg.method === 'Log.entryAdded' && onLog) {
        onLog(msg.params);
      }
    });
  });
}
let onConsole = null;
let onLog = null;

async function evalJs(ws, expr) {
  const r = await send(ws, 'Runtime.evaluate', { expression: expr, returnByValue: true, awaitPromise: true });
  if (r.exceptionDetails) throw new Error('eval threw: ' + JSON.stringify(r.exceptionDetails).slice(0, 300));
  return r.result.value;
}
async function shot(ws, path) {
  const r = await send(ws, 'Page.captureScreenshot', { format: 'png' });
  fs.writeFileSync(path, Buffer.from(r.data, 'base64'));
}
async function waitForValue(ws, expr, ok, label, budgetMs = 2000, intervalMs = 25) {
  const deadline = Date.now() + budgetMs;
  let value;
  do {
    value = await evalJs(ws, expr);
    if (ok(value)) return value;
    await sleep(intervalMs);
  } while (Date.now() < deadline);
  console.log('waitForValue timed out:', label, JSON.stringify(value));
  return value;
}

(async () => {
  const errors = [];
  onConsole = (p) => {
    if (p.type === 'error') errors.push('console.error: ' + p.args.map((a) => a.value || a.description || '?').join(' ').slice(0, 200));
  };
  onLog = (p) => {
    if (p.entry && p.entry.level === 'error' && !/dbus|DBus|GPU|gpu|Fontconfig/i.test(p.entry.text || '')) {
      errors.push('log: ' + (p.entry.text || '').slice(0, 200));
    }
  };
  // Find the page target (chromium launched with about:blank + our page open).
  const listRes = await fetch(`http://localhost:${DEBUG_PORT}/json/list`).then((r) => r.json());
  const page = listRes.find((t) => t.url.includes('index.html')) || listRes.find((t) => t.type === 'page');
  if (!page) throw new Error('no page target; got: ' + JSON.stringify(listRes.map((t) => t.url)));
  const ws = await connect(page.webSocketDebuggerUrl);
  await send(ws, 'Log.enable', {});
  await send(ws, 'Runtime.enable', {});
  await send(ws, 'Page.enable', {});
  // Capture the page's own wasm exports so the fright HUD contract below can
  // drive the same session the on-screen HUD reads from.
  await send(ws, 'Page.addScriptToEvaluateOnNewDocument', {
    source: `(() => {
      const wrap = (r) => { try { window.__mazeExports = r.instance ? r.instance.exports : r.exports; } catch (e) {} return r; };
      const streaming = WebAssembly.instantiateStreaming;
      if (streaming) WebAssembly.instantiateStreaming = function () { return streaming.apply(this, arguments).then(wrap); };
      const instantiate = WebAssembly.instantiate;
      WebAssembly.instantiate = function () { return instantiate.apply(this, arguments).then(wrap); };
    })();`,
  });
  await send(ws, 'Page.navigate', { url: PAGE });
  await sleep(1000);
  const assert = (c, m) => { if (!c) { console.error('FAIL:', m); process.exitCode = 1; } else { console.log('ok:', m); } };

  await sleep(2500); // let wasm boot + several rAF ticks run in real time.
  const boot = await evalJs(ws, `document.getElementById('boot-status').textContent`);
  assert(boot === 'Ready.', 'engine boots (boot-status Ready), got: ' + boot);
  const titleVisible = await evalJs(ws, `!document.getElementById('panel-title').hidden`);
  assert(titleVisible === true, 'title panel visible on boot');
  const titleZones = await evalJs(ws, `(() => {
    const desc = document.getElementById('title-desc');
    const legend = document.getElementById('title-legend');
    const goal = document.getElementById('title-goal');
    return [
      !!desc && desc.textContent.includes('Start game'),
      !!legend && legend.textContent.includes('Bram the heron'),
      !!goal && goal.textContent.includes('445'),
    ];
  })()`);
  assert(titleZones[0] === true, 'title card carries the selected-item description strip');
  assert(titleZones[1] === true, 'title card carries the warden legend');
  assert(titleZones[2] === true, 'title card carries the goal line');
  const chip = await evalJs(ws, `(() => {
    const b = document.getElementById('btn-audio');
    return b ? [b.hidden, b.tagName, b.textContent.trim()] : null;
  })()`);
  assert(chip && chip[0] === false && chip[1] === 'BUTTON' && /tap to wake/i.test(chip[2]),
    'audio unlock chip is visible before the first gesture, got: ' + JSON.stringify(chip));
  // Boot focus is read before any gesture so the assertion proves the page
  // itself focused Start, not the script restoring it later.
  const bootFocus = await evalJs(ws, `document.activeElement && document.activeElement.id`);
  assert(bootFocus === 'btn-start', 'title auto-focuses Start, got: ' + bootFocus);
  // The unlock chip must be fully inside the 390x844 first viewport and
  // hit-testable at its center, not merely present in the document.
  await send(ws, 'Emulation.setDeviceMetricsOverride', { width: 390, height: 844, deviceScaleFactor: 2, mobile: true });
  await sleep(400);
  const chipGeom = await evalJs(ws, `(() => {
    const b = document.getElementById('btn-audio');
    const r = b.getBoundingClientRect();
    const hit = document.elementFromPoint(r.x + r.width / 2, r.y + r.height / 2);
    const cs = getComputedStyle(b);
    return [r.top, r.left, r.right, r.bottom, innerWidth, innerHeight,
      r.top >= 0 && r.left >= 0 && r.right <= innerWidth && r.bottom <= innerHeight ? 1 : 0,
      (hit === b || b.contains(hit)) ? 1 : 0, cs.visibility, cs.display];
  })()`);
  assert(chipGeom[6] === 1 && chipGeom[7] === 1 && chipGeom[8] !== 'hidden' && chipGeom[9] !== 'none',
    'audio unlock chip is fully on-screen and hit-testable at 390x844, got: ' + JSON.stringify(chipGeom));
  // The same affordance must survive the smallest mobile viewport this suite
  // already treats as supported (the 320x480 primary-CTA sweep below): the
  // pinned title action row must not cover it, and the chip's scroll region
  // must not clip it.
  await send(ws, 'Emulation.setDeviceMetricsOverride', { width: 320, height: 480, deviceScaleFactor: 2, mobile: true });
  await sleep(400);
  const chipGeom320 = await evalJs(ws, `(() => {
    const b = document.getElementById('btn-audio');
    const r = b.getBoundingClientRect();
    const hit = document.elementFromPoint(r.x + r.width / 2, r.y + r.height / 2);
    const scroller = b.closest('.panel-scroll');
    const s = scroller ? scroller.getBoundingClientRect() : null;
    const visible = s ? Math.max(0, Math.min(r.bottom, s.bottom) - Math.max(r.top, s.top)) : -1;
    const cs = getComputedStyle(b);
    return [r.top, r.left, r.right, r.bottom, innerWidth, innerHeight, r.height, visible,
      r.top >= 0 && r.left >= 0 && r.right <= innerWidth && r.bottom <= innerHeight ? 1 : 0,
      visible >= r.height - 0.5 ? 1 : 0,
      (hit === b || b.contains(hit)) ? 1 : 0, cs.visibility, cs.display];
  })()`);
  assert(chipGeom320[8] === 1 && chipGeom320[9] === 1 && chipGeom320[10] === 1 && chipGeom320[11] !== 'hidden' && chipGeom320[12] !== 'none',
    'audio unlock chip is fully on-screen, unclipped, and hit-testable at 320x480, got: ' + JSON.stringify(chipGeom320));
  await send(ws, 'Emulation.clearDeviceMetricsOverride');
  await sleep(400);
  // The chip is the first trusted gesture (before any key event), so the
  // retirement assertion cannot pass via a keydown that woke audio instead.
  const chipPt = await evalJs(ws, `(() => { const r = document.getElementById('btn-audio').getBoundingClientRect(); return [r.x + r.width / 2, r.y + r.height / 2]; })()`);
  await send(ws, 'Input.dispatchMouseEvent', { type: 'mousePressed', x: chipPt[0], y: chipPt[1], button: 'left', clickCount: 1 });
  await send(ws, 'Input.dispatchMouseEvent', { type: 'mouseReleased', x: chipPt[0], y: chipPt[1], button: 'left', clickCount: 1 });
  await sleep(600);
  const chipHidden = await evalJs(ws, `document.getElementById('btn-audio').hidden`);
  assert(chipHidden === true, 'audio unlock chip retires once the context is awake');
  const audioAfterChip = await evalJs(ws, `window.__mcAudio || null`);
  assert(audioAfterChip && audioAfterChip.state === 'running',
    'the chip click starts the audio context, got: ' + JSON.stringify(audioAfterChip));
  assert(audioAfterChip.limiter === true,
    'the live master chain carries the summed-output limiter, got: ' + JSON.stringify(audioAfterChip));
  assert(audioAfterChip.music === 1 && audioAfterChip.tune === 0 && audioAfterChip.loop === true,
    'title music starts after the first gesture, got: ' + JSON.stringify(audioAfterChip));
  // Offline render through the real scheduler: the web music bus must honor
  // the documented 0.32 ceiling for every tune.
  const tunePeaks = await evalJs(ws, `(async () => {
    const peaks = [];
    for (let id = 0; id <= 4; id++) peaks.push(await window.__mcRenderTunePeak(id, 8));
    return peaks;
  })()`);
  const peakBad = tunePeaks.filter((p) => !(p >= 0.318) || p > 0.3201);
  assert(peakBad.length === 0,
    'web tunes are normalized to the 0.32 music ceiling, got: ' + JSON.stringify(tunePeaks));
  // Offline SFX render through the real playSfx envelope: the loudest
  // layered recipes (warden, relish, spare wick, sprint) must reach the
  // 0.50 ceiling, and every warden chain pitch must re-normalize per play
  // instead of reusing an earlier chain's gain.
  const sfxPeaks = await evalJs(ws, `(async () => {
    const peaks = [];
    for (const cue of [4, 6, 10, 14]) peaks.push(await window.__mcRenderSfxPeak(cue, 3));
    for (const pitch of [2, 4, 8]) peaks.push(await window.__mcRenderSfxPeak(4, 3, pitch));
    return peaks;
  })()`);
  const recipePeaks = sfxPeaks.slice(0, 4);
  const chainPeaks = sfxPeaks.slice(4);
  const recipeBad = recipePeaks.filter((p) => !(p >= 0.49) || p > 0.5001);
  assert(recipeBad.length === 0,
    'web SFX recipes normalize to the 0.50 SFX ceiling, got: ' + JSON.stringify(recipePeaks));
  const chainBad = chainPeaks.filter((p) => !(p >= 0.45) || p > 0.5001);
  assert(chainBad.length === 0,
    'every warden chain pitch re-normalizes under the 0.50 SFX ceiling, got: ' + JSON.stringify(chainPeaks));
  // Summed output: four loudest recipes overlap at a 100/100 mix through
  // the real master limiter; the rendered output must stay at full scale.
  const mixPeak = await evalJs(ws, `window.__mcRenderMixPeak([4, 6, 10, 14], 3)`);
  assert(mixPeak > 0 && mixPeak <= 1.0,
    'master limiter keeps four simultaneous loud recipes at <= full scale, got: ' + mixPeak);
  // Keyboard focus contract: ArrowDown moves off Start, and P/Esc/M keep
  // working from a focused panel action (round-23 review).
  await evalJs(ws, `document.getElementById('btn-start').focus()`);
  await send(ws, 'Input.dispatchKeyEvent', { type: 'keyDown', code: 'ArrowDown', key: 'ArrowDown', windowsVirtualKeyCode: 40 });
  await send(ws, 'Input.dispatchKeyEvent', { type: 'keyUp', code: 'ArrowDown', key: 'ArrowDown', windowsVirtualKeyCode: 40 });
  await sleep(150);
  const focusMoved = await evalJs(ws, `document.activeElement && document.activeElement.id`);
  assert(focusMoved !== 'btn-start' && focusMoved !== '',
    'ArrowDown moves focus off the auto-focused Start, got: ' + focusMoved);
  await evalJs(ws, `document.getElementById('btn-start').focus()`);
  await send(ws, 'Page.bringToFront');
  const descSwitches = await evalJs(ws, `(() => {
    document.getElementById('btn-title-help').focus();
    return document.getElementById('title-desc').textContent.includes('warden legend');
  })()`);
  assert(descSwitches === true, 'focusing a title action updates the description strip');
  // P is the documented menu Back key, not only Esc.
  await evalJs(ws, `document.getElementById('btn-title-help').click()`);
  await sleep(200);
  const helpOpen = await evalJs(ws, `!document.getElementById('panel-help').hidden`);
  assert(helpOpen === true, 'Help opens from the title action');
  await send(ws, 'Input.dispatchKeyEvent', { type: 'keyDown', code: 'KeyP', key: 'p' });
  await send(ws, 'Input.dispatchKeyEvent', { type: 'keyUp', code: 'KeyP', key: 'p' });
  await sleep(200);
  const helpClosedByP = await evalJs(ws, `document.getElementById('panel-help').hidden`);
  assert(helpClosedByP === true, 'P backs out of Help');
  const scrollY = await evalJs(ws, `window.scrollY`);
  assert(scrollY === 0, 'no focus-scroll on boot, scrollY=' + scrollY);
  const canvasBox = await evalJs(ws, `(() => { const c = document.getElementById('game-canvas'); const r = c.getBoundingClientRect(); return [r.width, r.height, c.width, c.height]; })()`);
  console.log('canvas css x backing:', JSON.stringify(canvasBox));
  assert(canvasBox[0] >= 280 && canvasBox[1] >= 100, 'canvas has real CSS size');
  const badgesHidden = await evalJs(ws, `document.getElementById('hud-fright').hidden && document.getElementById('hud-relish').hidden && !document.getElementById('mini-hud').classList.contains('fright') && !document.getElementById('mini-hud').classList.contains('relish') && !document.getElementById('mini-hud').classList.contains('relish-count') && !document.getElementById('mini-hud').classList.contains('mode-clock') && document.getElementById('hud-clock').hidden && document.getElementById('mini-fright-fill').style.width === '0%'`);
  assert(badgesHidden === true, 'fright/relish badges hidden while idle, no mode clock in the untimed default run, and the score strip groove is empty with no relish ring or countdown drain');

  // First-view craft: the title card and its primary CTA are fully inside
  // the 1440x900 viewport, centered, and hit-testable at their real
  // coordinates (not merely present in the DOM below the fold).
  const firstView = await evalJs(ws, `(() => {
    const card = document.getElementById('panel-title');
    const btn = document.getElementById('btn-start');
    const c = card.getBoundingClientRect(), b = btn.getBoundingClientRect();
    const hit = document.elementFromPoint(b.x + b.width / 2, b.y + b.height / 2);
    const cx = c.x + c.width / 2, cy = c.y + c.height / 2;
    const hb = document.querySelector('header').getBoundingClientRect();
    const contentCenter = hb.bottom + (innerHeight - hb.bottom) / 2;
    return [c.x, c.y, c.width, c.height, b.x, b.y, b.width, b.height,
      (hit === btn || btn.contains(hit)) ? 1 : 0,
      Math.abs(cx - document.documentElement.clientWidth / 2) < 2 ? 1 : 0,
      Math.abs(cy - contentCenter) < 2 ? 1 : 0,
      document.documentElement.clientWidth, innerHeight,
      c.y >= hb.bottom + 8 ? 1 : 0, hb.bottom];
  })()`);
  console.log('first view card/cta:', JSON.stringify(firstView));
  assert(firstView[0] >= 0 && firstView[1] >= 0 &&
    firstView[0] + firstView[2] <= firstView[11] &&
    firstView[1] + firstView[3] <= firstView[12],
    'title card fully inside the first viewport');
  assert(firstView[4] >= 0 && firstView[5] >= 0 &&
    firstView[4] + firstView[6] <= firstView[11] &&
    firstView[5] + firstView[7] <= firstView[12],
    'Start CTA fully inside the first viewport');
  assert(firstView[8] === 1, 'Start CTA receives the hit test at its center');
  assert(firstView[9] === 1 && firstView[10] === 1, 'title card is centered in the content area below the header');
  assert(firstView[13] === 1, 'title card clears the sticky header, header bottom=' + firstView[14]);

  // Title card clears the sticky header on every small viewport (including
  // short landscape), with its heading itself hit-testable and every action
  // inside both the card and the viewport.
  for (const [vw, vh] of [[320, 480], [320, 568], [320, 360], [360, 640], [375, 667], [390, 844], [480, 320], [568, 320]]) {
    await send(ws, 'Emulation.setDeviceMetricsOverride', { width: vw, height: vh, deviceScaleFactor: 2, mobile: true });
    await sleep(350);
    const fit = await evalJs(ws, `(() => {
      const card = document.getElementById('panel-title');
      const h = document.querySelector('header');
      const heading = card.querySelector('h2');
      const b = card.querySelector('[data-primary]');
      const hb = h.getBoundingClientRect(), cb = card.getBoundingClientRect();
      const tb = heading.getBoundingClientRect();
      const hit = document.elementFromPoint(tb.x + tb.width / 2, tb.y + tb.height / 2);
      const br = b.getBoundingClientRect();
      const bhit = document.elementFromPoint(br.x + br.width / 2, br.y + br.height / 2);
      const contentCenter = hb.bottom + (innerHeight - hb.bottom) / 2;
      const buttons = Array.from(card.querySelectorAll('.title-actions button'));
      const buttonsFit = buttons.length > 0 && buttons.every((btn) => {
        const r = btn.getBoundingClientRect();
        return r.top >= cb.top && r.bottom <= cb.bottom &&
          r.left >= cb.left && r.right <= cb.right &&
          r.top >= 0 && r.left >= 0 && r.right <= innerWidth && r.bottom <= innerHeight;
      });
      return [hb.bottom, cb.top, cb.bottom, innerHeight, innerWidth,
        cb.top >= hb.bottom + 8 ? 1 : 0,
        cb.top >= 0 && cb.bottom <= innerHeight ? 1 : 0,
        (hit === heading || heading.contains(hit)) ? 1 : 0,
        Math.abs((cb.top + cb.bottom) / 2 - contentCenter) < 2 ? 1 : 0,
        br.top, br.left, br.right, br.bottom,
        br.top >= 0 && br.left >= 0 && br.right <= innerWidth && br.bottom <= innerHeight ? 1 : 0,
        (bhit === b || b.contains(bhit)) ? 1 : 0,
        buttonsFit ? 1 : 0];
    })()`);
    assert(fit[5] === 1, `title card clears the sticky header at ${vw}x${vh} (header ${fit[0]}, card ${fit[1]})`);
    assert(fit[6] === 1, `title card is inside the viewport at ${vw}x${vh} (card ${fit[1]}..${fit[2]}, viewport ${fit[3]})`);
    assert(fit[7] === 1, `title heading itself is hit-testable at ${vw}x${vh}`);
    assert(fit[8] === 1, `title card is centered below the header at ${vw}x${vh}`);
    assert(fit[13] === 1,
      `title primary CTA is fully inside ${vw}x${vh} (${fit[9]}..${fit[12]})`);
    assert(fit[14] === 1, `title primary CTA is hit-testable at ${vw}x${vh}`);
    assert(fit[15] === 1, `every title action is inside the card and ${vw}x${vh}`);
  }

  // A title card scrolled on a phone must reopen at its top after leaving
  // and coming back (Start -> Pause -> Quit in the round-21 review). The
  // body is a labeled focus region, so arrows scroll it from the keyboard.
  await send(ws, 'Emulation.setDeviceMetricsOverride', { width: 320, height: 480, deviceScaleFactor: 2, mobile: true });
  await sleep(350);
  const scrollRegion = await evalJs(ws, `(() => {
    const body = document.querySelector('#panel-title .panel-scroll');
    body.focus();
    return [document.activeElement === body ? 1 : 0, body.getAttribute('tabindex'),
      body.getAttribute('role'), body.getAttribute('aria-label') || ''];
  })()`);
  assert(scrollRegion[0] === 1 && scrollRegion[1] === '0' && scrollRegion[2] === 'region',
    'title body is a focusable scroll region');
  assert(scrollRegion[3].length > 0, 'title scroll region carries an aria-label');
  await send(ws, 'Input.dispatchKeyEvent', { type: 'keyDown', code: 'ArrowDown', key: 'ArrowDown', windowsVirtualKeyCode: 40 });
  await send(ws, 'Input.dispatchKeyEvent', { type: 'keyUp', code: 'ArrowDown', key: 'ArrowDown', windowsVirtualKeyCode: 40 });
  await sleep(250);
  const titleScrolled = await evalJs(ws, `document.querySelector('#panel-title .panel-scroll').scrollTop`);
  assert(titleScrolled > 0, 'arrow keys scroll the focused title body, scrollTop=' + titleScrolled);
  await evalJs(ws, `document.querySelector('#panel-title .panel-scroll').scrollTop = 999`);
  const preClickScroll = await evalJs(ws, `document.querySelector('#panel-title .panel-scroll').scrollTop`);
  assert(preClickScroll > 0, 'title body is scrolled before the reopen check, scrollTop=' + preClickScroll);
  await evalJs(ws, `document.getElementById('btn-title-help').click()`);
  await sleep(250);
  await evalJs(ws, `document.getElementById('btn-help-back').click()`);
  await sleep(250);
  const titleReset = await evalJs(ws, `(() => {
    const body = document.querySelector('#panel-title .panel-scroll');
    const h = document.querySelector('#panel-title h2').getBoundingClientRect();
    return [body.scrollTop, h.top, document.getElementById('panel-title').hidden ? 0 : 1];
  })()`);
  console.log('title reopen scroll:', JSON.stringify(titleReset));
  assert(titleReset[2] === 1, 'title returns after Help');
  assert(titleReset[0] === 0, 'title body reopens at its top, scrollTop=' + titleReset[0]);
  assert(titleReset[1] >= 0, 'title heading is visible after reopening, top=' + titleReset[1]);
  await send(ws, 'Emulation.clearDeviceMetricsOverride');
  await sleep(400);


  // Canvas pixels are really the game (sample the data URL: must vary).
  const pxVar = await evalJs(ws, `(() => {
    const c = document.getElementById('game-canvas');
    const d = c.getContext('2d').getImageData(0, 0, c.width, c.height).data;
    const seen = new Set(); for (let i = 0; i < d.length; i += 401) seen.add(d[i]);
    return seen.size; })()`);
  console.log('canvas distinct sampled bytes:', pxVar);
  assert(pxVar > 8, 'canvas paints varied game pixels');

  // Start the game through a real mouse click at the CTA center.
  const startPt = await evalJs(ws, `(() => { const r = document.getElementById('btn-start').getBoundingClientRect(); return [r.x + r.width / 2, r.y + r.height / 2]; })()`);
  await send(ws, 'Input.dispatchMouseEvent', { type: 'mousePressed', x: startPt[0], y: startPt[1], button: 'left', clickCount: 1 });
  await send(ws, 'Input.dispatchMouseEvent', { type: 'mouseReleased', x: startPt[0], y: startPt[1], button: 'left', clickCount: 1 });
  await sleep(300);
  const screen = await evalJs(ws, `(() => { const s = []; return document.getElementById('panel-title').hidden; })()`);
  assert(screen === true, 'title panel hides after Start (playing)');
  const startedAudio = await evalJs(ws, `window.__mcAudio || null`);
  assert(startedAudio && startedAudio.music === 0 && startedAudio.tune === -1,
    'Start stops the title loop instead of layering over it, got: ' + JSON.stringify(startedAudio));
  const score0 = await evalJs(ws, `document.getElementById('hud-score').textContent`);
  // Hold ArrowUp for 2.5s of real play.
  await send(ws, 'Input.dispatchKeyEvent', { type: 'keyDown', code: 'ArrowUp', key: 'ArrowUp' });
  await sleep(2500);
  await send(ws, 'Input.dispatchKeyEvent', { type: 'keyUp', code: 'ArrowUp', key: 'ArrowUp' });
  const score1 = await evalJs(ws, `document.getElementById('hud-score').textContent`);
  console.log('score before/after holding Up:', score0, '->', score1);
  assert(Number(score1) > Number(score0), 'real keyboard input moves Pip and scores');
  await shot(ws, `${SHOT_DIR}/mc-e2e-play.png`);

  // Pause via the P key; focus lands on Resume. The old handler dropped
  // P/Esc/M whenever a panel button had focus, so prove all three work.
  await send(ws, 'Input.dispatchKeyEvent', { type: 'keyDown', code: 'KeyP', key: 'p' });
  await send(ws, 'Input.dispatchKeyEvent', { type: 'keyUp', code: 'KeyP', key: 'p' });
  await sleep(300);
  const paused = await evalJs(ws, `!document.getElementById('panel-pause').hidden`);
  assert(paused === true, 'P pauses with visible pause panel');
  const pausedAudio = await evalJs(ws, `window.__mcAudio || null`);
  assert(pausedAudio && pausedAudio.music === 0 && pausedAudio.tune === -1,
    'Pause stops the old loop job (no bleed under the pause card), got: ' + JSON.stringify(pausedAudio));
  const pauseFocus = await evalJs(ws, `document.activeElement && document.activeElement.id`);
  assert(pauseFocus === 'btn-resume', 'pause focuses the Resume action, got: ' + pauseFocus);
  await send(ws, 'Input.dispatchKeyEvent', { type: 'keyDown', code: 'KeyP', key: 'p' });
  await send(ws, 'Input.dispatchKeyEvent', { type: 'keyUp', code: 'KeyP', key: 'p' });
  await sleep(300);
  const resumedByP = await evalJs(ws, `document.getElementById('panel-pause').hidden`);
  assert(resumedByP === true, 'P resumes from the focused Resume button');

  // Pause again, then Esc resumes from the same focused button.
  await send(ws, 'Input.dispatchKeyEvent', { type: 'keyDown', code: 'KeyP', key: 'p' });
  await send(ws, 'Input.dispatchKeyEvent', { type: 'keyUp', code: 'KeyP', key: 'p' });
  await sleep(300);
  const pausedAgain = await evalJs(ws, `!document.getElementById('panel-pause').hidden`);
  assert(pausedAgain === true, 'P pauses again');
  await send(ws, 'Input.dispatchKeyEvent', { type: 'keyDown', code: 'Escape', key: 'Escape', windowsVirtualKeyCode: 27 });
  await send(ws, 'Input.dispatchKeyEvent', { type: 'keyUp', code: 'Escape', key: 'Escape', windowsVirtualKeyCode: 27 });
  await sleep(300);
  const resumedByEsc = await evalJs(ws, `document.getElementById('panel-pause').hidden`);
  assert(resumedByEsc === true, 'Esc resumes from the pause hub');

  // M toggles mute from the focused pause action (also dropped before).
  await send(ws, 'Input.dispatchKeyEvent', { type: 'keyDown', code: 'KeyP', key: 'p' });
  await send(ws, 'Input.dispatchKeyEvent', { type: 'keyUp', code: 'KeyP', key: 'p' });
  await sleep(300);
  const muteBefore = await evalJs(ws, `document.getElementById('btn-mute').textContent`);
  await send(ws, 'Input.dispatchKeyEvent', { type: 'keyDown', code: 'KeyM', key: 'm' });
  await send(ws, 'Input.dispatchKeyEvent', { type: 'keyUp', code: 'KeyM', key: 'm' });
  // The cue drains on a later frame and the HUD repaints on its own
  // cadence, so a fixed 80 ms read races the toggle on a slow host:
  // poll until both the button text changed and the target settled.
  const muteState = await waitForValue(
    ws,
    `[window.__mcMuteCueTarget, document.getElementById('btn-mute').textContent]`,
    (v) => Array.isArray(v) && v[1] !== muteBefore && v[0] === 0,
    'mute cue target settles to 0',
  );
  assert(Array.isArray(muteState) && muteState[0] === 0,
    'muting settles the target gain before the confirmation cue, got: ' + JSON.stringify(muteState && muteState[0]));
  const muteAfter = Array.isArray(muteState) ? muteState[1] : null;
  assert(muteAfter !== muteBefore,
    'M toggles mute from the focused pause action, got: ' + muteBefore + ' -> ' + muteAfter);
  await send(ws, 'Input.dispatchKeyEvent', { type: 'keyDown', code: 'KeyM', key: 'm' });
  await send(ws, 'Input.dispatchKeyEvent', { type: 'keyUp', code: 'KeyM', key: 'm' });
  const unmuteState = await waitForValue(
    ws,
    `[window.__mcMuteCueTarget, document.getElementById('btn-mute').textContent]`,
    (v) => Array.isArray(v) && v[1] === muteBefore && typeof v[0] === 'number' && v[0] > 0.01,
    'unmute cue target settles to the saved master',
  );
  assert(Array.isArray(unmuteState) && unmuteState[0] > 0.01,
    'unmuting settles the saved master before the confirmation cue, got: ' + JSON.stringify(unmuteState && unmuteState[0]));
  const muteRestored = Array.isArray(unmuteState) ? unmuteState[1] : null;
  assert(muteRestored === muteBefore, 'M toggles mute back, got: ' + muteRestored);
  await send(ws, 'Input.dispatchKeyEvent', { type: 'keyDown', code: 'Escape', key: 'Escape', windowsVirtualKeyCode: 27 });
  await send(ws, 'Input.dispatchKeyEvent', { type: 'keyUp', code: 'Escape', key: 'Escape', windowsVirtualKeyCode: 27 });
  await sleep(300);
  const resumedAfterMute = await evalJs(ws, `document.getElementById('panel-pause').hidden`);
  assert(resumedAfterMute === true, 'Esc resumes after the mute checks');

  // Round-25 keyboard contract: menu arrows never dispatch a rebound
  // gameplay action, P dispatches the Back *button* even after Back leaves
  // Escape, WASD twins move focus, and the M shortcut persists its mute.
  const tapKey = async (code, key, vk) => {
    await send(ws, 'Input.dispatchKeyEvent', { type: 'keyDown', code, key, windowsVirtualKeyCode: vk });
    await send(ws, 'Input.dispatchKeyEvent', { type: 'keyUp', code, key, windowsVirtualKeyCode: vk });
    await sleep(180);
  };
  await tapKey('Escape', 'Escape', 27);
  await sleep(250);
  await evalJs(ws, `document.getElementById('btn-pause-quit').click()`);
  await sleep(300);
  assert((await evalJs(ws, `!document.getElementById('panel-title').hidden`)) === true,
    'quit returns to the title for the keyboard contract checks');
  const quitAudio = await evalJs(ws, `window.__mcAudio || null`);
  assert(quitAudio && quitAudio.music === 1 && quitAudio.tune === 0 && quitAudio.loop === true,
    'quit restarts the title loop as a fresh job, got: ' + JSON.stringify(quitAudio));
  // Start from defaults so a persisted custom keymap from an earlier pass
  // cannot make the rebind captures conflict.
  await evalJs(ws, `localStorage.removeItem('maze-chase-settings')`);
  await send(ws, 'Page.navigate', { url: PAGE });
  await sleep(2500);
  await evalJs(ws, `document.getElementById('btn-title-settings').click()`);
  await sleep(300);
  const audioDefaults = await evalJs(ws, `[
    Number(document.getElementById('rng-master').value),
    Number(document.getElementById('rng-music').value),
    Number(document.getElementById('rng-sfx').value),
  ]`);
  assert(audioDefaults[0] === 80 && audioDefaults[1] === 60 && audioDefaults[2] === 80,
    'settings expose the documented 80/60/80 master/music/SFX defaults, got: ' + JSON.stringify(audioDefaults));
  const defaultMixLabels = await evalJs(ws, `['master', 'music', 'sfx'].map((k) => [
    document.getElementById('rng-' + k).value,
    document.getElementById('out-' + k).textContent.trim()
  ])`);
  assert(defaultMixLabels.every(([v, label]) => label === v + '%'),
    'each mixer row prints its live percent, got: ' + JSON.stringify(defaultMixLabels));
  await evalJs(ws, `(() => {
    const m = document.getElementById('rng-music');
    const s = document.getElementById('rng-sfx');
    m.value = 35; m.dispatchEvent(new Event('input', { bubbles: true }));
    s.value = 45; s.dispatchEvent(new Event('input', { bubbles: true }));
  })()`);
  await sleep(300);
  const audioBlob = await evalJs(ws, `localStorage.getItem('maze-chase-settings')`);
  const audioText = audioBlob ? Buffer.from(audioBlob, 'base64').toString('utf8') : '';
  assert(/^music = 0\.35$/m.test(audioText), 'music volume persists, got: ' + JSON.stringify(audioText.split('\n').filter((l) => l.startsWith('music'))));
  assert(/^sfx = 0\.45$/m.test(audioText), 'SFX volume persists, got: ' + JSON.stringify(audioText.split('\n').filter((l) => l.startsWith('sfx'))));
  const changedMixLabels = await evalJs(ws, `[
    document.getElementById('out-music').textContent.trim(),
    document.getElementById('out-sfx').textContent.trim()
  ]`);
  assert(changedMixLabels[0] === '35%' && changedMixLabels[1] === '45%',
    'mixer percents follow live slider moves, got: ' + JSON.stringify(changedMixLabels));
  // An unmapped key (F1) during rebind capture must cancel the Rust capture
  // too, or the next key (M) is swallowed by the stale capture (round 29).
  await evalJs(ws, `document.querySelectorAll('#rebind-list button')[4].click()`);
  const armedPauseLabel = await evalJs(ws, `document.querySelectorAll('#rebind-list button')[4].textContent`);
  assert(armedPauseLabel.includes('press a key'),
    'the Pause row is armed before the unmapped-key check, got: ' + armedPauseLabel);
  await tapKey('F1', 'F1', 112);
  const cancelledPauseLabel = await evalJs(ws, `document.querySelectorAll('#rebind-list button')[4].textContent`);
  assert(cancelledPauseLabel.includes('Pause: P'),
    'an unmapped key cancels the rebind capture, got: ' + cancelledPauseLabel);
  await tapKey('KeyM', 'm', 77);
  await sleep(500);
  const muteAfterUnmapped = await evalJs(ws, `document.getElementById('btn-mute').textContent`);
  assert(muteAfterUnmapped === 'Unmute',
    'the key after an unmapped rebind key still toggles mute, got: ' + muteAfterUnmapped);
  await tapKey('KeyM', 'm', 77);
  await sleep(500);
  const muteRestoredAfterUnmapped = await evalJs(ws, `document.getElementById('btn-mute').textContent`);
  assert(muteRestoredAfterUnmapped === 'Mute',
    'M restores the unmuted state after the unmapped-key check, got: ' + muteRestoredAfterUnmapped);
  // Round 30: an armed capture cannot survive leaving Settings. Back out,
  // Start, and hold ArrowUp: the movement key must reach the engine and the
  // Pause binding must stay P (no bind_pause = Up in the blob).
  await evalJs(ws, `document.querySelectorAll('#rebind-list button')[4].click()`);
  const armedBeforeLeave = await evalJs(ws, `document.querySelectorAll('#rebind-list button')[4].textContent`);
  assert(armedBeforeLeave.includes('press a key'),
    'the Pause row is armed before leaving Settings, got: ' + armedBeforeLeave);
  await evalJs(ws, `document.getElementById('btn-settings-back').click()`);
  await sleep(300);
  await evalJs(ws, `document.getElementById('btn-start').click()`);
  await sleep(500);
  const scoreBeforeLeave = await evalJs(ws, `document.getElementById('hud-score').textContent`);
  await send(ws, 'Input.dispatchKeyEvent', { type: 'keyDown', code: 'ArrowUp', key: 'ArrowUp' });
  await sleep(1500);
  await send(ws, 'Input.dispatchKeyEvent', { type: 'keyUp', code: 'ArrowUp', key: 'ArrowUp' });
  await sleep(200);
  const scoreAfterLeave = await evalJs(ws, `document.getElementById('hud-score').textContent`);
  assert(Number(scoreAfterLeave) > Number(scoreBeforeLeave),
    'the movement key reaches the engine after leaving Settings, got: ' + scoreBeforeLeave + ' -> ' + scoreAfterLeave);
  const pauseAfterLeave = await evalJs(ws, `window.__mazeExports.mc_binding(4) >>> 0`);
  assert(pauseAfterLeave === 12,
    'leaving Settings cancels the armed capture (Pause stays P), got key id ' + pauseAfterLeave);
  const leaveBlob = await evalJs(ws, `localStorage.getItem('maze-chase-settings')`);
  const leaveBlobText = leaveBlob ? Buffer.from(leaveBlob, 'base64').toString('utf8') : '';
  assert(!/^bind_pause = Up$/m.test(leaveBlobText),
    'the abandoned capture never persists bind_pause = Up');
  await tapKey('KeyP', 'p', 80);
  await sleep(300);
  assert((await evalJs(ws, `!document.getElementById('panel-pause').hidden`)) === true,
    'P pauses after the leave-Settings movement check');
  await evalJs(ws, `document.getElementById('btn-pause-quit').click()`);
  await sleep(300);
  await evalJs(ws, `document.getElementById('btn-title-settings').click()`);
  await sleep(300);
  // Escape cancels a capture even when a form control has focus, and the
  // next key is not consumed by a stale capture.
  await evalJs(ws, `document.querySelectorAll('#rebind-list button')[4].click()`);
  await evalJs(ws, `document.getElementById('rng-master').focus()`);
  await tapKey('Escape', 'Escape', 27);
  const escFromFieldLabel = await evalJs(ws, `document.querySelectorAll('#rebind-list button')[4].textContent`);
  assert(escFromFieldLabel.includes('Pause: P'),
    'Escape cancels the capture from a focused form control, got: ' + escFromFieldLabel);
  await evalJs(ws, `document.getElementById('rng-master').blur()`);
  const muteBeforeEscField = await evalJs(ws, `document.getElementById('btn-mute').textContent`);
  await tapKey('KeyM', 'm', 77);
  await sleep(500);
  const muteAfterEscField = await evalJs(ws, `document.getElementById('btn-mute').textContent`);
  assert(muteAfterEscField !== muteBeforeEscField,
    'the key after an Escape-from-field cancel is not consumed, got: ' + muteBeforeEscField + ' -> ' + muteAfterEscField);
  await tapKey('KeyM', 'm', 77);
  await sleep(500);
  // A touch pad press cancels an armed capture instead of completing the
  // Rust-side rebind behind the prompt's back.
  await evalJs(ws, `document.body.classList.add('pad-force')`);
  await evalJs(ws, `document.querySelectorAll('#rebind-list button')[4].click()`);
  await evalJs(ws, `document.getElementById('pad-down').dispatchEvent(new MouseEvent('mousedown', { bubbles: true, cancelable: true }))`);
  await sleep(150);
  const padBinding = await evalJs(ws, `window.__mazeExports.mc_binding(4) >>> 0`);
  assert(padBinding === 12, 'a pad press leaves the Pause binding at P, got key id ' + padBinding);
  const padLabel = await evalJs(ws, `document.querySelectorAll('#rebind-list button')[4].textContent`);
  assert(padLabel.includes('Pause: P'), 'a pad press clears the capture prompt, got: ' + padLabel);
  const muteBeforePad = await evalJs(ws, `document.getElementById('btn-mute').textContent`);
  await tapKey('KeyM', 'm', 77);
  await sleep(500);
  const muteAfterPad = await evalJs(ws, `document.getElementById('btn-mute').textContent`);
  assert(muteAfterPad !== muteBeforePad,
    'no capture remains after a pad press, got: ' + muteBeforePad + ' -> ' + muteAfterPad);
  await tapKey('KeyM', 'm', 77);
  await sleep(500);
  await evalJs(ws, `document.body.classList.remove('pad-force')`);
  // Arming a second row resets the previous row's prompt.
  await evalJs(ws, `document.querySelectorAll('#rebind-list button')[4].click()`);
  await evalJs(ws, `document.querySelectorAll('#rebind-list button')[6].click()`);
  const promptRows = await evalJs(ws, `(() => {
    const rows = Array.from(document.querySelectorAll('#rebind-list button'));
    return [rows.filter((b) => b.textContent.includes('press a key')).length,
      rows[4].textContent, rows[6].textContent];
  })()`);
  assert(promptRows[0] === 1 && promptRows[1].includes('Pause: P') && promptRows[2].includes('press a key'),
    'only the newest armed row carries the capture prompt, got: ' + JSON.stringify(promptRows));
  await tapKey('Escape', 'Escape', 27);
  // Rebind Pause to ArrowUp through the real rebind control.
  await evalJs(ws, `document.querySelectorAll('#rebind-list button')[4].click()`);
  await tapKey('ArrowUp', 'ArrowUp', 38);
  const pauseBinding = await evalJs(ws, `document.querySelectorAll('#rebind-list button')[4].textContent`);
  assert(pauseBinding.includes('ArrowUp'), 'the rebind control captures ArrowUp for Pause, got: ' + pauseBinding);
  const pauseBlob = await evalJs(ws, `localStorage.getItem('maze-chase-settings')`);
  const pauseBlobText = pauseBlob ? Buffer.from(pauseBlob, 'base64').toString('utf8') : '';
  assert(/^bind_pause = Up$/m.test(pauseBlobText),
    'the rebind capture persists the Pause binding in the settings blob, got: ' + JSON.stringify(pauseBlobText.split('\n').filter((l) => l.startsWith('bind_pause'))));
  await send(ws, 'Page.navigate', { url: PAGE });
  await sleep(2500);
  await evalJs(ws, `document.getElementById('btn-title-settings').click()`);
  await sleep(300);
  const pauseBindingReloaded = await evalJs(ws, `document.querySelectorAll('#rebind-list button')[4].textContent`);
  assert(pauseBindingReloaded.includes('ArrowUp'),
    'the Pause binding survives a reload, got: ' + pauseBindingReloaded);
  await evalJs(ws, `document.getElementById('btn-settings-back').click()`);
  await sleep(250);
  // On the pause hub, the rebound Pause key must only move focus.
  await evalJs(ws, `document.getElementById('btn-start').click()`);
  await sleep(500);
  await evalJs(ws, `document.getElementById('btn-pause').click()`);
  await sleep(300);
  const pauseBefore = await evalJs(ws, `[!document.getElementById('panel-pause').hidden, document.activeElement && document.activeElement.id]`);
  await tapKey('ArrowUp', 'ArrowUp', 38);
  const pauseAfter = await evalJs(ws, `[!document.getElementById('panel-pause').hidden, document.activeElement && document.activeElement.id]`);
  assert(pauseBefore[0] === true, 'the pause hub is open before the rebound-arrow check');
  assert(pauseAfter[0] === true, 'a rebound Pause on ArrowUp never fires from menu focus movement');
  assert(pauseAfter[1] !== pauseBefore[1],
    'ArrowUp still moves focus on the pause hub, got: ' + pauseBefore[1] + ' -> ' + pauseAfter[1]);
  await evalJs(ws, `document.getElementById('btn-resume').click()`);
  await sleep(300);
  // Rebind Back off Escape (to Space, freeing Escape) while Pause keeps
  // ArrowUp, then prove the documented P shortcut still backs out.
  await evalJs(ws, `document.getElementById('btn-pause').click()`);
  await sleep(250);
  await evalJs(ws, `document.getElementById('btn-pause-quit').click()`);
  await sleep(300);
  await evalJs(ws, `document.getElementById('btn-title-settings').click()`);
  await sleep(300);
  await evalJs(ws, `document.querySelectorAll('#rebind-list button')[6].click()`);
  await tapKey('Space', ' ', 32);
  const backBinding = await evalJs(ws, `document.querySelectorAll('#rebind-list button')[6].textContent`);
  assert(backBinding.includes('Space'), 'the rebind control moves Back off Escape to Space, got: ' + backBinding);
  await evalJs(ws, `document.getElementById('btn-settings-back').click()`);
  await sleep(250);
  await evalJs(ws, `document.getElementById('btn-title-help').click()`);
  await sleep(250);
  assert((await evalJs(ws, `!document.getElementById('panel-help').hidden`)) === true,
    'Help opens before the P/Back check');
  await tapKey('KeyP', 'p', 80);
  assert((await evalJs(ws, `document.getElementById('panel-help').hidden`)) === true,
    'P dispatches the Back action even when Escape is no longer bound to Back');
  // WASD twins move focus without firing their (movement) actions.
  await evalJs(ws, `document.getElementById('btn-start').focus()`);
  await tapKey('KeyS', 's', 83);
  const wasdFocus = await evalJs(ws, `document.activeElement && document.activeElement.id`);
  assert(wasdFocus === 'btn-title-help',
    'S moves focus from Start to the next title action like ArrowDown, got: ' + wasdFocus);
  // The persisted keymap (Pause on ArrowUp, Back on Space) restores on
  // reload; M must also write the settings blob and the mute must survive
  // the next reload.
  await send(ws, 'Page.navigate', { url: PAGE });
  await sleep(2500);
  await tapKey('KeyM', 'm', 77);
  await sleep(700);
  const muteBlob = await evalJs(ws, `localStorage.getItem('maze-chase-settings')`);
  const muteBlobText = muteBlob ? Buffer.from(muteBlob, 'base64').toString('utf8') : '';
  assert(/^mute = true$/m.test(muteBlobText),
    'M persists the mute in the settings blob, got: ' + JSON.stringify(muteBlobText.split('\n').filter((l) => l.startsWith('mute'))));
  await send(ws, 'Page.navigate', { url: PAGE });
  await sleep(2500);
  const muteReloaded = await evalJs(ws, `document.getElementById('btn-mute').textContent`);
  assert(muteReloaded === 'Unmute', 'keyboard mute survives a reload, got: ' + muteReloaded);
  await tapKey('KeyM', 'm', 77);
  await sleep(700);
  const muteOff = await evalJs(ws, `document.getElementById('btn-mute').textContent`);
  assert(muteOff === 'Mute', 'M restores the unmuted state, got: ' + muteOff);

  // The fright route drives raw key id 1 (ArrowUp); clear the persisted
  // keymap (Pause on ArrowUp) and reboot so the route's movement keys are
  // not consumed by the rebind.
  await evalJs(ws, `localStorage.removeItem('maze-chase-settings')`);
  await send(ws, 'Page.navigate', { url: PAGE });
  await sleep(2500);

  // Fright HUD: the badge announces the active window for its whole
  // duration; the 30-segment meter joins only for the final 1.5 s tail.
  // Drive the same deterministic route the node harness uses, but on a
  // controlled clock: the page loop steps the engine from
  // performance.now(), so a wall-clock hold on a slow host advances fewer
  // sim ticks than the route expects. Advancing a fake clock by 16 ms per
  // rendered frame and holding each leg for the harness's 62.5 Hz frame
  // count makes the route identical on every host.
  const fid = { up: 1, down: 2, left: 3, right: 4 };
  const hasExports = await evalJs(ws, `!!window.__mazeExports`);
  assert(hasExports === true, 'page wasm exports captured for the fright HUD drive');
  if (hasExports) {
    // Run the route on a stacked phone viewport so the compact score
    // strip above the board is the visible fright surface (the full
    // HUD sits below the fold there). Baseline strip and board heights
    // are captured before the turn starts: the groove is always laid
    // out, so neither may move when the turn begins.
    await send(ws, 'Emulation.setDeviceMetricsOverride', { width: 390, height: 844, deviceScaleFactor: 2, mobile: true });
    await sleep(400);
    const frightBase = await evalJs(ws, `(() => {
      const c = document.getElementById('game-canvas').getBoundingClientRect();
      const m = document.getElementById('mini-hud').getBoundingClientRect();
      return [c.height, m.height, m.top, m.bottom, innerHeight];
    })()`);
    console.log('fright baseline (canvasH, stripH, stripTop, stripBottom, vh):', JSON.stringify(frightBase));
    await evalJs(ws, `(() => {
      const realNow = performance.now.bind(performance);
      let fake = realNow();
      Object.defineProperty(performance, 'now', {
        configurable: true,
        writable: true,
        value: () => { fake += 16; return fake; },
      });
      window.__mcRestoreNow = () => {
        try { delete performance.now; } catch (e) {}
        window.__mcRestoreNow = null;
      };
    })()`);
    const frameNo = () => evalJs(ws, `window.__mazeExports.mc_frame_no() >>> 0`);
    const waitFrames = async (frames) => {
      const start = await frameNo();
      const deadline = Date.now() + frames * 250 + 5000;
      for (;;) {
        const now = await frameNo();
        if (now - start >= frames) return;
        if (Date.now() > deadline) {
          console.log('waitFrames timed out:', frames, 'advanced', now - start);
          return;
        }
        await sleep(20);
      }
    };
    const fkey = async (id, frames) => {
      await evalJs(ws, `window.__mazeExports.mc_key(${id}, 1)`);
      await waitFrames(frames);
      await evalJs(ws, `window.__mazeExports.mc_key(${id}, 0)`);
      await waitFrames(3);
    };
    const framesFor = (seconds) => Math.round(seconds * 62.5);
    await evalJs(ws, `window.__mazeExports.mc_reset(12345, 0, 1, 0)`);
    await waitFrames(13);
    await evalJs(ws, `window.__mazeExports.mc_press(4)`);
    await waitFrames(19);
    for (const [dir, seconds] of [
      ['right', 0.2], ['down', 1.2], ['left', 2.0], ['up', 0.60], ['right', 0.2],
    ]) {
      await fkey(fid[dir], framesFor(seconds));
    }
    const sampleFright = `(() => {
      const e = window.__mazeExports;
      const mini = document.getElementById('mini-hud');
      const mr = mini.getBoundingClientRect();
      const cr = document.getElementById('game-canvas').getBoundingClientRect();
      return {
        active: e.mc_fright_active() >>> 0,
        flash: e.mc_fright_flash() >>> 0,
        segs: e.mc_fright_segments() >>> 0,
        hidden: document.getElementById('fright-meter').hidden,
        segsVisible: document.getElementById('fright-segs').getClientRects().length > 0,
        text: document.getElementById('hud-fright').textContent,
        miniFright: mini.classList.contains('fright') ? 1 : 0,
        miniFill: parseFloat(document.getElementById('mini-fright-fill').style.width) || 0,
        miniDotsFill: parseFloat(document.getElementById('mini-dots-fill').style.width) || 0,
        hudDotsFill: parseFloat(document.getElementById('hud-dots-fill').style.width) || 0,
        miniDotsH: document.getElementById('mini-dots-bar').getBoundingClientRect().height,
        miniH: mr.height,
        miniTop: mr.top,
        miniBottom: mr.bottom,
        innerH: innerHeight,
        canvasH: cr.height,
      };
    })()`;
    // The HUD repaints at 4 Hz; wait for that tick within a frame budget
    // so a fast or slow rAF cadence cannot skip the early window.
    const earlyStart = await frameNo();
    let early = null;
    for (;;) {
      early = await evalJs(ws, sampleFright);
      if (early.active === 1 && early.hidden === false && early.miniFright === 1 && early.miniFill === 100) break;
      if ((await frameNo()) - earlyStart >= 60) break;
      await sleep(25);
    }
    console.log('fright early:', JSON.stringify(early));
    assert(early.active === 1 && early.flash === 0 && early.segs === 0,
      'deterministic route reaches the early fright window');
    assert(early.hidden === false, 'fright badge is visible for the whole active window, not only its final tail');
    assert(early.segsVisible === false, 'the 30-segment meter stays out of the early fright window');
    assert(/FRIGHT/.test(early.text), 'active fright badge names the fright, got: ' + early.text);
    assert(early.miniFright === 1 && early.miniFill === 100,
      `score strip tints and its fright fill is full in the early window (class ${early.miniFright}, fill ${early.miniFill})`);
    assert(Math.abs(early.miniDotsFill - early.hudDotsFill) < 0.1 && Math.abs(early.miniDotsH - 5) < 0.6,
      `pickups groove beside the fright groove mirrors the full HUD completion fill during fright (strip ${early.miniDotsFill}%, HUD ${early.hudDotsFill}%, track ${early.miniDotsH}px)`);
    assert(early.miniTop >= 0 && early.miniBottom <= early.innerH,
      `score strip stays inside the phone viewport during fright (${early.miniTop}..${early.miniBottom} of ${early.innerH})`);
    assert(Math.abs(early.canvasH - frightBase[0]) < 1 && Math.abs(early.miniH - frightBase[1]) < 1,
      `fright starting does not resize the strip or the board (strip ${frightBase[1]} -> ${early.miniH}, canvas ${frightBase[0]} -> ${early.canvasH})`);
    // 3.7 s of sim time, then wait for the 4 Hz HUD to publish the tail;
    // the 1.5 s tail leaves slack for one repaint.
    await waitFrames(231);
    const tailStart = await frameNo();
    let late = null;
    for (;;) {
      late = await evalJs(ws, sampleFright);
      if (late.active === 1 && late.segs >= 1 && late.segsVisible && late.miniFill > 0 && late.miniFill < 100) break;
      if ((await frameNo()) - tailStart >= 90) break;
      await sleep(25);
    }
    console.log('fright tail:', JSON.stringify(late));
    assert(late.active === 1 && late.segs >= 1 && late.segs <= 30,
      'countdown reaches the final tail inside 1..30, got ' + late.segs);
    assert(late.hidden === false, 'fright meter stays visible while the tail drains');
    assert(late.segsVisible === true, 'the 30-segment meter joins for the final tail');
    assert(late.miniFright === 1 && late.miniFill > 0 && late.miniFill < 100,
      `score strip fill drains with the tail countdown (fill ${late.miniFill} at ${late.segs} segments left)`);
    assert(/FRIGHT ENDING|THE TURN ENDS/.test(late.text),
      'tail badge names the ending, got: ' + late.text);
    // Relish ring: a fresh deterministic reset (the reset is the sync
    // point, so the fright tail polling above cannot skew this route),
    // the same sunseed legs for early cover, then a right/down/left/up
    // cycle of 0.5 s legs until 70 crumbs ripen a relish. The node
    // harness on the shipped wasm reaches the spawn on leg 28 with one
    // wick spent; here each leg is frame-counted like the fright route
    // and every leg polls the exports plus the strip for the ring the
    // 4 Hz HUD tick publishes beside the full HUD relish badge. The
    // same samples pin the countdown drain: with no turn running the
    // strip's right groove fills teal by the exported ripe-window
    // fraction, and continuing the cycle (the continuation the node
    // route search measured still ripe 9.75 s on) drains it without
    // moving the strip or the board.
    const relishBase = await evalJs(ws, `(() => {
      const c = document.getElementById('game-canvas').getBoundingClientRect();
      const m = document.getElementById('mini-hud').getBoundingClientRect();
      return [c.height, m.height];
    })()`);
    const sampleRelish = `(() => {
      const e = window.__mazeExports;
      const mini = document.getElementById('mini-hud');
      const mr = mini.getBoundingClientRect();
      const cr = document.getElementById('game-canvas').getBoundingClientRect();
      return {
        active: e.mc_relish_active() >>> 0,
        value: e.mc_relish_value() >>> 0,
        frac: e.mc_relish_window_left(),
        secs: typeof e.mc_relish_seconds_left === 'function' ? e.mc_relish_seconds_left() : -1,
        fright: e.mc_fright_active() >>> 0,
        lives: e.mc_lives() >>> 0,
        screen: e.mc_screen() >>> 0,
        miniRelish: mini.classList.contains('relish') ? 1 : 0,
        ring: getComputedStyle(mini).boxShadow,
        miniCount: mini.classList.contains('relish-count') ? 1 : 0,
        miniTint: mini.classList.contains('fright') ? 1 : 0,
        miniFill: parseFloat(document.getElementById('mini-fright-fill').style.width) || 0,
        fillBg: getComputedStyle(document.getElementById('mini-fright-fill')).backgroundColor,
        hudHidden: document.getElementById('hud-relish').hidden,
        hudText: document.getElementById('hud-relish').textContent,
        badgeH: document.getElementById('hud-relish').getBoundingClientRect().height,
        badgeRightRelHud: document.getElementById('hud-relish').getBoundingClientRect().right -
          document.getElementById('hud').getBoundingClientRect().right,
        miniH: mr.height, miniTop: mr.top, miniBottom: mr.bottom, innerH: innerHeight,
        canvasH: cr.height,
      };
    })()`;
    await evalJs(ws, `window.__mazeExports.mc_reset(12345, 0, 1, 0)`);
    await waitFrames(13);
    await evalJs(ws, `window.__mazeExports.mc_press(4)`);
    await waitFrames(19);
    for (const [dir, seconds] of [
      ['right', 0.2], ['down', 1.2], ['left', 2.0], ['up', 0.60], ['right', 0.2],
    ]) {
      await fkey(fid[dir], framesFor(seconds));
    }
    const relishCycle = ['right', 'down', 'left', 'up'];
    let ripe = null;
    for (let leg = 0; leg < 60 && !ripe; leg++) {
      await fkey(fid[relishCycle[leg % 4]], framesFor(0.5));
      const pollStart = await frameNo();
      for (;;) {
        const s = await evalJs(ws, sampleRelish);
        if (s.active === 1 && s.miniRelish === 1) { ripe = s; break; }
        if (s.screen !== 4 || s.lives === 0) { ripe = s; break; }
        if ((await frameNo()) - pollStart >= 40) break;
        await sleep(25);
      }
    }
    console.log('relish ripe:', JSON.stringify(ripe));
    assert(ripe !== null && ripe.active === 1 && ripe.screen === 4,
      'deterministic cycle route ripens a relish while still playing, got: ' + JSON.stringify(ripe));
    assert(ripe.miniRelish === 1 && /79, 209, 197/.test(ripe.ring),
      `score strip shows the teal relish ring while a relish is ripe (ring: ${ripe.ring})`);
    const ripeBadge = /^RELISH \+(\d+) (\d+\.\d)s$/.exec(ripe.hudText || '');
    assert(ripe.hudHidden === false && ripeBadge !== null && Number(ripeBadge[1]) === ripe.value,
      `full HUD relish badge agrees with the ripe state (hidden ${ripe.hudHidden}, text ${ripe.hudText}, value ${ripe.value})`);
    // The badge carries the seconds left in tenths beside the value
    // (the wide-screen countdown, since the strip is hidden there):
    // the parsed tenths agree with the exported seconds within one
    // 4 Hz HUD tick, and the badge stays one line inside the HUD.
    assert(ripe.secs > 6.5 && ripe.secs <= 9.5 &&
      Math.abs((ripeBadge ? Number(ripeBadge[2]) : -1) - ripe.secs) < 0.35,
      `full HUD badge shows the seconds left (text ${ripe.hudText}, exported ${ripe.secs})`);
    assert(ripe.badgeH < 30 && ripe.badgeRightRelHud <= 0,
      `counted badge stays one line inside the HUD (height ${ripe.badgeH}, right rel HUD ${ripe.badgeRightRelHud})`);
    assert(Math.abs(ripe.canvasH - relishBase[0]) < 1 && Math.abs(ripe.miniH - relishBase[1]) < 1,
      `relish ripening does not resize the strip or the board (strip ${relishBase[1]} -> ${ripe.miniH}, canvas ${relishBase[0]} -> ${ripe.canvasH})`);
    assert(ripe.miniTop >= 0 && ripe.miniBottom <= ripe.innerH,
      `score strip stays inside the phone viewport while a relish is ripe (${ripe.miniTop}..${ripe.miniBottom} of ${ripe.innerH})`);
    // Countdown drain: the sunseed legs' turn is long over by the spawn,
    // so the right groove is on relish duty here (teal fill, strip not
    // tinted), mirroring the exported remaining fraction on the same
    // 4 Hz tick (tolerance covers one tick of sim drift, about 2.5pp).
    assert(ripe.frac > 0.7 && ripe.frac <= 1,
      `relish window reads near-full at the ripe sample (frac ${ripe.frac})`);
    assert(ripe.miniCount === 1 && ripe.miniTint === 0 && ripe.fright === 0,
      `strip groove is on relish-countdown duty with no turn running (count ${ripe.miniCount}, tint ${ripe.miniTint}, fright ${ripe.fright})`);
    assert(/79, 209, 197/.test(ripe.fillBg),
      `countdown fill paints in the relish teal (bg ${ripe.fillBg})`);
    assert(ripe.miniFill > 50 && Math.abs(ripe.miniFill - ripe.frac * 100) < 6,
      `countdown fill mirrors the exported window fraction (fill ${ripe.miniFill}%, frac ${ripe.frac})`);
    // Continue the same 0.5 s cycle leg by leg, stopping as soon as a
    // sample shows the window drained by a quarter with the fill
    // mirroring it: the route is frame-counted, but the between-leg
    // polls advance a few frames on the last heading, so a fixed
    // ten-leg continuation is host-speed dependent (the node search
    // measured this continuation still ripe 9.75 s on; in-page samples
    // each leg, so the drain sample lands within about five legs).
    let drained = null;
    for (let leg = 0; leg < 12 && !drained; leg++) {
      await fkey(fid[relishCycle[leg % 4]], framesFor(0.5));
      const pollStart = await frameNo();
      for (;;) {
        const s = await evalJs(ws, sampleRelish);
        if (s.active === 1 && s.miniCount === 1 && s.frac <= ripe.frac - 0.25 &&
            Math.abs(s.miniFill - s.frac * 100) < 6) { drained = s; break; }
        if (s.active !== 1 || s.screen !== 4) { drained = s; break; }
        if ((await frameNo()) - pollStart >= 40) break;
        await sleep(25);
      }
    }
    console.log('relish drained:', JSON.stringify(drained));
    assert(drained !== null && drained.active === 1 && drained.screen === 4,
      'relish still waits while the window drains, got: ' + JSON.stringify(drained));
    assert(drained.frac < ripe.frac - 0.2,
      `window fraction drains by over 0.2 within a few cycle legs (frac ${ripe.frac} -> ${drained.frac})`);
    assert(drained.miniCount === 1 && drained.miniTint === 0 && /79, 209, 197/.test(drained.fillBg),
      `countdown drain stays teal on relish duty (count ${drained.miniCount}, tint ${drained.miniTint}, bg ${drained.fillBg})`);
    assert(drained.miniFill > 0 && drained.miniFill < ripe.miniFill - 15 &&
      Math.abs(drained.miniFill - drained.frac * 100) < 6,
      `countdown fill drains with the window (fill ${ripe.miniFill}% -> ${drained.miniFill}%, frac ${drained.frac})`);
    assert(Math.abs(drained.canvasH - relishBase[0]) < 1 && Math.abs(drained.miniH - relishBase[1]) < 1,
      `countdown draining does not resize the strip or the board (strip ${relishBase[1]} -> ${drained.miniH}, canvas ${relishBase[0]} -> ${drained.canvasH})`);
    const drainedBadge = /^RELISH \+(\d+) (\d+\.\d)s$/.exec(drained.hudText || '');
    assert(drained.secs > 0 && drained.secs < ripe.secs - 2 &&
      drainedBadge !== null && Number(drainedBadge[1]) === drained.value &&
      Math.abs(Number(drainedBadge[2]) - drained.secs) < 0.35,
      `badge seconds drain with the window (text ${drained.hudText}, exported ${drained.secs} after ${ripe.secs})`);
    // Mode clock: Sprint (the Harsh preset) and Time Attack run budgets
    // the browser HUD never showed (only the terminal CLOCK row does),
    // so add counter-evidence on the same fake clock: a classic reset
    // hides the Clock row and the strip stays empty, a sprint reset
    // shows "elapsed / 300s" in the full HUD while the strip's right
    // groove rises in ink by elapsed/par with neither tint nor relish
    // duty, and the same drive under time-attack reads "/ 120s" with
    // the fill at elapsed/120. The strip and board heights are pinned
    // against the classic baseline throughout.
    const clockBase = await evalJs(ws, `(() => {
      const c = document.getElementById('game-canvas').getBoundingClientRect();
      const m = document.getElementById('mini-hud').getBoundingClientRect();
      return [c.height, m.height];
    })()`);
    const sampleClock = `(() => {
      const e = window.__mazeExports;
      const mini = document.getElementById('mini-hud');
      const mr = mini.getBoundingClientRect();
      const cr = document.getElementById('game-canvas').getBoundingClientRect();
      const clock = document.getElementById('hud-clock');
      return {
        mode: e.mc_mode() >>> 0,
        elapsed: e.mc_mode_elapsed(),
        limit: e.mc_mode_limit(),
        screen: e.mc_screen() >>> 0,
        clockHidden: clock.hidden,
        labelHidden: document.getElementById('hud-clock-label').hidden,
        clockText: clock.textContent,
        miniClock: mini.classList.contains('mode-clock') ? 1 : 0,
        miniTint: mini.classList.contains('fright') ? 1 : 0,
        miniCount: mini.classList.contains('relish-count') ? 1 : 0,
        miniFill: parseFloat(document.getElementById('mini-fright-fill').style.width) || 0,
        fillBg: getComputedStyle(document.getElementById('mini-fright-fill')).backgroundColor,
        miniH: mr.height, miniTop: mr.top, miniBottom: mr.bottom, innerH: innerHeight,
        canvasH: cr.height,
      };
    })()`;
    const pollClock = async (pred, budgetFrames) => {
      const start = await frameNo();
      let s = null;
      for (;;) {
        s = await evalJs(ws, sampleClock);
        if (pred(s)) return s;
        if ((await frameNo()) - start >= budgetFrames) return s;
        await sleep(25);
      }
    };
    await evalJs(ws, `window.__mazeExports.mc_reset(12345, 0, 1, 0)`);
    await waitFrames(13);
    const classicClock = await pollClock((s) => s.clockHidden && s.miniClock === 0, 120);
    console.log('mode clock classic:', JSON.stringify(classicClock));
    assert(classicClock.mode === 0 && classicClock.limit === 0 && classicClock.clockHidden && classicClock.labelHidden && classicClock.miniClock === 0,
      'untimed classic hides the Clock row and carries no strip clock duty, got: ' + JSON.stringify(classicClock));
    assert(Math.abs(classicClock.canvasH - clockBase[0]) < 1 && Math.abs(classicClock.miniH - clockBase[1]) < 1,
      `classic baseline does not resize the strip or the board (strip ${clockBase[1]} -> ${classicClock.miniH}, canvas ${clockBase[0]} -> ${classicClock.canvasH})`);
    await evalJs(ws, `window.__mazeExports.mc_reset(12345, 0, 1, 2)`);
    await waitFrames(13);
    await waitFrames(framesFor(2.0));
    const sprintClock = await pollClock((s) => !s.clockHidden && s.miniClock === 1 && s.elapsed > 1.0, 150);
    console.log('mode clock sprint:', JSON.stringify(sprintClock));
    assert(sprintClock.mode === 2 && sprintClock.limit === 300 && sprintClock.screen === 4 && sprintClock.elapsed > 1.0,
      'sprint reset runs the par clock while still playing, got: ' + JSON.stringify(sprintClock));
    const sprintText = /^(\d+\.\d)s \/ 300s$/.exec(sprintClock.clockText);
    assert(!sprintClock.clockHidden && !sprintClock.labelHidden && sprintText !== null &&
        Math.abs(parseFloat(sprintText[1]) - sprintClock.elapsed) < 0.6,
      `full HUD Clock row shows elapsed against the 300s par (text ${sprintClock.clockText}, elapsed ${sprintClock.elapsed})`);
    assert(sprintClock.miniClock === 1 && sprintClock.miniTint === 0 && sprintClock.miniCount === 0,
      `strip groove is on mode-clock duty with no turn or relish running (clock ${sprintClock.miniClock}, tint ${sprintClock.miniTint}, count ${sprintClock.miniCount})`);
    assert(/242, 234, 216/.test(sprintClock.fillBg),
      `mode-clock fill paints in the ink colour (bg ${sprintClock.fillBg})`);
    assert(Math.abs(sprintClock.miniFill - sprintClock.elapsed * 100 / sprintClock.limit) < 1,
      `strip fill mirrors elapsed/par (fill ${sprintClock.miniFill}%, elapsed ${sprintClock.elapsed}s of ${sprintClock.limit}s)`);
    assert(Math.abs(sprintClock.canvasH - clockBase[0]) < 1 && Math.abs(sprintClock.miniH - clockBase[1]) < 1,
      `sprint clock does not resize the strip or the board (strip ${clockBase[1]} -> ${sprintClock.miniH}, canvas ${clockBase[0]} -> ${sprintClock.canvasH})`);
    assert(sprintClock.miniTop >= 0 && sprintClock.miniBottom <= sprintClock.innerH,
      `score strip stays inside the phone viewport under the mode clock (${sprintClock.miniTop}..${sprintClock.miniBottom} of ${sprintClock.innerH})`);
    await waitFrames(framesFor(2.0));
    const sprintLater = await pollClock(
      (s) => s.elapsed > sprintClock.elapsed + 1.0 && s.miniFill > sprintClock.miniFill, 150);
    console.log('mode clock sprint later:', JSON.stringify(sprintLater));
    assert(sprintLater.mode === 2 && sprintLater.screen === 4 && sprintLater.elapsed > sprintClock.elapsed + 1.0,
      `sprint clock keeps advancing under play (elapsed ${sprintClock.elapsed} -> ${sprintLater.elapsed})`);
    assert(sprintLater.miniFill > sprintClock.miniFill &&
        Math.abs(sprintLater.miniFill - sprintLater.elapsed * 100 / sprintLater.limit) < 1,
      `strip fill rises with the clock (fill ${sprintClock.miniFill}% -> ${sprintLater.miniFill}%)`);
    await evalJs(ws, `window.__mazeExports.mc_reset(12345, 0, 1, 1)`);
    await waitFrames(13);
    await waitFrames(framesFor(1.5));
    const attackClock = await pollClock((s) => !s.clockHidden && s.miniClock === 1 && s.elapsed > 1.0, 150);
    console.log('mode clock time-attack:', JSON.stringify(attackClock));
    assert(attackClock.mode === 1 && attackClock.limit === 120 && attackClock.screen === 4 && attackClock.elapsed > 1.0,
      'time-attack reset runs the limit clock while still playing, got: ' + JSON.stringify(attackClock));
    const attackText = /^(\d+\.\d)s \/ 120s$/.exec(attackClock.clockText);
    assert(!attackClock.clockHidden && attackText !== null &&
        Math.abs(parseFloat(attackText[1]) - attackClock.elapsed) < 0.6,
      `full HUD Clock row shows elapsed against the 120s limit (text ${attackClock.clockText}, elapsed ${attackClock.elapsed})`);
    assert(attackClock.miniClock === 1 && attackClock.miniTint === 0 && attackClock.miniCount === 0 &&
        /242, 234, 216/.test(attackClock.fillBg) &&
        Math.abs(attackClock.miniFill - attackClock.elapsed * 100 / attackClock.limit) < 1,
      `strip fill mirrors elapsed/limit in ink (fill ${attackClock.miniFill}%, bg ${attackClock.fillBg})`);
    assert(Math.abs(attackClock.canvasH - clockBase[0]) < 1 && Math.abs(attackClock.miniH - clockBase[1]) < 1,
      `time-attack clock does not resize the strip or the board (strip ${clockBase[1]} -> ${attackClock.miniH}, canvas ${clockBase[0]} -> ${attackClock.canvasH})`);
    // The Clock row makes the side HUD one row taller in timed modes:
    // pin it inside the shortest landscape viewport, where the HUD
    // sits beside the board, then hand the later sections their
    // classic run back (the stacked-strip invariants below assume no
    // groove fill is owed).
    await send(ws, 'Emulation.setDeviceMetricsOverride', { width: 568, height: 320, deviceScaleFactor: 2, mobile: true });
    await sleep(500);
    await evalJs(ws, `window.__mazeExports.mc_reset(12345, 0, 1, 2)`);
    await waitFrames(13);
    const landscapeClock = await pollClock((s) => !s.clockHidden && s.mode === 2 && s.screen === 4, 150);
    const landscapeRow = await evalJs(ws, `(() => {
      const c = document.getElementById('hud-clock');
      const r = c.getBoundingClientRect();
      const h = document.getElementById('hud').getBoundingClientRect();
      const hit = document.elementFromPoint(r.x + r.width / 2, r.y + r.height / 2);
      return [r.top, r.bottom, h.top, h.bottom, innerHeight, hit === c ? 1 : 0, c.textContent];
    })()`);
    console.log('mode clock landscape 568x320:', JSON.stringify(landscapeClock), JSON.stringify(landscapeRow));
    assert(!landscapeClock.clockHidden && landscapeRow[0] >= 0 && landscapeRow[1] <= landscapeRow[4] && landscapeRow[5] === 1,
      `Clock row is inside 568x320 and hit-testable beside the board (row ${landscapeRow[0]}..${landscapeRow[1]} of ${landscapeRow[4]}, text ${landscapeRow[6]})`);
    assert(landscapeRow[2] >= 0 && landscapeRow[3] <= landscapeRow[4],
      `HUD including the Clock row stays inside 568x320 (hud ${landscapeRow[2]}..${landscapeRow[3]} of ${landscapeRow[4]})`);
    await send(ws, 'Emulation.setDeviceMetricsOverride', { width: 390, height: 844, deviceScaleFactor: 2, mobile: true });
    await sleep(300);
    await evalJs(ws, `window.__mazeExports.mc_reset(12345, 0, 1, 0)`);
    await waitFrames(13);
    const classicRestored = await pollClock((s) => s.clockHidden && s.miniClock === 0, 150);
    assert(classicRestored.mode === 0 && classicRestored.clockHidden && classicRestored.miniClock === 0,
      'classic reset after the clock drives hides the row and clears the strip duty again, got: ' + JSON.stringify(classicRestored));
    await evalJs(ws, `window.__mcRestoreNow && window.__mcRestoreNow()`);
  }

  // Touch swipe on the canvas (up-right flick) must not error or leave play.
  // Steering must already have fired on touchmove, before touchend: read the
  // harness swipe log while the finger is still down.
  const box = await evalJs(ws, `(() => { const r = document.getElementById('game-canvas').getBoundingClientRect(); return [r.x + r.width / 2, r.y + r.height / 2]; })()`);
  const swipeLog = async () => evalJs(ws, `window.__mcSwipeLog.map((e) => [e[0], e[1]])`);
  // Touch dispatches land asynchronously, so poll for the expected count
  // instead of reading the log in the same tick as the dispatch.
  const waitSwipes = async (n) => {
    const deadline = Date.now() + 3000;
    let log = await swipeLog();
    while (log.length < n && Date.now() < deadline) {
      await sleep(50);
      log = await swipeLog();
    }
    return log;
  };
  await evalJs(ws, `window.__mcSwipeLog.length = 0`);
  await send(ws, 'Input.dispatchTouchEvent', { type: 'touchStart', touchPoints: [{ x: box[0], y: box[1], id: 1 }] });
  for (let i = 1; i <= 5; i++) {
    await send(ws, 'Input.dispatchTouchEvent', { type: 'touchMove', touchPoints: [{ x: box[0] + i * 20, y: box[1] - i * 20, id: 1 }] });
  }
  const firedBeforeEnd = await waitSwipes(1);
  console.log('swipes fired before touchend (diagonal flick):', JSON.stringify(firedBeforeEnd));
  assert(firedBeforeEnd.length >= 1, 'swipe steering fires on touchmove, before touchend, got: ' + JSON.stringify(firedBeforeEnd));
  assert(firedBeforeEnd.every((e) => e[0] > 0 && e[1] < 0),
    'mid-drag swipes keep the flick direction (right/up), got: ' + JSON.stringify(firedBeforeEnd));
  await send(ws, 'Input.dispatchTouchEvent', { type: 'touchEnd', touchPoints: [] });
  await sleep(800);
  const stillPlaying = await evalJs(ws, `document.getElementById('panel-title').hidden && document.getElementById('panel-pause').hidden && document.getElementById('panel-over').hidden`);
  assert(stillPlaying === true, 'touch swipe handled, game continues');

  // One held L-drag steers twice without lifting: right segment, then a
  // downward segment measured from the re-anchored point (not cumulative
  // from the touchstart, which would read as a rightward tie), and the
  // touchend adds no third swipe for the same drag.
  await evalJs(ws, `window.__mcSwipeLog.length = 0`);
  const box2 = await evalJs(ws, `(() => { const r = document.getElementById('game-canvas').getBoundingClientRect(); return [r.x + r.width / 2, r.y + r.height / 2]; })()`);
  await send(ws, 'Input.dispatchTouchEvent', { type: 'touchStart', touchPoints: [{ x: box2[0], y: box2[1], id: 1 }] });
  await send(ws, 'Input.dispatchTouchEvent', { type: 'touchMove', touchPoints: [{ x: box2[0] + 60, y: box2[1], id: 1 }] });
  await waitSwipes(1);
  await send(ws, 'Input.dispatchTouchEvent', { type: 'touchMove', touchPoints: [{ x: box2[0] + 60, y: box2[1] + 60, id: 1 }] });
  const heldDrag = await waitSwipes(2);
  console.log('swipes fired before touchend (held L-drag):', JSON.stringify(heldDrag));
  assert(heldDrag.length >= 2, 'held drag steers on both segments before touchend, got: ' + JSON.stringify(heldDrag));
  const rightSeg = heldDrag[heldDrag.length - 2] || [0, 0];
  const downSeg = heldDrag[heldDrag.length - 1] || [0, 0];
  assert(rightSeg[0] >= 24 && Math.abs(rightSeg[0]) >= Math.abs(rightSeg[1]),
    'first held-drag segment steers right, got: ' + JSON.stringify(rightSeg));
  assert(downSeg[1] >= 24 && Math.abs(downSeg[1]) > Math.abs(downSeg[0]),
    'second held-drag segment re-anchors and steers down, got: ' + JSON.stringify(downSeg));
  await send(ws, 'Input.dispatchTouchEvent', { type: 'touchEnd', touchPoints: [] });
  await sleep(300);
  const afterHeldEnd = await swipeLog();
  assert(afterHeldEnd.length === heldDrag.length,
    'touchend does not re-fire a drag that already steered, got: ' + JSON.stringify(afterHeldEnd));

  // Mobile viewport: board must be visible without scrolling.
  await send(ws, 'Emulation.setDeviceMetricsOverride', { width: 390, height: 844, deviceScaleFactor: 2, mobile: true });
  await sleep(1500);
  const mBox = await evalJs(ws, `(() => { const c = document.getElementById('game-canvas'); const r = c.getBoundingClientRect(); return [r.width, r.height, r.top]; })()`);
  console.log('mobile canvas css:', JSON.stringify(mBox));
  assert(mBox[0] > 200 && mBox[1] > 100 && mBox[2] >= -1, 'mobile canvas visible near top');
  const mobilePause = await evalJs(ws, `(() => {
    const p = document.getElementById('panel-pause');
    const b = document.getElementById('btn-pause');
    const pr = p.getBoundingClientRect(), br = b.getBoundingClientRect();
    const hit = document.elementFromPoint(br.x + br.width / 2, br.y + br.height / 2);
    return [b.hidden ? 0 : 1, p.hidden ? 0 : 1,
      br.x >= 0 && br.y >= 0 && br.x + br.width <= innerWidth && br.y + br.height <= innerHeight ? 1 : 0,
      (hit === b || b.contains(hit)) ? 1 : 0,
      pr.x >= 0 && pr.y >= 0 && pr.x + pr.width <= innerWidth && pr.y + pr.height <= innerHeight ? 1 : 0,
      pr.x, pr.y, pr.width, pr.height, innerWidth, innerHeight];
  })()`);
  console.log('mobile pause hit test:', JSON.stringify(mobilePause));
  assert(mobilePause[0] === 1, 'mobile pause control is visible during play');
  assert(mobilePause[2] === 1 && mobilePause[3] === 1, 'mobile pause control is inside the viewport and hit-testable');
  const pausePt = await evalJs(ws, `(() => { const r = document.getElementById('btn-pause').getBoundingClientRect(); return [r.x + r.width / 2, r.y + r.height / 2]; })()`);
  await send(ws, 'Input.dispatchMouseEvent', { type: 'mousePressed', x: pausePt[0], y: pausePt[1], button: 'left', clickCount: 1 });
  await send(ws, 'Input.dispatchMouseEvent', { type: 'mouseReleased', x: pausePt[0], y: pausePt[1], button: 'left', clickCount: 1 });
  await sleep(300);
  const mobilePaused = await evalJs(ws, `(() => {
    const p = document.getElementById('panel-pause');
    const r = p.getBoundingClientRect();
    return [p.hidden ? 0 : 1, r.x >= 0 && r.y >= 0 && r.x + r.width <= innerWidth && r.y + r.height <= innerHeight ? 1 : 0];
  })()`);
  assert(mobilePaused[0] === 1, 'real click opens the pause dialog on mobile');
  assert(mobilePaused[1] === 1, 'mobile pause dialog fits the viewport');
  const pauseA11y = await evalJs(ws, `(() => {
    const p = document.getElementById('panel-pause');
    const b = document.getElementById('btn-mute');
    const r = b.getBoundingClientRect();
    const hit = document.elementFromPoint(r.x + r.width / 2, r.y + r.height / 2);
    return [p.getAttribute('aria-modal'), b.hidden ? 0 : 1,
      r.top >= 0 && r.bottom <= innerHeight ? 1 : 0,
      (hit === b || b.contains(hit)) ? 1 : 0, b.textContent];
  })()`);
  console.log('pause a11y/header reach:', JSON.stringify(pauseA11y));
  assert(pauseA11y[0] === null, 'pause dialog does not claim aria-modal while header controls stay reachable');
  assert(pauseA11y[1] === 1 && pauseA11y[2] === 1 && pauseA11y[3] === 1,
    'header mute control stays visible and hit-testable while paused');
  await evalJs(ws, `document.getElementById('btn-mute').click()`);
  await sleep(150);
  const muteText = await evalJs(ws, `document.getElementById('btn-mute').textContent`);
  assert(muteText !== pauseA11y[4], 'header mute stays functional while paused');
  await evalJs(ws, `document.getElementById('btn-mute').click()`);
  const resumePt = await evalJs(ws, `(() => { const r = document.getElementById('btn-resume').getBoundingClientRect(); return [r.x + r.width / 2, r.y + r.height / 2]; })()`);
  await send(ws, 'Input.dispatchMouseEvent', { type: 'mousePressed', x: resumePt[0], y: resumePt[1], button: 'left', clickCount: 1 });
  await send(ws, 'Input.dispatchMouseEvent', { type: 'mouseReleased', x: resumePt[0], y: resumePt[1], button: 'left', clickCount: 1 });
  await sleep(300);
  assert((await evalJs(ws, `document.getElementById('panel-pause').hidden`)) === true, 'mobile Resume returns to play');
  await shot(ws, `${SHOT_DIR}/mc-e2e-mobile.png`);

  // Short landscape phones: the pause card keeps its heading and every
  // action inside both the card and the viewport, with Resume hit-testable.
  for (const [vw, vh] of [[480, 320], [320, 360], [568, 320]]) {
    await send(ws, 'Emulation.setDeviceMetricsOverride', { width: vw, height: vh, deviceScaleFactor: 2, mobile: true });
    await sleep(350);
    await evalJs(ws, `document.getElementById('btn-pause').click()`);
    await sleep(300);
    const landscapePause = await evalJs(ws, `(() => {
      const p = document.getElementById('panel-pause');
      const h = p.querySelector('h2');
      const b = document.getElementById('btn-resume');
      const r = p.getBoundingClientRect(), br = b.getBoundingClientRect();
      const hr = h.getBoundingClientRect();
      const hit = document.elementFromPoint(br.x + br.width / 2, br.y + br.height / 2);
      const hhit = document.elementFromPoint(hr.x + hr.width / 2, hr.y + hr.height / 2);
      const buttons = Array.from(p.querySelectorAll('.pause-actions button'));
      const buttonsFit = buttons.length > 0 && buttons.every((btn) => {
        const q = btn.getBoundingClientRect();
        return q.top >= r.top && q.bottom <= r.bottom &&
          q.left >= r.left && q.right <= r.right &&
          q.top >= 0 && q.left >= 0 && q.right <= innerWidth && q.bottom <= innerHeight;
      });
      return [p.hidden ? 0 : 1, br.top, br.bottom, r.top, r.bottom, innerHeight,
        br.top >= 0 && br.left >= 0 && br.right <= innerWidth && br.bottom <= innerHeight ? 1 : 0,
        (hit === b || b.contains(hit)) ? 1 : 0,
        (hhit === h || h.contains(hhit)) ? 1 : 0,
        buttonsFit ? 1 : 0, innerWidth];
    })()`);
    console.log(`short landscape pause ${vw}x${vh}:`, JSON.stringify(landscapePause));
    assert(landscapePause[0] === 1, `pause dialog opens at ${vw}x${vh}`);
    assert(landscapePause[6] === 1,
      `pause Resume is fully inside ${vw}x${vh} (${landscapePause[1]}..${landscapePause[2]} in card ${landscapePause[3]}..${landscapePause[4]} of ${landscapePause[5]})`);
    assert(landscapePause[7] === 1, `pause Resume is hit-testable at ${vw}x${vh}`);
    assert(landscapePause[8] === 1, `pause heading itself is hit-testable at ${vw}x${vh}`);
    assert(landscapePause[9] === 1, `every pause action is inside the card and ${vw}x${vh}`);
    await evalJs(ws, `document.getElementById('btn-resume').click()`);
    await sleep(300);
    assert((await evalJs(ws, `document.getElementById('panel-pause').hidden`)) === true,
      `pause Resume returns to play at ${vw}x${vh}`);
  }

  // Short landscape play surface: the whole board and the HUD score must
  // sit inside the viewport beside each other (compressed one-row
  // header, board height capped below it), with the direction pad
  // hidden but swipe steering still firing on the board. Forcing the
  // pad on still shows it (the toggle is a real control, not a stub).
  for (const [vw, vh] of [[568, 320], [480, 320], [844, 390]]) {
    await send(ws, 'Emulation.setDeviceMetricsOverride', { width: vw, height: vh, deviceScaleFactor: 2, mobile: vw < 700 });
    await sleep(400);
    await evalJs(ws, `window.scrollTo(0, 0)`);
    await sleep(150);
    const surf = await evalJs(ws, `(() => {
      const c = document.getElementById('game-canvas').getBoundingClientRect();
      const h = document.getElementById('hud').getBoundingClientRect();
      const s = document.getElementById('hud-score').getBoundingClientRect();
      const hdr = document.querySelector('header').getBoundingClientRect();
      const hit = document.elementFromPoint(s.x + s.width / 2, s.y + s.height / 2);
      return [c.top, c.bottom, c.left, c.right, h.top, h.bottom, s.top, s.bottom,
        innerWidth, innerHeight, hdr.height,
        (hit === document.getElementById('hud-score')) ? 1 : 0,
        getComputedStyle(document.getElementById('dpad')).display,
        document.getElementById('panel-pause').hidden ? 1 : 0,
        document.getElementById('panel-title').hidden ? 1 : 0].map((v) => typeof v === 'number' ? Math.round(v * 10) / 10 : v);
    })()`);
    console.log(`short landscape surface ${vw}x${vh}:`, JSON.stringify(surf));
    assert(surf[13] === 1 && surf[14] === 1, `game is playing at ${vw}x${vh}`);
    assert(surf[0] >= 0 && surf[1] <= surf[9] && surf[2] >= 0 && surf[3] <= surf[8],
      `whole board is inside ${vw}x${vh} without scrolling (board ${surf[0]}..${surf[1]} of ${surf[9]})`);
    assert(surf[4] >= 0 && surf[5] <= surf[9] && surf[6] >= 0 && surf[7] <= surf[9] && surf[11] === 1,
      `HUD score is inside ${vw}x${vh} and hit-testable (score ${surf[6]}..${surf[7]} of ${surf[9]})`);
    assert(surf[10] <= 72, `header compresses to one row at ${vw}x${vh} (${surf[10]}px)`);
    assert(surf[12] === 'none', `direction pad stays hidden in short landscape at ${vw}x${vh} (swipe steers)`);
    await evalJs(ws, `window.__mcSwipeLog.length = 0`);
    const lbox = await evalJs(ws, `(() => { const r = document.getElementById('game-canvas').getBoundingClientRect(); return [r.x + r.width / 2, r.y + r.height / 2]; })()`);
    await send(ws, 'Input.dispatchTouchEvent', { type: 'touchStart', touchPoints: [{ x: lbox[0], y: lbox[1], id: 1 }] });
    await send(ws, 'Input.dispatchTouchEvent', { type: 'touchMove', touchPoints: [{ x: lbox[0] + 60, y: lbox[1], id: 1 }] });
    const lswipes = await waitSwipes(1);
    await send(ws, 'Input.dispatchTouchEvent', { type: 'touchEnd', touchPoints: [] });
    await sleep(200);
    assert(lswipes.length >= 1 && lswipes[0][0] > 0 && Math.abs(lswipes[0][0]) >= Math.abs(lswipes[0][1]),
      `swipe steering fires on the board in short landscape at ${vw}x${vh}, got: ` + JSON.stringify(lswipes));
    const padShown = await evalJs(ws, `(() => {
      document.body.classList.add('pad-force');
      const d = getComputedStyle(document.getElementById('dpad')).display;
      document.body.classList.remove('pad-force');
      return d;
    })()`);
    assert(padShown === 'grid', `forcing the touch pad still shows it at ${vw}x${vh}, got: ${padShown}`);
  }
  await send(ws, 'Emulation.setDeviceMetricsOverride', { width: 390, height: 844, deviceScaleFactor: 2, mobile: true });
  await sleep(300);

  // Stacked narrow play surface: the full HUD sits below the board and
  // falls below the fold on short phones (its score was clipped at
  // 320x568 and fully off-screen at 320x480, and its pickups count and
  // completion bar with it), so the compact score strip above the
  // board must be fully inside the viewport there, carry the same
  // score/wicks/level values as the full HUD, keep its fixed-height
  // groove row laid out (pickups fill mirroring the full HUD bar,
  // fright tint and fill agreeing), sit directly above the board, and
  // leave the board wholly visible wherever the size budget allows
  // (320x480 already used the scroll fallback before the strip
  // existed, so only its floor is checked).
  // Desktop and short landscape keep the strip hidden: there the full
  // HUD is beside the board or already fits below it.
  let miniStripH = null;
  for (const [vw, vh, boardFits] of [[390, 844, 1], [375, 667, 1], [320, 568, 1], [320, 480, 0]]) {
    await send(ws, 'Emulation.setDeviceMetricsOverride', { width: vw, height: vh, deviceScaleFactor: 2, mobile: true });
    await sleep(400);
    await evalJs(ws, `window.scrollTo(0, 0)`);
    await sleep(150);
    const mini = await evalJs(ws, `(() => {
      const mEl = document.getElementById('mini-hud');
      const m = mEl.getBoundingClientRect();
      const c = document.getElementById('game-canvas').getBoundingClientRect();
      const s = document.getElementById('mini-score').getBoundingClientRect();
      const hit = document.elementFromPoint(s.x + s.width / 2, s.y + s.height / 2);
      const t = (id) => document.getElementById(id).textContent;
      const bar = document.getElementById('mini-fright-bar').getBoundingClientRect();
      return [getComputedStyle(mEl).display,
        m.top, m.bottom, m.left, m.right, c.top, c.bottom,
        innerWidth, innerHeight, c.height,
        t('mini-score'), t('hud-score'), t('mini-wicks'), t('hud-wicks'),
        t('mini-level'), t('hud-level'), hit ? hit.id : '',
        m.height, bar.height,
        mEl.classList.contains('fright') ? 1 : 0,
        parseFloat(document.getElementById('mini-fright-fill').style.width) || 0,
        mEl.scrollWidth, mEl.clientWidth,
        document.getElementById('mini-dots-bar').getBoundingClientRect().height,
        parseFloat(document.getElementById('mini-dots-fill').style.width) || 0,
        parseFloat(document.getElementById('hud-dots-fill').style.width) || 0,
        document.getElementById('mini-dots-bar').getBoundingClientRect().width,
        bar.width,
        document.getElementById('mini-dots-bar').getBoundingClientRect().left,
        bar.left];
    })()`);
    console.log(`stacked mini strip ${vw}x${vh}:`, JSON.stringify(mini));
    assert(mini[0] === 'flex', `score strip shows on the stacked layout at ${vw}x${vh}, got: ${mini[0]}`);
    assert(mini[1] >= 0 && mini[2] <= mini[8] && mini[3] >= 0 && mini[4] <= mini[7],
      `score strip is fully inside ${vw}x${vh} without scrolling (strip ${mini[1]}..${mini[2]} of ${mini[8]})`);
    assert(mini[10] === mini[11] && mini[12] === mini[13] && mini[14] === mini[15],
      `score strip mirrors the full HUD values at ${vw}x${vh} (score ${mini[10]}/${mini[11]}, wicks ${mini[12]}/${mini[13]}, level ${mini[14]}/${mini[15]})`);
    assert(mini[16] === 'mini-score', `score strip score is hit-testable at ${vw}x${vh}, got: ${mini[16]}`);
    assert(mini[2] <= mini[5] + 1, `score strip sits directly above the board at ${vw}x${vh} (strip bottom ${mini[2]}, board top ${mini[5]})`);
    if (boardFits) {
      assert(mini[6] <= mini[8],
        `whole board stays inside ${vw}x${vh} below the strip (board ${mini[5]}..${mini[6]} of ${mini[8]})`);
    }
    assert(mini[9] >= 240, `board does not shrink below the readability floor at ${vw}x${vh} (height ${mini[9]})`);
    assert(Math.abs(mini[18] - 5) < 0.6,
      `fright groove track is laid out at ${vw}x${vh} (height ${mini[18]})`);
    if (miniStripH === null) miniStripH = mini[17];
    assert(Math.abs(mini[17] - miniStripH) < 1,
      `score strip height is constant across stacked sizes at ${vw}x${vh} (${mini[17]} vs ${miniStripH})`);
    assert(mini[21] <= mini[22] + 1,
      `score strip content fits without clipping at ${vw}x${vh} (scrollWidth ${mini[21]}, clientWidth ${mini[22]})`);
    assert((mini[19] === 1) === (mini[20] > 0),
      `score strip fright tint and fill agree at ${vw}x${vh} (tint ${mini[19]}, fill ${mini[20]})`);
    assert(Math.abs(mini[23] - 5) < 0.6,
      `pickups groove track is laid out beside the fright groove at ${vw}x${vh} (height ${mini[23]})`);
    assert(Math.abs(mini[24] - mini[25]) < 0.1,
      `pickups groove fill mirrors the full HUD completion bar at ${vw}x${vh} (strip ${mini[24]}%, HUD ${mini[25]}%)`);
    assert(mini[26] > 40 && mini[27] > 40 && mini[28] < mini[29],
      `both groove tracks have real width, pickups left of fright, at ${vw}x${vh} (pickups ${mini[26]}px at x${mini[28]}, fright ${mini[27]}px at x${mini[29]})`);
  }
  // Worst-case digits at the narrowest stacked size: a 6-digit score and
  // a 2-digit level beside the always-present fright groove must still
  // fit inside the viewport with the strip height (and therefore the
  // board size the reserve produces) unchanged. The 4 Hz HUD tick
  // restores the real values within a few frames.
  await send(ws, 'Emulation.setDeviceMetricsOverride', { width: 320, height: 568, deviceScaleFactor: 2, mobile: true });
  await sleep(400);
  await evalJs(ws, `window.scrollTo(0, 0)`);
  await sleep(150);
  const worstBase = await evalJs(ws, `(() => {
    const c = document.getElementById('game-canvas').getBoundingClientRect();
    const m = document.getElementById('mini-hud').getBoundingClientRect();
    return [c.height, m.height];
  })()`);
  const worst = await evalJs(ws, `(() => {
    document.getElementById('mini-score').textContent = '123456';
    document.getElementById('mini-wicks').textContent = '3';
    document.getElementById('mini-level').textContent = '12';
    const mEl = document.getElementById('mini-hud');
    const m = mEl.getBoundingClientRect();
    return [mEl.scrollWidth <= mEl.clientWidth + 1 ? 1 : 0,
      m.right <= innerWidth ? 1 : 0, m.height, m.right,
      document.getElementById('mini-dots-bar').getBoundingClientRect().height];
  })()`);
  console.log(`worst-case strip 320x568: fits=${worst[0]} inside=${worst[1]} height=${worst[2]} right=${worst[3]}`);
  assert(worst[0] === 1 && worst[1] === 1,
    `worst-case digits (Score 123456, Level 12) fit the 320px strip without clipping (right edge ${worst[3]})`);
  assert(Math.abs(worst[2] - worstBase[1]) < 1,
    `worst-case digits do not change the strip height (${worstBase[1]} -> ${worst[2]})`);
  assert(Math.abs(worst[4] - 5) < 0.6,
    `pickups groove track stays laid out at worst-case digits (height ${worst[4]})`);
  // Relish ring at the same worst case: the ring is an inset shadow,
  // so it must paint in the badge teal (and beside the fright tint)
  // without moving the strip height or clipping the score line. The
  // engine-driven class toggle itself is proven by the ripe-relish
  // drive above; this pins the CSS at 320 px worst-case digits in one
  // synchronous turn, before the 4 Hz HUD tick can overwrite it. The
  // countdown drain is pinned beside it: relish-count paints the right
  // groove fill teal at the same height, and with the fright tint also
  // on, the fright fill colour wins the tie (dark on accent) because
  // its rule is later at equal specificity.
  const worstRing = await evalJs(ws, `(() => {
    document.getElementById('mini-score').textContent = '123456';
    document.getElementById('mini-wicks').textContent = '3';
    document.getElementById('mini-level').textContent = '12';
    const mEl = document.getElementById('mini-hud');
    const fillEl = document.getElementById('mini-fright-fill');
    const before = mEl.getBoundingClientRect().height;
    mEl.classList.add('relish');
    const m = mEl.getBoundingClientRect();
    const ring = getComputedStyle(mEl).boxShadow;
    const fits = mEl.scrollWidth <= mEl.clientWidth + 1 ? 1 : 0;
    mEl.classList.add('relish-count');
    const countBg = getComputedStyle(fillEl).backgroundColor;
    const countH = mEl.getBoundingClientRect().height;
    mEl.classList.add('fright');
    const both = [getComputedStyle(mEl).backgroundColor, getComputedStyle(mEl).boxShadow,
      mEl.getBoundingClientRect().height];
    const bothFillBg = getComputedStyle(fillEl).backgroundColor;
    mEl.classList.remove('fright');
    mEl.classList.remove('relish-count');
    mEl.classList.add('mode-clock');
    const clockBg = getComputedStyle(fillEl).backgroundColor;
    const clockH = mEl.getBoundingClientRect().height;
    mEl.classList.add('fright');
    const clockFrightBg = getComputedStyle(fillEl).backgroundColor;
    mEl.classList.remove('mode-clock');
    mEl.classList.remove('relish');
    mEl.classList.remove('relish-count');
    mEl.classList.remove('fright');
    return [fits, Math.abs(m.height - before) < 1 ? 1 : 0, ring, both,
      Math.abs(both[2] - before) < 1 ? 1 : 0, countBg,
      Math.abs(countH - before) < 1 ? 1 : 0, bothFillBg, clockBg, clockFrightBg,
      Math.abs(clockH - before) < 1 ? 1 : 0];
  })()`);
  console.log(`worst-case relish ring 320x568: fits=${worstRing[0]} sameH=${worstRing[1]} ring=${worstRing[2]} both=${JSON.stringify(worstRing[3])} countBg=${worstRing[5]} bothFillBg=${worstRing[7]}`);
  assert(worstRing[0] === 1 && worstRing[1] === 1 && /79, 209, 197/.test(worstRing[2]),
    `teal relish ring fits worst-case digits without resizing the strip (ring ${worstRing[2]})`);
  assert(/255, 197, 61/.test(worstRing[3][0]) && /79, 209, 197/.test(worstRing[3][1]) && worstRing[4] === 1,
    `relish ring shows beside the fright tint without resizing (bg ${worstRing[3][0]}, ring ${worstRing[3][1]})`);
  assert(/79, 209, 197/.test(worstRing[5]) && worstRing[6] === 1,
    `countdown drain paints the right groove teal at worst-case digits without resizing (bg ${worstRing[5]})`);
  assert(/17, 17, 17/.test(worstRing[7]),
    `fright fill colour wins over the countdown teal while a turn runs (bg ${worstRing[7]})`);
  assert(/242, 234, 216/.test(worstRing[8]) && worstRing[10] === 1,
    `mode-clock fill paints in ink at worst-case digits without resizing (bg ${worstRing[8]})`);
  assert(/17, 17, 17/.test(worstRing[9]),
    `fright fill colour wins over the mode-clock ink while a turn runs (bg ${worstRing[9]})`);
  await sleep(800);
  const worstSettled = await evalJs(ws, `(() => {
    const c = document.getElementById('game-canvas').getBoundingClientRect();
    const m = document.getElementById('mini-hud').getBoundingClientRect();
    const t = (id) => document.getElementById(id).textContent;
    return [c.height, m.height, t('mini-score') === t('hud-score') && t('mini-level') === t('hud-level') ? 1 : 0,
      Math.abs((parseFloat(document.getElementById('mini-dots-fill').style.width) || 0) -
        (parseFloat(document.getElementById('hud-dots-fill').style.width) || 0)) < 0.1 ? 1 : 0];
  })()`);
  assert(Math.abs(worstSettled[0] - worstBase[0]) < 1 && Math.abs(worstSettled[1] - worstBase[1]) < 1 && worstSettled[2] === 1 && worstSettled[3] === 1,
    `board size is unchanged after worst-case digits settle (canvas ${worstBase[0]} -> ${worstSettled[0]}, values restored ${worstSettled[2]}, pickups groove mirroring ${worstSettled[3]})`);
  for (const [vw, vh] of [[1440, 900], [568, 320]]) {
    await send(ws, 'Emulation.setDeviceMetricsOverride', { width: vw, height: vh, deviceScaleFactor: 2, mobile: vw < 700 });
    await sleep(400);
    const hidden = await evalJs(ws, `(() => {
      const s = document.getElementById('hud-score').getBoundingClientRect();
      return [getComputedStyle(document.getElementById('mini-hud')).display,
        s.top >= 0 && s.bottom <= innerHeight ? 1 : 0];
    })()`);
    assert(hidden[0] === 'none' && hidden[1] === 1,
      `score strip stays hidden and the full HUD score is visible at ${vw}x${vh} (display ${hidden[0]})`);
  }
  // Counted badge at the narrowest landscape HUD (176 px wide): the
  // worst-tier counted form must stay one line inside the HUD and
  // keep the HUD inside the 320 px viewport (the scoped shrink rule
  // in index.html; measured synchronously, then restored).
  await send(ws, 'Emulation.setDeviceMetricsOverride', { width: 480, height: 320, deviceScaleFactor: 2, mobile: true });
  await sleep(400);
  const countedBadge = await evalJs(ws, `(() => {
    window.scrollTo(0, 0);
    const badge = document.getElementById('hud-relish');
    const hud = document.getElementById('hud');
    const was = badge.hidden;
    badge.hidden = false;
    badge.textContent = 'RELISH +5000 9.5s';
    const br = badge.getBoundingClientRect();
    const hr = hud.getBoundingClientRect();
    const out = [br.height, br.right - hr.right, hr.bottom, innerHeight, br.width, hr.width];
    badge.hidden = was;
    return out;
  })()`);
  console.log(`counted relish badge 480x320: badge ${countedBadge[4]}x${countedBadge[0]} (right rel HUD ${countedBadge[1]}), HUD bottom ${countedBadge[2]} of ${countedBadge[3]}`);
  assert(countedBadge[0] < 30 && countedBadge[1] <= 0 && countedBadge[2] <= countedBadge[3],
    `counted relish badge stays one line inside the narrow landscape HUD (height ${countedBadge[0]}, right rel HUD ${countedBadge[1]}, HUD bottom ${countedBadge[2]} of ${countedBadge[3]})`);
  await send(ws, 'Emulation.setDeviceMetricsOverride', { width: 390, height: 844, deviceScaleFactor: 2, mobile: true });
  await sleep(300);

  // Scores panel: seed one persisted row, reload so the boot import path
  // (mc_scores_push) restores it, open Scores, assert the row renders via
  // the mc_score_get_* getters (the short-name bug rendered empty tables).
  await evalJs(ws, `localStorage.setItem('maze-chase-scores', JSON.stringify([{name:'Kessa',score:900,level:3}]))`);
  await send(ws, 'Page.navigate', { url: PAGE });
  await sleep(2500);
  const boot2 = await evalJs(ws, `document.getElementById('boot-status').textContent`);
  assert(boot2 === 'Ready.', 'engine reboots after scores seed, got: ' + boot2);
  await evalJs(ws, `document.getElementById('btn-title-scores').click()`);
  await sleep(400);
  const scoresVisible = await evalJs(ws, `!document.getElementById('panel-scores').hidden`);
  assert(scoresVisible === true, 'scores panel opens');
  const scoresText = await evalJs(ws, `document.getElementById('scores-body').textContent`);
  console.log('scores rows:', JSON.stringify(scoresText));
  assert(scoresText.includes('Kessa') && scoresText.includes('900'),
    'persisted row renders (name plus score), got: ' + scoresText);
  await evalJs(ws, `document.getElementById('btn-scores-clear').click()`);
  await sleep(300);
  const clearedText = await evalJs(ws, `document.getElementById('scores-body').textContent`);
  assert(clearedText.includes('No scores yet'), 'clear empties the table in-page');

  // Settings theme panel: the label is read from Rust (single source of
  // truth), the cycle button repaints the title board, and the choice
  // persists through the settings blob and a reload. The baseline is
  // normalized first because a prior run may have left a stored theme.
  await send(ws, 'Page.navigate', { url: PAGE });
  await sleep(2500);
  await evalJs(ws, `document.getElementById('btn-title-settings').click()`);
  await sleep(400);
  const themeLabel = () => evalJs(ws, `document.getElementById('theme-label').textContent`);
  const canvasHashJs = `(() => { const d = document.getElementById('game-canvas').toDataURL(); let h = 0; for (let i = 0; i < d.length; i++) h = (h * 31 + d.charCodeAt(i)) | 0; return h; })()`;
  const canvasHash = () => evalJs(ws, canvasHashJs);
  // The HUD label refreshes on a 250 ms timer while the board repaints on
  // the requestAnimationFrame loop, so a settled label can still precede
  // the frame it describes (headless Chrome can lag by a tick). Sample on
  // animation frames and wait for the requested render instead of reading
  // the previous frame, with a wall-clock bound so a stalled page fails.
  const waitForCanvas = (predicate, label, budgetMs = 1500) => evalJs(ws, `new Promise((resolve, reject) => {
    const hash = () => (${canvasHashJs});
    const deadline = performance.now() + ${budgetMs};
    const timer = setTimeout(() => reject(new Error('canvas did not settle: ${label}')), ${budgetMs} + 500);
    const tick = () => {
      const h = hash();
      if (${predicate}) { clearTimeout(timer); resolve(h); return; }
      if (performance.now() >= deadline) { clearTimeout(timer); reject(new Error('canvas did not settle: ${label}')); return; }
      requestAnimationFrame(tick);
    };
    requestAnimationFrame(tick);
  })`);
  let label = await themeLabel();
  for (let i = 0; i < 3 && !String(label).startsWith('Dusk Pond'); i++) {
    await evalJs(ws, `document.getElementById('btn-theme').click()`);
    await sleep(300);
    label = await themeLabel();
  }
  assert(label === 'Dusk Pond (1/3)', 'theme label starts on the canonical Dusk Pond row, got: ' + label);
  const duskHash = await canvasHash();
  await evalJs(ws, `document.getElementById('btn-theme').click()`);
  await sleep(400);
  assert((await themeLabel()) === 'Morning Shallows (2/3)', 'theme cycle advances to Morning Shallows');
  await evalJs(ws, `document.getElementById('btn-theme').click()`);
  await sleep(400);
  assert((await themeLabel()) === 'Moonwake (3/3)', 'theme cycle advances to Moonwake');
  const moonHash = await canvasHash();
  assert(moonHash !== duskHash, 'a theme change repaints the board canvas');
  const themeBlob = await evalJs(ws, `localStorage.getItem('maze-chase-settings')`);
  const themeText = themeBlob ? Buffer.from(themeBlob, 'base64').toString('utf8') : '';
  assert(/^theme = moonwake$/m.test(themeText), 'stored settings blob carries the canonical theme id, got: ' + JSON.stringify(themeText.split('\n').filter((l) => l.startsWith('theme'))));
  await send(ws, 'Page.navigate', { url: PAGE });
  await sleep(2500);
  await evalJs(ws, `document.getElementById('btn-title-settings').click()`);
  await sleep(400);
  assert((await themeLabel()) === 'Moonwake (3/3)', 'theme choice persists across a reload');
  // Leave the shipped default for any later pass. The label settles before
  // the board repaint, so wait for the observed Dusk frame: the
  // high-contrast baseline must be a frame that was actually painted, never
  // a fixed-sleep sample of the previous theme.
  const beforeResetHash = await canvasHash();
  await evalJs(ws, `document.getElementById('btn-theme').click()`);
  const defaultLabel = await waitForValue(
    ws, `document.getElementById('theme-label').textContent`,
    (v) => v === 'Dusk Pond (1/3)', 'theme returns to the default row');
  assert(defaultLabel === 'Dusk Pond (1/3)', 'theme returns to the default row');
  const duskResetHash = await waitForCanvas(
    `h !== (${beforeResetHash})`, 'the theme reset repaints the board to Dusk');

  // Accessibility settings: both checkboxes exist, reachable, persist in
  // the Rust settings blob, and restore checked across a reload.
  assert((await evalJs(ws, `document.querySelectorAll('#chk-motion, #chk-contrast').length`)) === 2,
    'reduced-motion and high-contrast checkboxes exist');
  await evalJs(ws, `(() => {
    const m = document.getElementById('chk-motion');
    const c = document.getElementById('chk-contrast');
    m.checked = true; m.dispatchEvent(new Event('change', { bubbles: true }));
    c.checked = true; c.dispatchEvent(new Event('change', { bubbles: true }));
  })()`);
  const hcLabel = await waitForValue(
    ws, `document.getElementById('theme-label').textContent`,
    (v) => v === 'Moonwake (high contrast)', 'high contrast label settles');
  assert(hcLabel === 'Moonwake (high contrast)',
    'high contrast labels the effective Moonwake theme');
  const hcHash = await waitForCanvas(
    `h !== (${duskResetHash})`, 'high contrast repaints the board to Moonwake');
  await evalJs(ws, `(() => {
    const c = document.getElementById('chk-contrast');
    c.checked = false; c.dispatchEvent(new Event('change', { bubbles: true }));
  })()`);
  const hcOffLabel = await waitForValue(
    ws, `document.getElementById('theme-label').textContent`,
    (v) => v === 'Dusk Pond (1/3)', 'clearing high contrast restores the stored theme');
  assert(hcOffLabel === 'Dusk Pond (1/3)',
    'clearing high contrast restores the stored Dusk Pond theme');
  const duskMotionHash = await waitForCanvas(
    `h !== (${hcHash})`, 'clearing high contrast repaints the board');
  assert(hcHash !== duskMotionHash,
    'high contrast really repaints the canvas to the Moonwake theme');
  await evalJs(ws, `document.getElementById('btn-theme').click()`);
  await sleep(300);
  await evalJs(ws, `document.getElementById('btn-theme').click()`);
  const moonLabel = await waitForValue(
    ws, `document.getElementById('theme-label').textContent`,
    (v) => v === 'Moonwake (3/3)', 'manual cycle reaches Moonwake');
  assert(moonLabel === 'Moonwake (3/3)',
    'the manual cycle reaches Moonwake with reduced motion still on');
  const moonMotionHash = await waitForCanvas(
    `h === (${hcHash})`, 'the manual Moonwake cycle repaints the board');
  assert(hcHash === moonMotionHash,
    'high contrast renders the effective Moonwake theme, not just a label');
  await evalJs(ws, `document.getElementById('btn-theme').click()`);
  await sleep(300);
  await evalJs(ws, `(() => {
    const c = document.getElementById('chk-contrast');
    c.checked = true; c.dispatchEvent(new Event('change', { bubbles: true }));
  })()`);
  await sleep(400);
  const a11yBlob = await evalJs(ws, `localStorage.getItem('maze-chase-settings')`);
  const a11yText = a11yBlob ? Buffer.from(a11yBlob, 'base64').toString('utf8') : '';
  assert(/^reduced_motion = true$/m.test(a11yText), 'reduced_motion persists in the settings blob, got: ' + JSON.stringify(a11yText.split('\n').filter((l) => l.startsWith('reduced_motion'))));
  assert(/^high_contrast = true$/m.test(a11yText), 'high_contrast persists in the settings blob');
  await send(ws, 'Page.navigate', { url: PAGE });
  await sleep(2500);
  await evalJs(ws, `document.getElementById('btn-title-settings').click()`);
  await sleep(400);
  assert((await evalJs(ws, `document.getElementById('chk-motion').checked`)) === true, 'reduced-motion restores checked');
  assert((await evalJs(ws, `document.getElementById('chk-contrast').checked`)) === true, 'high-contrast restores checked');
  await evalJs(ws, `(() => {
    const m = document.getElementById('chk-motion');
    const c = document.getElementById('chk-contrast');
    m.checked = false; m.dispatchEvent(new Event('change', { bubbles: true }));
    c.checked = false; c.dispatchEvent(new Event('change', { bubbles: true }));
  })()`);
  const restoredLabel = await waitForValue(
    ws, `document.getElementById('theme-label').textContent`,
    (v) => v === 'Dusk Pond (1/3)', 'clearing high contrast restores the stored label');
  assert(restoredLabel === 'Dusk Pond (1/3)',
    'clearing high contrast restores the stored theme label');

  // Every screen panel is a viewport overlay with a pinned action row:
  // Help, Scores, and Settings must open fully on-screen with their primary
  // control hit-testable at both the mobile and desktop viewports. Game over
  // is measured synchronously (the render loop would hide a non-current
  // screen) so its footer geometry is covered without faking a run.
  async function panelGeometry(id, primaryId) {
    return evalJs(ws, `(() => {
      const p = document.getElementById(${JSON.stringify(id)});
      const a = p.querySelector('.panel-actions');
      const b = document.getElementById(${JSON.stringify(primaryId)});
      const r = p.getBoundingClientRect(), ar = a ? a.getBoundingClientRect() : r;
      const br = b.getBoundingClientRect();
      const hb = document.querySelector('header').getBoundingClientRect();
      const hit = document.elementFromPoint(br.x + br.width / 2, br.y + br.height / 2);
      return [r.top, r.bottom, ar.bottom, br.bottom, innerHeight, innerWidth,
        r.left, r.right, br.top, br.left, br.right,
        (hit === b || b.contains(hit)) ? 1 : 0,
        r.top >= 0 && r.left >= 0 && r.right <= innerWidth && r.bottom <= innerHeight ? 1 : 0,
        ar.bottom <= innerHeight ? 1 : 0,
        !!p.querySelector('.panel-scroll') ? 1 : 0, hb.bottom];
    })()`);
  }
  for (const [vw, vh] of [[1920, 1080], [1440, 900], [390, 844]]) {
    await send(ws, 'Emulation.setDeviceMetricsOverride', { width: vw, height: vh, deviceScaleFactor: 2, mobile: vw < 700 });
    await sleep(400);
    for (const [btn, panel, primary, label] of [
      ['btn-title-help', 'panel-help', 'btn-help-back', 'Help'],
      ['btn-title-scores', 'panel-scores', 'btn-scores-back', 'Scores'],
      ['btn-title-settings', 'panel-settings', 'btn-settings-back', 'Settings'],
    ]) {
      await evalJs(ws, `window.__mazeExports.mc_press(1)`);
      await sleep(150);
      await evalJs(ws, `document.getElementById(${JSON.stringify(btn)}).click()`);
      await sleep(250);
      const g = await panelGeometry(panel, primary);
      console.log(`${label} panel ${vw}x${vh}:`, JSON.stringify(g));
      assert(g[12] === 1, `${label} panel is fully inside ${vw}x${vh} (${g[0]}..${g[1]} of ${g[4]})`);
      assert(g[13] === 1 && g[3] <= g[4], `${label} action row is pinned on-screen at ${vw}x${vh}`);
      assert(g[11] === 1, `${label} primary action is hit-testable at ${vw}x${vh}`);
      assert(g[14] === 1, `${label} body is a scroll region at ${vw}x${vh}`);
      assert(g[0] >= g[15] + 8, `${label} panel clears the sticky header at ${vw}x${vh} (header ${g[15]}, panel ${g[0]})`);
    }
    // The three mixer rows stay one line each with a visible label, a
    // slider, and the live percent, in that order, at desktop and phone
    // widths. Settings is the last panel opened above.
    const mixRows = await evalJs(ws, `(() => Array.from(
      document.querySelectorAll('#panel-settings .mix-row')
    ).map((row) => {
      const label = row.querySelector('label');
      const range = row.querySelector('input[type="range"]');
      const out = row.querySelector('output');
      if (!label || !range || !out) return [0];
      const lr = label.getBoundingClientRect(), rr = range.getBoundingClientRect();
      const or = out.getBoundingClientRect(), rowRect = row.getBoundingClientRect();
      const mid = (r) => (r.top + r.bottom) / 2;
      const hit = document.elementFromPoint(rr.x + rr.width / 2, rr.y + rr.height / 2);
      const shown = getComputedStyle(label).display !== 'none' && getComputedStyle(out).display !== 'none';
      return [
        1, shown ? 1 : 0,
        Math.abs(mid(lr) - mid(rr)) < 3 && Math.abs(mid(rr) - mid(or)) < 3 ? 1 : 0,
        lr.right <= rr.left + 1 && rr.right <= or.left + 1 ? 1 : 0,
        rr.width > 60 ? 1 : 0,
        lr.left >= rowRect.left - 1 && or.right <= rowRect.right + 1 ? 1 : 0,
        (hit === range || range.contains(hit)) ? 1 : 0,
        label.textContent.trim(), out.textContent.trim(), range.value
      ];
    }))()`);
    console.log(`Mixer rows ${vw}x${vh}:`, JSON.stringify(mixRows));
    assert(mixRows.length === 3, `three mixer rows exist at ${vw}x${vh}, got ${mixRows.length}`);
    assert(mixRows.every((m) => m[0] === 1 && m[1] === 1 && m[2] === 1 && m[3] === 1
      && m[4] === 1 && m[5] === 1 && m[6] === 1 && m[7] && m[8] === m[9] + '%'),
    `mixer rows keep label, slider, and live percent on one line at ${vw}x${vh}, got: ${JSON.stringify(mixRows)}`);
    // Game over: the rAF loop would immediately re-hide it, so flip the
    // attribute, measure, and restore in one synchronous evaluation.
    const over = await evalJs(ws, `(() => {
      const p = document.getElementById('panel-over');
      const was = p.hidden;
      p.hidden = false;
      const a = p.querySelector('.panel-actions');
      const b = document.getElementById('btn-over-restart');
      const r = p.getBoundingClientRect(), ar = a.getBoundingClientRect(), br = b.getBoundingClientRect();
      const hb = document.querySelector('header').getBoundingClientRect();
      const hit = document.elementFromPoint(br.x + br.width / 2, br.y + br.height / 2);
      p.hidden = was;
      return [r.top, r.bottom, ar.bottom, br.bottom, innerHeight, innerWidth,
        r.left, r.right, (hit === b || b.contains(hit)) ? 1 : 0,
        r.top >= 0 && r.left >= 0 && r.right <= innerWidth && r.bottom <= innerHeight ? 1 : 0,
        ar.bottom <= innerHeight ? 1 : 0, !!p.querySelector('.panel-scroll') ? 1 : 0, hb.bottom];
    })()`);
    console.log(`Game over panel ${vw}x${vh}:`, JSON.stringify(over));
    assert(over[9] === 1, `Game over panel is fully inside ${vw}x${vh} (${over[0]}..${over[1]} of ${over[4]})`);
    assert(over[10] === 1 && over[3] <= over[4], `Game over action row is pinned on-screen at ${vw}x${vh}`);
    assert(over[8] === 1, `Game over primary action is hit-testable at ${vw}x${vh}`);
    assert(over[11] === 1, `Game over body is a scroll region at ${vw}x${vh}`);
    assert(over[0] >= over[12] + 8, `Game over panel clears the sticky header at ${vw}x${vh} (header ${over[12]}, panel ${over[0]})`);
  }
  await send(ws, 'Emulation.setDeviceMetricsOverride', { width: 390, height: 844, deviceScaleFactor: 2, mobile: true });
  await sleep(400);
  const mobileHud = await evalJs(ws, `(() => {
    const h = document.getElementById('hud');
    const d = document.getElementById('hud-dots-bar');
    const f = document.getElementById('hud-fps');
    const dl = h.querySelector('dl');
    const meter = document.getElementById('fright-meter');
    const relish = document.getElementById('hud-relish');
    const segs = document.getElementById('fright-segs');
    const wasMeter = meter.hidden, wasRelish = relish.hidden, segsHtml = segs.innerHTML;
    meter.hidden = false;
    relish.hidden = false;
    if (!segs.children.length) {
      segs.innerHTML = Array.from({ length: 30 }, () => '<span class="on"></span>').join('');
    }
    const r = h.getBoundingClientRect(), dr = d.getBoundingClientRect();
    const tracks = getComputedStyle(dl).gridTemplateColumns.split(' ').filter(Boolean).length;
    meter.hidden = wasMeter;
    relish.hidden = wasRelish;
    segs.innerHTML = segsHtml;
    return [r.top, r.bottom, innerHeight, dr.width, f.hidden ? 0 : 1,
      getComputedStyle(f).display, (window.__mazeExports.mc_dots_total() >>> 0),
      (window.__mazeExports.mc_show_fps() >>> 0), tracks];
  })()`);
  console.log('mobile HUD geometry:', JSON.stringify(mobileHud));
  assert(mobileHud[1] <= mobileHud[2], `mobile HUD fits above the fold (${mobileHud[1]} <= ${mobileHud[2]})`);
  assert(mobileHud[8] === 4, `mobile HUD uses the four-column layout (got ${mobileHud[8]} tracks)`);
  assert(mobileHud[3] > 100, 'dots completion bar has real width on mobile');
  assert(mobileHud[4] === 0 && mobileHud[5] === 'none', 'frame diagnostics are hidden by default');
  assert(mobileHud[6] === 449, 'pickups total reports the full 445 crumbs plus 4 sunseeds');
  assert(mobileHud[7] === 0, 'frame-diagnostics setting starts off');
  await evalJs(ws, `(() => {
    const f = document.getElementById('chk-fps');
    f.checked = true; f.dispatchEvent(new Event('change', { bubbles: true }));
  })()`);
  await sleep(400);
  const fpsOn = await evalJs(ws, `(() => {
    const f = document.getElementById('hud-fps');
    return [f.hidden ? 0 : 1, getComputedStyle(f).display,
      (window.__mazeExports.mc_show_fps() >>> 0)];
  })()`);
  assert(fpsOn[0] === 1 && fpsOn[1] !== 'none' && fpsOn[2] === 1,
    'Settings frame diagnostics reveal the FPS row');
  await evalJs(ws, `(() => {
    const f = document.getElementById('chk-fps');
    f.checked = false; f.dispatchEvent(new Event('change', { bubbles: true }));
  })()`);
  await sleep(400);
  assert((await evalJs(ws, `document.getElementById('hud-fps').hidden`)) === true,
    'frame diagnostics hide again when switched off');
  await send(ws, 'Emulation.clearDeviceMetricsOverride');
  await sleep(400);

  // Persisted mix must be on the buses before any sound: a muted or
  // low-volume reload must never leak the bus defaults through a fade.
  const clickChip = async () => {
    const pt = await evalJs(ws, `(() => { const r = document.getElementById('btn-audio').getBoundingClientRect(); return [r.x + r.width / 2, r.y + r.height / 2]; })()`);
    await send(ws, 'Input.dispatchMouseEvent', { type: 'mousePressed', x: pt[0], y: pt[1], button: 'left', clickCount: 1 });
    await send(ws, 'Input.dispatchMouseEvent', { type: 'mouseReleased', x: pt[0], y: pt[1], button: 'left', clickCount: 1 });
  };
  await send(ws, 'Page.navigate', { url: PAGE });
  await sleep(2200);
  await evalJs(ws, `localStorage.removeItem('maze-chase-settings')`);
  await send(ws, 'Page.navigate', { url: PAGE });
  await sleep(2500);
  await evalJs(ws, `document.getElementById('btn-mute').click()`);
  await sleep(400);
  await send(ws, 'Page.navigate', { url: PAGE });
  await sleep(2500);
  await clickChip();
  await sleep(80);
  const mutePrime = await evalJs(ws, `window.__mcAudio || null`);
  assert(mutePrime && mutePrime.gains && mutePrime.gains.primed === true && mutePrime.gains.master === 0,
    'persisted mute is applied before the first sound, got: ' + JSON.stringify(mutePrime));
  await sleep(400);
  const mutePlay = await evalJs(ws, `window.__mcAudio || null`);
  assert(mutePlay && mutePlay.state === 'running' && mutePlay.music === 1 && mutePlay.tune === 0 &&
    Math.abs(mutePlay.gains.master) < 1e-6 && Math.abs(mutePlay.gains.music - 0.6) < 1e-6,
    'muted title starts silently with the saved 60% music target, got: ' + JSON.stringify(mutePlay));

  // Low persisted levels must be on the buses immediately, not ramped in.
  await send(ws, 'Page.navigate', { url: PAGE });
  await sleep(2200);
  await evalJs(ws, `localStorage.removeItem('maze-chase-settings')`);
  await send(ws, 'Page.navigate', { url: PAGE });
  await sleep(2500);
  await evalJs(ws, `document.getElementById('btn-title-settings').click()`);
  await sleep(250);
  await evalJs(ws, `(() => {
    const set = (id, v) => { const el = document.getElementById(id); el.value = v; el.dispatchEvent(new Event('input', { bubbles: true })); };
    set('rng-master', 20); set('rng-music', 10); set('rng-sfx', 5);
  })()`);
  await sleep(300);
  await send(ws, 'Page.navigate', { url: PAGE });
  await sleep(2500);
  await clickChip();
  await sleep(80);
  const lowPrime = await evalJs(ws, `window.__mcAudio || null`);
  const lowOk = lowPrime && lowPrime.gains && lowPrime.gains.primed === true &&
    Math.abs(lowPrime.gains.master - 0.2) < 1e-6 &&
    Math.abs(lowPrime.gains.music - 0.1) < 1e-6 &&
    Math.abs(lowPrime.gains.sfx - 0.05) < 1e-6;
  assert(lowOk, 'persisted low mix is primed before the title starts, got: ' + JSON.stringify(lowPrime));

  const realErrors = errors.filter((e) => !/AudioContext|audio|user gesture/i.test(e));
  console.log('console/log errors:', realErrors.length ? realErrors : '(none)');
  assert(realErrors.length === 0, 'zero console errors');
  ws.close();
  console.log(process.exitCode ? 'E2E: FAILURES PRESENT' : 'E2E: ALL GREEN');
})();

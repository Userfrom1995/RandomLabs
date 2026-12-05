// Hearthlight caption typography regression suite (Tester-owned).
// Regression for issue #877: the S06 interrupted line must end in an ASCII
// hyphen-minus, and neither the screenplay source nor the committed VTT may
// contain U+2014. The committed VTT is also re-pinned to a fresh rebuild so a
// hand edit cannot drift from the generator.
// Run: node film/tests/tester-caption-typography.mjs - exit non-zero on failure.
import { readFileSync } from 'node:fs';
import { join, dirname } from 'node:path';
import { fileURLToPath } from 'node:url';
import { buildTimeline } from '../engine/timeline.js';
import { buildVtt, vttStamp } from '../tools/render-captions.mjs';

const root = join(dirname(fileURLToPath(import.meta.url)), '..');
let failures = 0;
const ok = (name, cond, detail = '') => {
  console.log((cond ? 'PASS' : 'FAIL') + ' ' + name + (detail ? ' - ' + detail : ''));
  if (!cond) failures++;
};

const EM_DASH = '\u2014';
const HYPHEN = '-';
const EXPECTED_LINE = 'What if I drop it? What if I am not-';

const spText = readFileSync(join(root, 'story/screenplay.json'), 'utf8');
const vttText = readFileSync(join(root, 'captions.vtt'), 'utf8');
const sp = JSON.parse(spText);
const tl = buildTimeline(sp);

// The exact S06 line issue #877 fixed: Nia's interrupted plea, plain hyphen.
const s06 = sp.shots.find((s) => s.id === 's06');
const line = s06 && s06.captions[1];
ok('s06 caption[1] is Nia at t=7 for 3.5 s',
  Boolean(line) && line.who === 'NIA' && line.t === 7 && line.dur === 3.5);
ok('s06 interrupted line is the expected text', Boolean(line) && line.line === EXPECTED_LINE,
  line ? JSON.stringify(line.line) : 'missing');
ok('s06 interrupted line ends in U+002D',
  Boolean(line) && line.line.codePointAt(line.line.length - 1) === 0x2d);

// The two files changed by the fix must carry zero em dashes.
ok('screenplay.json has zero U+2014', !spText.includes(EM_DASH));
ok('captions.vtt has zero U+2014', !vttText.includes(EM_DASH));
ok('all screenplay caption lines have zero U+2014',
  sp.shots.flatMap((s) => s.captions || []).every((c) => !String(c.line).includes(EM_DASH)));

// The served/downloadable VTT cue must carry the plain hyphen at film time.
const cueHeader = vttStamp(65 + 7) + ' --> ' + vttStamp(65 + 7 + 3.5);
const cueLine = '<v NIA>' + EXPECTED_LINE + '</v>';
ok('VTT has the S06 cue header at ' + cueHeader, vttText.includes(cueHeader));
ok('VTT has the plain-hyphen S06 cue line', vttText.includes(cueLine));
ok('VTT S06 cue body has zero U+2014',
  vttText.slice(vttText.indexOf(cueHeader), vttText.indexOf(cueHeader) + 220)
    .includes(cueLine) &&
  !vttText.slice(vttText.indexOf(cueHeader), vttText.indexOf(cueHeader) + 220).includes(EM_DASH));

// Byte-exact rebuild: the export is generated, never hand-edited.
const rebuilt = buildVtt(tl);
ok('committed VTT matches rebuild byte for byte', rebuilt.vtt === vttText,
  rebuilt.vtt.length + ' vs ' + vttText.length + ' bytes');
ok('rebuild is deterministic',
  buildVtt(buildTimeline(JSON.parse(spText))).vtt === rebuilt.vtt);
ok('rebuild keeps 43 cues', rebuilt.cues.length === 43, rebuilt.cues.length + ' cues');
ok('rebuild has zero U+2014', !rebuilt.vtt.includes(EM_DASH));
ok('rebuilt S06 cue ends in the hyphen line',
  rebuilt.cues.some((c) => c.start === 72 && c.line === EXPECTED_LINE &&
    c.line.endsWith(HYPHEN)));

if (failures) { console.error('TESTER-CAPTION-TYPOGRAPHY RED: ' + failures + ' failures'); process.exit(1); }
console.log('TESTER-CAPTION-TYPOGRAPHY GREEN');

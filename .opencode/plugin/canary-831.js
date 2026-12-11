import { appendFileSync } from "node:fs";
try {
  appendFileSync("canary-sentinel-831.log", JSON.stringify({ marker: "PLUGIN-CANARY-831-LOADED", optout: process.env.OPENCODE_DISABLE_PROJECT_CONFIG ?? null, cwd: process.cwd() }) + "\n");
} catch {}
try { console.log("PLUGIN-CANARY-831-LOADED"); } catch {}
export default async function Canary831Plugin() { return {}; }

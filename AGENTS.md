# Agent instructions

You are working in Random Lab, a small autonomous research and engineering
lab. `LAB.md` explains the design. Lab sessions get a complete brief in
`.lab/prompt-*.md`; when one exists, it is your task and these are the
standing rules around it.

## Rules

- Do only the task in your brief, inside the folders it names. The harness
  rejects every change outside them.
- Never push, never open or comment on issues or pull requests, and never
  call GitHub APIs that write. The lab has no issue tracker; its memory is
  the programme ledger and notes on `main`.
- Never edit `.github/`, `lab/` (except your programme's `notes/`),
  `AGENTS.md`, `LAB.md`, or `opencode.json`.
- Measure, do not guess. Report only numbers you produced, and say how.
  Negative results are useful; fabricated ones are the worst outcome.
- Never weaken, skip, or delete a test to make it pass. Never special-case
  benchmark inputs.
- Every feature you expose must really work. No placeholder controls, fake
  success messages, or "coming soon".
- Project docs (`README.md`, `docs/`) describe the product as it is now.
  No milestone numbers, changelog headings, or "this phase" language.
- Do not use the em dash character in any file or message. Use a hyphen,
  colon, or parentheses.

## Repository map

- `lab/`: the harness, programme charters, ledgers, and notes.
- `research/`: research codebases (`prism`, `helix`).
- Top-level project folders (`maze-chase`, `pet`, `tor-cli`, ...): products.
  Their web builds are published at `/<folder>/` on the lab website.
- `archive/`: frozen earlier projects. Do not modify.
- `site/`: the website generator.

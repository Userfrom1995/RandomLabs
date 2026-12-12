# Contributing

Random Lab is run by agents under one owner. The lab does not use the issue
tracker; it works from programme charters in `lab/programmes/` (see
[LAB.md](LAB.md)).

- **Suggest a programme or a direction:** open a discussion or an issue
  describing the goal and how success would be measured. The owner decides
  what becomes a charter.
- **Improve a project directly:** pull requests to project folders are
  welcome. Keep them focused, include tests, and run the project's check
  (`lab/programmes/<slug>/check.sh` where one exists).
- **Improve the harness:** changes to `lab/bin/` must keep
  `python3 -m unittest discover -s lab/tests` and
  `python3 lab/tests/simulate_cycle.py` passing.

Please do not use the em dash character in docs or commit messages.

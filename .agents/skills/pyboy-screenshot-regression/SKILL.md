---
name: pyboy-screenshot-regression
description: Capture a deterministic PyBoy screenshot and compare it against a baseline image, producing pass/fail output and a diff image.
user_invocable: true
---

# PyBoy Screenshot Regression

Capture a screenshot from a Game Boy ROM and compare it against a baseline PNG.

## Usage

Use the project venv at `.venv/` (already has `pyboy` and `Pillow` installed).

This skill depends on the local PyBoy runner skill at `.agents/skills/pyboy-run/`.

Run the helper script via Bash:

```bash
source .venv/bin/activate && python3 .agents/skills/pyboy-screenshot-regression/compare_screenshot.py <rom_path> --baseline <baseline_png> [--buttons <buttons>] [--ticks <N>] [--state <state_path>] [--candidate <candidate_png>] [--diff <diff_png>] [--max-diff-pixels <N>]
```

### Arguments

- `rom_path` (required): Path to a `.gb` or `.gbc` ROM file.
- `--baseline` (required): Reference PNG to compare against.
- `--buttons`: Comma-separated inputs in the same format as `pyboy-run`.
- `--ticks`: Extra frames to advance before capture.
- `--state`: Optional PyBoy state file to load before running.
- `--candidate`: Where to save the newly captured screenshot. Defaults to `candidate.png`.
- `--diff`: Where to save the visual diff image. Defaults to `diff.png`.
- `--max-diff-pixels`: Tolerance threshold. Default is `0` for exact match.

### Examples

Exact match from power-on:
```bash
source .venv/bin/activate && python3 .agents/skills/pyboy-screenshot-regression/compare_screenshot.py src/LanternDepths.gb --baseline tests/baselines/title.png --buttons start --ticks 60
```

Compare from a saved state and allow a small tolerance:
```bash
source .venv/bin/activate && python3 .agents/skills/pyboy-screenshot-regression/compare_screenshot.py src/LanternDepths.gb --state tests/states/hub.state --baseline tests/baselines/hub_idle.png --ticks 30 --max-diff-pixels 12
```

### Output

- Writes the captured screenshot to `--candidate`.
- Writes a highlighted diff image to `--diff`.
- Exits with code `0` if the diff count is within tolerance.
- Exits with code `1` if the diff count exceeds tolerance.

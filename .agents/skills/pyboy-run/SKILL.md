---
name: pyboy-run
description: Run a Game Boy ROM in PyBoy, send button inputs, advance frames, and take screenshots.
user_invocable: true
---

# PyBoy ROM Runner

Run a Game Boy ROM headlessly, send button inputs, and capture screenshots.

## Usage

Use the project venv at `.venv/` (already has `pyboy` and `Pillow` installed).

Run the helper script `pyboy_run.py`, which lives next to this `SKILL.md`, via Bash:

```bash
source .venv/bin/activate && python3 .agents/skills/pyboy-run/pyboy_run.py <rom_path> [--buttons <buttons>] [--ticks <N>] [--screenshot <output_path>]
```

### Arguments

- `rom_path` (required): Path to a `.gb` or `.gbc` ROM file.
- `--buttons`: Comma-separated list of button inputs to send sequentially. Valid buttons: `a`, `b`, `start`, `select`, `left`, `right`, `up`, `down`. Each button is pressed, then the emulator is ticked to register the press and release. You can repeat buttons (e.g. `right,right,right,a`). You can also suffix a button with `*N` to hold it for N frames (e.g. `right*10,a`).
- `--ticks`: Number of additional frames to tick after all button inputs are processed (default: 60). Use this to let the game advance/settle before taking a screenshot.
- `--screenshot`: File path to save a PNG screenshot. If omitted, defaults to `screenshot.png` in the current directory.
- `--state`: Path to a PyBoy state file to load before running. Use this to resume from a saved state.
- `--save-state`: Path to save a PyBoy state file after running. Use this to checkpoint progress.

### Examples

Boot a ROM for 120 frames and take a screenshot:
```bash
source .venv/bin/activate && python3 .agents/skills/pyboy-run/pyboy_run.py game.gb --ticks 120 --screenshot boot.png
```

Press start, wait, then take a screenshot:
```bash
source .venv/bin/activate && python3 .agents/skills/pyboy-run/pyboy_run.py game.gb --buttons start --ticks 60 --screenshot title.png
```

Navigate a menu and select:
```bash
source .venv/bin/activate && python3 .agents/skills/pyboy-run/pyboy_run.py game.gb --buttons down,down,a --ticks 30 --screenshot menu.png
```

Hold right for 30 frames then jump:
```bash
source .venv/bin/activate && python3 .agents/skills/pyboy-run/pyboy_run.py game.gb --buttons right*30,a --ticks 10 --screenshot jump.png
```

Save state after booting, then resume later:
```bash
source .venv/bin/activate && python3 .agents/skills/pyboy-run/pyboy_run.py game.gb --ticks 300 --save-state boot.state --screenshot boot.png
source .venv/bin/activate && python3 .agents/skills/pyboy-run/pyboy_run.py game.gb --state boot.state --buttons a --ticks 60 --screenshot after_a.png
```

### Viewing screenshots

After taking a screenshot, use the Read tool to view the PNG image:
```
Read(file_path="screenshot.png")
```

### Notes

- The emulator runs headlessly (no window) using `window="null"`.
- Each button press is followed by 2 ticks (1 for press, 1 for release) unless a hold duration is specified.
- For hold inputs like `right*10`, the button is held for 10 ticks then released on the 11th.
- State files let you checkpoint and resume, avoiding re-playing long sequences from scratch.

---
name: pyboy-smoke-route
description: Execute a scripted PyBoy smoke route from JSON, with deterministic input, screenshots, and save-state checkpoints.
user_invocable: true
---

# PyBoy Smoke Route

Run a scripted smoke test route against a ROM in a single PyBoy session.

## Usage

Use the project venv at `.venv/` (already has `pyboy` and `Pillow` installed).

Run the helper script via Bash:

```bash
source .venv/bin/activate && python3 .agents/skills/pyboy-smoke-route/run_route.py <rom_path> --route <route_json>
```

### Route format

The route JSON should contain:

```json
{
  "state": "optional/path/to/start.state",
  "steps": [
    {
      "name": "boot",
      "ticks": 180,
      "screenshot": "artifacts/boot.png",
      "save_state": "artifacts/boot.state"
    },
    {
      "name": "start game",
      "buttons": "start",
      "ticks": 60,
      "screenshot": "artifacts/title_after_start.png"
    },
    {
      "name": "walk right",
      "buttons": "right*30",
      "ticks": 10
    }
  ]
}
```

### Step fields

- `name`: Human-readable step label.
- `buttons`: Optional button string in the same format as `pyboy-run`.
- `ticks`: Optional extra ticks after inputs. Default `0`.
- `screenshot`: Optional PNG output path.
- `save_state`: Optional state output path.

### Examples

Run a smoke route:
```bash
source .venv/bin/activate && python3 .agents/skills/pyboy-smoke-route/run_route.py src/LanternDepths.gb --route tests/routes/boot_and_start.json
```

### Output

- Prints each executed step.
- Writes any screenshots and save states requested by the route.
- Exits non-zero on malformed routes or runtime failures.

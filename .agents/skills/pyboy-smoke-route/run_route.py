#!/usr/bin/env python3
"""Run a JSON-defined PyBoy smoke route."""

import argparse
import json
import sys
from pathlib import Path

from pyboy import PyBoy


def parse_buttons(spec: str) -> list[tuple[str, int]]:
    """Parse button spec like 'a,right*10,b' into [(button, hold_frames), ...]."""
    valid = {"a", "b", "start", "select", "left", "right", "up", "down"}
    result = []
    for token in spec.split(","):
        token = token.strip()
        if not token:
            continue
        if "*" in token:
            btn, count = token.split("*", 1)
            btn = btn.strip()
            count = int(count.strip())
        else:
            btn = token
            count = 1
        if btn not in valid:
            print(
                f"Error: invalid button '{btn}'. Valid: {', '.join(sorted(valid))}",
                file=sys.stderr,
            )
            sys.exit(1)
        result.append((btn, count))
    return result


def ensure_parent(path_str: str) -> None:
    path = Path(path_str)
    if path.parent != Path("."):
        path.parent.mkdir(parents=True, exist_ok=True)


def run_step(pyboy: PyBoy, step: dict) -> None:
    name = step.get("name", "unnamed step")
    print(f"STEP {name}")

    buttons = parse_buttons(step.get("buttons", "")) if step.get("buttons") else []
    for btn, hold in buttons:
        pyboy.button(btn, hold)
        for _ in range(hold + 1):
            pyboy.tick()
        print(f"  input {btn}" + (f"*{hold}" if hold > 1 else ""))

    extra_ticks = int(step.get("ticks", 0))
    for _ in range(extra_ticks):
        pyboy.tick()
    if extra_ticks:
        print(f"  ticks {extra_ticks}")

    screenshot = step.get("screenshot")
    if screenshot:
        ensure_parent(screenshot)
        pyboy.screen.image.save(screenshot)
        print(f"  screenshot {screenshot}")

    save_state = step.get("save_state")
    if save_state:
        ensure_parent(save_state)
        with open(save_state, "wb") as file_obj:
            pyboy.save_state(file_obj)
        print(f"  save_state {save_state}")


def main() -> int:
    parser = argparse.ArgumentParser(description="Run a JSON-defined PyBoy smoke route")
    parser.add_argument("rom", help="Path to .gb/.gbc ROM file")
    parser.add_argument("--route", required=True, help="Path to route JSON")
    args = parser.parse_args()

    rom_path = Path(args.rom)
    route_path = Path(args.route)
    if not rom_path.exists():
        print(f"Error: ROM not found: {rom_path}", file=sys.stderr)
        return 1
    if not route_path.exists():
        print(f"Error: route not found: {route_path}", file=sys.stderr)
        return 1

    route = json.loads(route_path.read_text())
    steps = route.get("steps")
    if not isinstance(steps, list) or not steps:
        print("Error: route JSON must contain a non-empty 'steps' list", file=sys.stderr)
        return 1

    pyboy = PyBoy(str(rom_path), window="null")

    state_path = route.get("state")
    if state_path:
        state_file = Path(state_path)
        if not state_file.exists():
            print(f"Error: state file not found: {state_file}", file=sys.stderr)
            pyboy.stop()
            return 1
        with open(state_file, "rb") as file_obj:
            pyboy.load_state(file_obj)
        print(f"Loaded route state from {state_file}")

    try:
        for step in steps:
            if not isinstance(step, dict):
                print("Error: each route step must be an object", file=sys.stderr)
                return 1
            run_step(pyboy, step)
    finally:
        pyboy.stop()

    print("Route complete")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

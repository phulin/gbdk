#!/usr/bin/env python3
"""Run a Game Boy ROM in PyBoy headlessly, send inputs, and take screenshots."""

import argparse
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


def main():
    parser = argparse.ArgumentParser(description="Run a Game Boy ROM in PyBoy")
    parser.add_argument("rom", help="Path to .gb/.gbc ROM file")
    parser.add_argument(
        "--buttons",
        default="",
        help="Comma-separated button inputs (e.g. a,right*10,b)",
    )
    parser.add_argument(
        "--ticks",
        type=int,
        default=60,
        help="Extra frames to advance after inputs (default: 60)",
    )
    parser.add_argument(
        "--screenshot",
        default="screenshot.png",
        help="Output PNG path (default: screenshot.png)",
    )
    parser.add_argument(
        "--state",
        default=None,
        help="Path to a state file to load before running",
    )
    parser.add_argument(
        "--save-state",
        default=None,
        help="Path to save a state file after running",
    )
    args = parser.parse_args()

    rom_path = Path(args.rom)
    if not rom_path.exists():
        print(f"Error: ROM not found: {rom_path}", file=sys.stderr)
        sys.exit(1)

    pyboy = PyBoy(str(rom_path), window="null")

    if args.state:
        state_path = Path(args.state)
        if not state_path.exists():
            print(f"Error: state file not found: {state_path}", file=sys.stderr)
            pyboy.stop()
            sys.exit(1)
        with open(state_path, "rb") as file_obj:
            pyboy.load_state(file_obj)
        print(f"Loaded state from {state_path}")

    buttons = parse_buttons(args.buttons) if args.buttons else []

    for btn, hold in buttons:
        pyboy.button(btn, hold)
        for _ in range(hold + 1):
            pyboy.tick()
        print(f"  {btn}" + (f"*{hold}" if hold > 1 else ""))

    for _ in range(args.ticks):
        pyboy.tick()
    print(f"Advanced {args.ticks} extra ticks (total frames: {pyboy.frame_count})")

    image = pyboy.screen.image
    image.save(args.screenshot)
    print(f"Screenshot saved to {args.screenshot}")

    if args.save_state:
        with open(args.save_state, "wb") as file_obj:
            pyboy.save_state(file_obj)
        print(f"State saved to {args.save_state}")

    pyboy.stop()


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Capture a PyBoy screenshot and compare it against a baseline image."""

import argparse
import subprocess
import sys
from pathlib import Path

from PIL import Image, ImageChops


def count_diff_pixels(diff_image: Image.Image) -> int:
    """Count pixels which differ between two same-sized images."""
    rgba = diff_image.convert("RGBA")
    width, height = rgba.size
    count = 0
    for y_pos in range(height):
        for x_pos in range(width):
            if rgba.getpixel((x_pos, y_pos))[3] != 0:
                count += 1
    return count


def build_highlighted_diff(candidate: Image.Image, baseline: Image.Image) -> Image.Image:
    """Return an RGBA image highlighting differences in red."""
    diff = ImageChops.difference(candidate.convert("RGBA"), baseline.convert("RGBA"))
    highlighted = candidate.convert("RGBA").copy()
    width, height = diff.size
    for y_pos in range(height):
        for x_pos in range(width):
            if diff.getpixel((x_pos, y_pos)) != (0, 0, 0, 0):
                highlighted.putpixel((x_pos, y_pos), (255, 0, 0, 255))
    return highlighted


def main() -> int:
    parser = argparse.ArgumentParser(description="Capture and compare PyBoy screenshots")
    parser.add_argument("rom", help="Path to .gb/.gbc ROM file")
    parser.add_argument("--baseline", required=True, help="Reference PNG")
    parser.add_argument("--buttons", default="", help="Button sequence for capture")
    parser.add_argument("--ticks", type=int, default=60, help="Extra ticks before capture")
    parser.add_argument("--state", default=None, help="Optional state file to load")
    parser.add_argument("--candidate", default="candidate.png", help="Captured screenshot output path")
    parser.add_argument("--diff", default="diff.png", help="Diff image output path")
    parser.add_argument("--max-diff-pixels", type=int, default=0, help="Allowed differing pixels")
    args = parser.parse_args()

    repo_root = Path(__file__).resolve().parents[3]
    run_script = repo_root / ".agents" / "skills" / "pyboy-run" / "pyboy_run.py"

    baseline_path = Path(args.baseline)
    if not baseline_path.exists():
        print(f"Error: baseline not found: {baseline_path}", file=sys.stderr)
        return 1

    command = [
        sys.executable,
        str(run_script),
        args.rom,
        "--ticks",
        str(args.ticks),
        "--screenshot",
        args.candidate,
    ]
    if args.buttons:
        command.extend(["--buttons", args.buttons])
    if args.state:
        command.extend(["--state", args.state])

    result = subprocess.run(command, check=False, cwd=repo_root)
    if result.returncode != 0:
        return result.returncode

    candidate_path = Path(args.candidate)
    candidate = Image.open(candidate_path)
    baseline = Image.open(baseline_path)

    if candidate.size != baseline.size:
        print(
            f"FAIL size mismatch: candidate={candidate.size}, baseline={baseline.size}",
            file=sys.stderr,
        )
        return 1

    raw_diff = ImageChops.difference(candidate.convert("RGBA"), baseline.convert("RGBA"))
    diff_pixels = count_diff_pixels(raw_diff)
    highlighted = build_highlighted_diff(candidate, baseline)
    highlighted.save(args.diff)

    print(f"Diff pixels: {diff_pixels}")
    print(f"Candidate: {candidate_path}")
    print(f"Diff image: {args.diff}")

    if diff_pixels > args.max_diff_pixels:
        print(
            f"FAIL diff pixels {diff_pixels} exceed threshold {args.max_diff_pixels}",
            file=sys.stderr,
        )
        return 1

    print(f"PASS diff pixels {diff_pixels} within threshold {args.max_diff_pixels}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

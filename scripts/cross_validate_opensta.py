#!/usr/bin/env python3
"""
Cross-validates this engine's setup-analysis output against OpenSTA
(https://github.com/parallaxsw/OpenSTA) on the reconvergent-fanout example
that ships in testcases/reconvergent.txt (the same circuit documented in
README.md's Example Output section).

This runs two independent implementations of the same STA propagation
algorithm on the same delays and compares critical path delay and worst
slack. It requires the `sta_engine` binary to be built and the `sta`
(OpenSTA) binary to be on PATH (Debian/Ubuntu: `apt-get install opensta`).

Usage: scripts/cross_validate_opensta.py [path to sta_engine binary]
"""
import re
import subprocess
import sys
import tempfile
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
VALIDATION_DIR = REPO_ROOT / "validation" / "opensta"
TOLERANCE_NS = 1e-3


def run_sta_engine(binary_path: str, work_dir: Path) -> dict:
    netlist = REPO_ROOT / "testcases" / "reconvergent.txt"
    techlib = REPO_ROOT / "testcases" / "techlib.json"
    subprocess.run(
        [binary_path, str(netlist), str(techlib), "5.0"],
        cwd=work_dir, check=True, capture_output=True, text=True,
    )
    summary = (work_dir / "summary.txt").read_text()
    report = (work_dir / "timing_report.txt").read_text()

    slack_match = re.search(r"Worst Slack:\s*([-\d.]+)\s*ns", summary)
    delay_match = re.search(r"Critical Path Delay\s*:\s*([-\d.]+)\s*ns", report)
    if not slack_match or not delay_match:
        raise RuntimeError(f"Could not parse sta_engine output:\n{summary}\n{report}")
    return {"slack": float(slack_match.group(1)), "delay": float(delay_match.group(1))}


def run_opensta() -> dict:
    result = subprocess.run(
        ["sta", "-no_init", "-exit", "run_opensta.tcl"],
        cwd=VALIDATION_DIR, check=True, capture_output=True, text=True,
    )
    output = result.stdout

    delay_match = re.search(r"([-\d.]+)\s+data arrival time", output)
    slack_match = re.search(r"([-\d.]+)\s+slack \((MET|VIOLATED)\)", output)
    if not delay_match or not slack_match:
        raise RuntimeError(f"Could not parse OpenSTA output:\n{output}")
    return {"slack": float(slack_match.group(1)), "delay": float(delay_match.group(1))}


def main():
    binary_path = str(Path(sys.argv[1]).resolve()) if len(sys.argv) > 1 else str(REPO_ROOT / "build" / "sta_engine")
    if not Path(binary_path).exists():
        print(f"Error: sta_engine binary not found at {binary_path}")
        print("Build it first (cmake --build build), or pass the path explicitly.")
        return 1

    with tempfile.TemporaryDirectory() as tmp:
        ours = run_sta_engine(binary_path, Path(tmp))

    try:
        theirs = run_opensta()
    except FileNotFoundError:
        print("Error: OpenSTA ('sta') not found on PATH. Install it (apt-get install opensta) to run this check.")
        return 1

    print(f"{'':20}{'sta_engine':>15}{'OpenSTA':>15}")
    print(f"{'Critical path delay':20}{ours['delay']:>15.4f}{theirs['delay']:>15.4f}")
    print(f"{'Worst slack':20}{ours['slack']:>15.4f}{theirs['slack']:>15.4f}")

    delay_ok = abs(ours["delay"] - theirs["delay"]) < TOLERANCE_NS
    slack_ok = abs(ours["slack"] - theirs["slack"]) < TOLERANCE_NS

    if delay_ok and slack_ok:
        print("\nPASS: sta_engine matches OpenSTA within tolerance.")
        return 0
    else:
        print("\nFAIL: sta_engine does NOT match OpenSTA.")
        return 1


if __name__ == "__main__":
    sys.exit(main())

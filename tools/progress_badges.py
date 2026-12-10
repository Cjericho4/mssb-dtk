#!/usr/bin/env python3
"""Write shields.io endpoint badges from an objdiff report.json.

CI publishes the output directory to the `badges` branch; the README reads
the files through https://img.shields.io/endpoint.

    python tools/progress_badges.py build/GYQE01/report.json badges
"""

import argparse
import json
from pathlib import Path
from typing import Any, Dict


def percent(measures: Dict[str, Any], key: str) -> float:
    return float(measures.get(key, 0) or 0)


def color(value: float) -> str:
    if value >= 100.0:
        return "brightgreen"
    if value >= 50.0:
        return "green"
    if value >= 10.0:
        return "yellow"
    return "orange"


def label_name(name: str) -> str:
    return name[:1].upper() + name[1:]


def write_badge(out_dir: Path, name: str, label: str, value: float) -> None:
    badge = {
        "schemaVersion": 1,
        "label": label,
        "message": f"{value:.2f}%",
        "color": color(value),
    }
    with open(out_dir / f"{name}.json", "w", encoding="utf-8") as f:
        json.dump(badge, f)
        f.write("\n")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("report", type=Path, help="objdiff report.json")
    parser.add_argument("out_dir", type=Path, help="directory to write badges to")
    args = parser.parse_args()

    with open(args.report, "r", encoding="utf-8") as f:
        report = json.load(f)

    args.out_dir.mkdir(parents=True, exist_ok=True)

    measures = report["measures"]
    write_badge(args.out_dir, "code", "Code", percent(measures, "matched_code_percent"))
    write_badge(args.out_dir, "data", "Data", percent(measures, "matched_data_percent"))
    write_badge(args.out_dir, "linked", "Linked", percent(measures, "complete_code_percent"))

    # One code badge per category: "dol" and one per module ("game", "menus", "debug").
    for category in report.get("categories", []):
        cid = category["id"]
        write_badge(
            args.out_dir,
            f"code_{cid}",
            f"{label_name(category.get('name', cid))} Code",
            percent(category["measures"], "matched_code_percent"),
        )


if __name__ == "__main__":
    main()

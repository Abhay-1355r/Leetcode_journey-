#!/usr/bin/env python3
"""Assemble LeetCode submission records from exported browser JSON chunks
and enrich them with public problem metadata from LeetCode's GraphQL API.

No cookies, session tokens, or credentials are read, stored, or transmitted.
"""

from __future__ import annotations

import argparse
import json
import sys
import time
import urllib.request
from pathlib import Path
from typing import Any


GRAPHQL_URL = "https://leetcode.com/graphql/"
MARKER = "LC_SUBS_DATA"


def assemble_from_outputs(outputs_dir: Path) -> dict[str, list[dict[str, Any]]]:
    """Read all LC_SUBS_DATA JSON files in outputs_dir and deduplicate by ID."""
    accepted: dict[int, dict[str, Any]] = {}
    non_accepted: dict[int, dict[str, Any]] = {}

    for path in sorted(outputs_dir.glob("step_*.json")):
        with path.open("r", encoding="utf-8") as f:
            payload = json.load(f)
        if not payload.get("ok"):
            continue
        value = payload.get("value") or {}
        if value.get("marker") != MARKER:
            continue
        for item in value.get("submissions", []):
            sub_id = int(item["id"])
            if item.get("status_display") == "Accepted":
                accepted[sub_id] = item
            else:
                non_accepted[sub_id] = item

    return {
        "accepted": sorted(accepted.values(), key=lambda x: x["timestamp"]),
        "non_accepted": sorted(non_accepted.values(), key=lambda x: x["timestamp"]),
    }


def fetch_problem_metadata(
    slugs: list[str], batch_size: int = 25, delay_seconds: float = 0.5
) -> dict[str, dict[str, Any]]:
    """Fetch public problem ID, title, difficulty, and topic tags via GraphQL."""
    metadata: dict[str, dict[str, Any]] = {}
    unique_slugs = sorted(set(slugs))

    for start in range(0, len(unique_slugs), batch_size):
        batch = unique_slugs[start : start + batch_size]
        fields = [
            f'q{idx}: question(titleSlug: {json.dumps(slug)}) '
            f'{{ questionFrontendId title titleSlug difficulty topicTags {{ name slug }} }}'
            for idx, slug in enumerate(batch)
        ]
        query = "query { " + " ".join(fields) + " }"
        req = urllib.request.Request(
            GRAPHQL_URL,
            data=json.dumps({"query": query}).encode("utf-8"),
            headers={
                "Content-Type": "application/json",
                "User-Agent": "Mozilla/5.0",
            },
        )
        with urllib.request.urlopen(req, timeout=20) as resp:
            result = json.loads(resp.read().decode("utf-8"))
        if result.get("errors"):
            raise RuntimeError(f"GraphQL errors for batch {start}: {result['errors']}")
        data = result.get("data") or {}
        for idx, slug in enumerate(batch):
            q = data.get(f"q{idx}")
            if q:
                metadata[slug] = q
        if start + batch_size < len(unique_slugs):
            time.sleep(delay_seconds)

    return metadata


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--browser-outputs-dir",
        type=Path,
        required=True,
        help="Directory containing step_*.json exports with marker LC_SUBS_DATA.",
    )
    parser.add_argument(
        "--raw-out",
        type=Path,
        required=True,
        help="Output path for assembled raw submissions JSON (keep outside Git).",
    )
    parser.add_argument(
        "--meta-out",
        type=Path,
        required=True,
        help="Output path for public GraphQL problem metadata JSON (keep outside Git).",
    )
    args = parser.parse_args()

    assembled = assemble_from_outputs(args.browser_outputs_dir)
    if not assembled["accepted"]:
        print("No accepted submissions found in outputs directory.", file=sys.stderr)
        return 1

    all_slugs = [s["title_slug"] for s in assembled["accepted"]] + [
        s["title_slug"] for s in assembled["non_accepted"]
    ]
    metadata = fetch_problem_metadata(all_slugs)

    args.raw_out.parent.mkdir(parents=True, exist_ok=True)
    args.raw_out.write_text(
        json.dumps(assembled, indent=2, ensure_ascii=False), encoding="utf-8"
    )
    args.meta_out.parent.mkdir(parents=True, exist_ok=True)
    args.meta_out.write_text(
        json.dumps(metadata, indent=2, ensure_ascii=False), encoding="utf-8"
    )

    print(
        f"Assembled {len(assembled['accepted'])} accepted and "
        f"{len(assembled['non_accepted'])} non-accepted submissions; "
        f"fetched metadata for {len(metadata)} problems."
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

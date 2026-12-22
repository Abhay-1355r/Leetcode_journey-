#!/usr/bin/env python3
"""Create chronological Git commits for archived LeetCode solutions.

Each commit groups solutions submitted on the same UTC date:
  - GIT_AUTHOR_DATE preserves the original LeetCode submission UTC timestamp.
  - GIT_COMMITTER_DATE retains the genuine timestamp when the archive commit is created.

Existing commits on the current branch are strictly preserved.
Nothing is pushed automatically.
"""

from __future__ import annotations

import argparse
import json
import os
import subprocess
from collections import defaultdict
from datetime import datetime, timezone
from pathlib import Path


def run_git(repo_root: Path, args: list[str], env: dict[str, str] | None = None) -> str:
    result = subprocess.run(
        ["git", *args],
        cwd=repo_root,
        env=env,
        check=True,
        capture_output=True,
        text=True,
    )
    return result.stdout.strip()


def format_commit_message(date_str: str, items: list[dict]) -> tuple[str, str]:
    items_sorted = sorted(items, key=lambda x: (x["submission_timestamp"], x["problem_id"], x["language"]))
    if len(items_sorted) == 1:
        item = items_sorted[0]
        suffix = f" ({item['language']})" if item["language"] != "C++" else ""
        subject = f"LeetCode: {item['problem_id']} - {item['title']}{suffix}"
        body = (
            f"Original LeetCode submission date (UTC): {item['submitted_at']}\n"
            f"Difficulty: {item['difficulty']}\n"
            f"Language: {item['language']}\n"
            f"Submission ID: {item['submission_id']}"
        )
        return subject, body

    if len(items_sorted) == 2:
        a, b = items_sorted
        a_tag = f" ({a['language']})" if a["language"] != "C++" else ""
        b_tag = f" ({b['language']})" if b["language"] != "C++" else ""
        subject = f"LeetCode: {a['problem_id']} - {a['title']}{a_tag}, {b['problem_id']} - {b['title']}{b_tag}"
    else:
        ids = ", ".join(str(x["problem_id"]) for x in items_sorted)
        subject = f"LeetCode: {len(items_sorted)} solutions ({ids}) [{date_str}]"

    lines = [
        f"Original LeetCode submission date (UTC): {date_str}",
        "",
        "Archived solutions:",
    ]
    for item in items_sorted:
        lines.append(
            f"- {item['problem_id']}. {item['title']} "
            f"({item['difficulty']}, {item['language']}, submission #{item['submission_id']})"
        )
    return subject, "\n".join(lines)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--repo-root", type=Path, default=Path(__file__).resolve().parent.parent)
    parser.add_argument(
        "--dry-run",
        action="store_true",
        help="Print the planned commit timeline without modifying Git history.",
    )
    args = parser.parse_args()

    repo_root = args.repo_root.resolve()
    records = json.loads((repo_root / "data" / "submissions.json").read_text(encoding="utf-8"))

    by_date: dict[str, list[dict]] = defaultdict(list)
    for r in records:
        by_date[r["submission_date"]].append(r)

    ordered_dates = sorted(by_date.keys())
    print(f"Prepared {len(ordered_dates)} chronological commits covering {len(records)} solution files.")

    if args.dry_run:
        for d in ordered_dates:
            subject, _ = format_commit_message(d, by_date[d])
            latest_ts = max(x["submission_timestamp"] for x in by_date[d])
            iso = datetime.fromtimestamp(latest_ts, tz=timezone.utc).isoformat()
            print(f"  {iso} | {subject}")
        return 0

    for d in ordered_dates:
        items = by_date[d]
        files = [item["source_file"] for item in items]
        existing_staged = run_git(repo_root, ["diff", "--cached", "--name-only"])
        if existing_staged:
            raise RuntimeError(
                f"Refusing to commit {d} with unrelated staged files:\n{existing_staged}"
            )

        run_git(repo_root, ["add", "--", *files])

        staged = run_git(repo_root, ["diff", "--cached", "--name-only", "--", *files])
        if not staged:
            print(f"  Skipping {d} (already committed)")
            continue

        subject, body = format_commit_message(d, items)
        author_ts = max(item["submission_timestamp"] for item in items)
        author_date = datetime.fromtimestamp(author_ts, tz=timezone.utc).isoformat()
        committer_date = datetime.now().astimezone().isoformat()

        env = os.environ.copy()
        env["GIT_AUTHOR_DATE"] = author_date
        env["GIT_COMMITTER_DATE"] = committer_date

        run_git(repo_root, ["commit", "-m", subject, "-m", body], env=env)
        print(f"  Committed {d} ({len(items)} file(s)): {subject}")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())

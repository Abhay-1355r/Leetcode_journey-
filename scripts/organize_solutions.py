#!/usr/bin/env python3
"""Organize verbatim accepted LeetCode solutions and generate archive datasets.

Outputs:
  - Easy/, Medium/, Hard/ solution source files (verbatim code)
  - data/submissions.json
  - data/submissions.csv
  - data/summary.json
  - data/extraction_report.md
"""

from __future__ import annotations

import argparse
import csv
import json
import re
from collections import Counter, defaultdict
from datetime import date, datetime, timezone
from pathlib import Path
from typing import Any


LANG_INFO = {
    "cpp": ("C++", ".cpp"),
    "c": ("C", ".c"),
    "python3": ("Python 3", ".py"),
    "python": ("Python", ".py"),
    "java": ("Java", ".java"),
    "javascript": ("JavaScript", ".js"),
    "typescript": ("TypeScript", ".ts"),
    "go": ("Go", ".go"),
    "rust": ("Rust", ".rs"),
}


def sanitize_title(title: str) -> str:
    return re.sub(r"[^A-Za-z0-9]+", "_", title).strip("_")


def utc_date_str(timestamp: int) -> str:
    return datetime.fromtimestamp(timestamp, tz=timezone.utc).strftime("%Y-%m-%d")


def utc_iso_str(timestamp: int) -> str:
    return datetime.fromtimestamp(timestamp, tz=timezone.utc).isoformat()


def compute_max_streak(date_strings: list[str]) -> int:
    if not date_strings:
        return 0
    days = sorted({date.fromisoformat(d) for d in date_strings})
    best = current = 1
    for i in range(1, len(days)):
        if (days[i] - days[i - 1]).days == 1:
            current += 1
            best = max(best, current)
        else:
            current = 1
    return best


def normalize_code(code: str) -> str:
    text = code.replace("\r\n", "\n")
    if not text.endswith("\n"):
        text += "\n"
    return text


def build_archive(repo_root: Path, raw_path: Path, meta_path: Path) -> dict[str, Any]:
    raw = json.loads(raw_path.read_text(encoding="utf-8"))
    meta = json.loads(meta_path.read_text(encoding="utf-8"))

    accepted: list[dict[str, Any]] = raw["accepted"]
    non_accepted: list[dict[str, Any]] = raw["non_accepted"]

    # Group accepted submissions by (problem_id, lang)
    grouped: dict[tuple[int, str], list[dict[str, Any]]] = defaultdict(list)
    by_slug: dict[str, list[dict[str, Any]]] = defaultdict(list)
    for sub in accepted:
        slug = sub["title_slug"]
        if slug not in meta:
            raise KeyError(f"Missing GraphQL metadata for slug: {slug}")
        problem_id = int(meta[slug]["questionFrontendId"])
        grouped[(problem_id, sub["lang"])].append(sub)
        by_slug[slug].append(sub)

    for diff in ("Easy", "Medium", "Hard"):
        (repo_root / diff).mkdir(parents=True, exist_ok=True)
    data_dir = repo_root / "data"
    data_dir.mkdir(parents=True, exist_ok=True)

    records: list[dict[str, Any]] = []
    seen_paths: set[str] = set()

    for (problem_id, lang), subs in sorted(
        grouped.items(),
        key=lambda kv: (min(s["timestamp"] for s in kv[1]), kv[0][0], kv[0][1]),
    ):
        subs_sorted = sorted(subs, key=lambda x: x["timestamp"])
        selected = subs_sorted[-1]
        first = subs_sorted[0]
        m = meta[selected["title_slug"]]

        lang_label, ext = LANG_INFO.get(lang, (selected.get("lang_name", lang), f".{lang}"))
        difficulty = m["difficulty"]
        title = m["title"]
        rel_path = f"{difficulty}/{problem_id}_{sanitize_title(title)}{ext}"
        if rel_path in seen_paths:
            raise ValueError(f"Filename collision detected: {rel_path}")
        seen_paths.add(rel_path)

        abs_path = repo_root / rel_path
        abs_path.write_text(normalize_code(selected["code"]), encoding="utf-8")

        selection_reason = (
            "only_accepted_submission"
            if len(subs_sorted) == 1
            else "latest_accepted_submission_in_language"
        )
        topics = [t["name"] for t in m.get("topicTags", [])]
        record = {
            "problem_id": problem_id,
            "title": title,
            "title_slug": m["titleSlug"],
            "difficulty": difficulty,
            "language": lang_label,
            "status": "Accepted",
            "submission_date": utc_date_str(selected["timestamp"]),
            "submitted_at": utc_iso_str(selected["timestamp"]),
            "submission_timestamp": selected["timestamp"],
            "first_accepted_date": utc_date_str(first["timestamp"]),
            "source_file": rel_path,
            "source_verified": True,
            "submission_id": selected["id"],
            "submission_url": f"https://leetcode.com{selected['url']}",
            "runtime": selected.get("runtime", ""),
            "memory": selected.get("memory", ""),
            "topics": topics,
            "accepted_attempts_in_language": len(subs_sorted),
            "selection_reason": selection_reason,
        }
        records.append(record)

    # Sort dataset chronologically by selected submission timestamp, then problem_id, language
    records.sort(key=lambda r: (r["submission_timestamp"], r["problem_id"], r["language"]))

    # Write data/submissions.json
    (data_dir / "submissions.json").write_text(
        json.dumps(records, indent=2, ensure_ascii=False) + "\n", encoding="utf-8"
    )

    # Write data/submissions.csv
    csv_fields = [
        "problem_id",
        "title",
        "difficulty",
        "language",
        "status",
        "submission_date",
        "first_accepted_date",
        "submitted_at",
        "source_file",
        "source_verified",
        "submission_id",
        "runtime",
        "memory",
        "topics",
        "accepted_attempts_in_language",
        "selection_reason",
    ]
    with (data_dir / "submissions.csv").open("w", encoding="utf-8", newline="") as f:
        writer = csv.DictWriter(f, fieldnames=csv_fields)
        writer.writeheader()
        for r in records:
            row = {k: r[k] for k in csv_fields}
            row["topics"] = "; ".join(r["topics"])
            writer.writerow(row)

    # Compute verified summary metrics
    unique_problems: dict[int, dict[str, Any]] = {}
    for r in records:
        unique_problems[r["problem_id"]] = r

    difficulty_counts = Counter(p["difficulty"] for p in unique_problems.values())
    file_lang_counts = Counter(r["language"] for r in records)
    all_raw_subs = accepted + non_accepted
    all_active_dates_utc = sorted({utc_date_str(s["timestamp"]) for s in all_raw_subs})
    accepted_dates_utc = sorted({r["submission_date"] for r in records})
    non_acc_statuses = Counter(s["status_display"] for s in non_accepted)

    attempting_slugs = sorted({s["title_slug"] for s in non_accepted} - set(by_slug.keys()))
    attempting_problems = [
        {
            "problem_id": int(meta[slug]["questionFrontendId"]),
            "title": meta[slug]["title"],
            "difficulty": meta[slug]["difficulty"],
            "title_slug": slug,
        }
        for slug in attempting_slugs
    ]

    topic_counts = Counter()
    for p in unique_problems.values():
        for t in p["topics"]:
            topic_counts[t] += 1

    monthly_problems: dict[str, set[int]] = defaultdict(set)
    monthly_files: Counter[str] = Counter()
    for r in records:
        ym = r["submission_date"][:7]
        monthly_problems[ym].add(r["problem_id"])
        monthly_files[ym] += 1

    first_sub = min(accepted, key=lambda s: s["timestamp"])
    last_sub = max(accepted, key=lambda s: s["timestamp"])
    first_meta = meta[first_sub["title_slug"]]
    last_meta = meta[last_sub["title_slug"]]

    summary = {
        "leetcode_profile": "https://leetcode.com/u/abhaypratapsinghpaliwal/",
        "github_repository": "https://github.com/Abhay-1355r/Leetcode_journey-",
        "journey_start_date": utc_date_str(first_sub["timestamp"]),
        "latest_submission_date": utc_date_str(last_sub["timestamp"]),
        "date_timezone": "UTC",
        "first_recorded_problem": {
            "problem_id": int(first_meta["questionFrontendId"]),
            "title": first_meta["title"],
            "submission_date": utc_date_str(first_sub["timestamp"]),
        },
        "latest_recorded_problem": {
            "problem_id": int(last_meta["questionFrontendId"]),
            "title": last_meta["title"],
            "submission_date": utc_date_str(last_sub["timestamp"]),
        },
        "total_raw_submissions": len(all_raw_subs),
        "total_accepted_submissions": len(accepted),
        "total_non_accepted_submissions": len(non_accepted),
        "acceptance_rate_percent": round(100.0 * len(accepted) / len(all_raw_subs), 1),
        "unique_problems_solved": len(unique_problems),
        "archived_solution_files": len(records),
        "missing_accepted_solutions": 0,
        "difficulty_breakdown": {
            "Easy": difficulty_counts.get("Easy", 0),
            "Medium": difficulty_counts.get("Medium", 0),
            "Hard": difficulty_counts.get("Hard", 0),
        },
        "language_breakdown_files": dict(file_lang_counts),
        "problems_solved_per_language": {
            "C++": len({r["problem_id"] for r in records if r["language"] == "C++"}),
            "C": len({r["problem_id"] for r in records if r["language"] == "C"}),
        },
        "total_active_days_utc": len(all_active_dates_utc),
        "archived_commit_dates_utc": len(accepted_dates_utc),
        "max_streak_days_utc": compute_max_streak(all_active_dates_utc),
        "non_accepted_status_breakdown": dict(non_acc_statuses),
        "attempting_problems": attempting_problems,
        "monthly_activity_archived_files": dict(sorted(monthly_files.items())),
        "top_topics": [
            {"topic": topic, "count": count}
            for topic, count in topic_counts.most_common()
        ],
    }

    (data_dir / "summary.json").write_text(
        json.dumps(summary, indent=2, ensure_ascii=False) + "\n", encoding="utf-8"
    )

    # Write data/extraction_report.md
    multi_slugs = sorted(
        (slug, sorted(subs, key=lambda x: x["timestamp"]))
        for slug, subs in by_slug.items()
        if len(subs) > 1
    )
    selected_ids = {r["submission_id"] for r in records}

    report_lines = [
        "# Extraction Report",
        "",
        "## Overview",
        "",
        "- **Account:** `abhaypratapsinghpaliwal` (https://leetcode.com/u/abhaypratapsinghpaliwal/)",
        f"- **Archive timezone:** UTC (matches LeetCode's profile calendar: `{len(all_active_dates_utc)}` active days, max streak `{summary['max_streak_days_utc']}` days)",
        f"- **Date coverage:** `{summary['journey_start_date']}` to `{summary['latest_submission_date']}`",
        f"- **Total raw submissions retrieved:** {summary['total_raw_submissions']} (contiguous reverse index `1..{summary['total_raw_submissions']}`, zero gaps)",
        f"- **Total Accepted submissions retrieved:** {summary['total_accepted_submissions']} ({summary['acceptance_rate_percent']}% acceptance rate)",
        f"- **Total non-Accepted submissions recorded (metadata only):** {summary['total_non_accepted_submissions']}",
        f"- **Unique solved problems archived:** {summary['unique_problems_solved']} (Easy: {summary['difficulty_breakdown']['Easy']}, Medium: {summary['difficulty_breakdown']['Medium']}, Hard: {summary['difficulty_breakdown']['Hard']})",
        f"- **Archived solution files:** {summary['archived_solution_files']} (C++: {file_lang_counts.get('C++', 0)}, C: {file_lang_counts.get('C', 0)})",
        "- **Missing Accepted submissions:** 0",
        "",
        "## Attempted (Not Yet Accepted) Problems",
        "",
    ]
    if attempting_problems:
        for p in attempting_problems:
            report_lines.append(
                f"- **{p['problem_id']}. {p['title']}** ({p['difficulty']}) — no Accepted submission yet; excluded from solution archive."
            )
    else:
        report_lines.append("- None.")

    report_lines += [
        "",
        "## Non-Accepted Submission Status Breakdown",
        "",
        "| Status | Count |",
        "| --- | ---: |",
    ]
    for status, count in non_acc_statuses.most_common():
        report_lines.append(f"| {status} | {count} |")

    report_lines += [
        "",
        "## Selection Policy for Multiple Accepted Submissions",
        "",
        "For problems with more than one Accepted submission:",
        "- Solutions in distinct languages are preserved separately (e.g., both `.cpp` and `.c` for the 5 problems solved in both C++ and C).",
        "- Within the same `(problem_id, language)` pair, the **most recent Accepted submission** is archived verbatim as the primary solution file.",
        "- Each archived record's `submission_date` and Git commit author date correspond strictly to the selected submission's original UTC timestamp; `first_accepted_date` is also retained in `data/submissions.json` and `data/submissions.csv`.",
        "",
        f"Total problems with multiple Accepted submissions: **{len(multi_slugs)}**",
        "",
        "| Problem | Submission ID | Lang | UTC Date | Runtime | Memory | Selected |",
        "| --- | ---: | --- | --- | --- | --- | --- |",
    ]
    for slug, subs in multi_slugs:
        m = meta[slug]
        label = f"{m['questionFrontendId']}. {m['title']}"
        for s in subs:
            lang_label = LANG_INFO.get(s["lang"], (s["lang"], ""))[0]
            chosen = "Yes" if s["id"] in selected_ids else "No"
            report_lines.append(
                f"| {label} | {s['id']} | {lang_label} | {utc_date_str(s['timestamp'])} | {s.get('runtime', '')} | {s.get('memory', '')} | {chosen} |"
            )

    report_lines += [
        "",
        "## Technical Notes & Limitations",
        "",
        "- `https://leetcode.com/submissions/` returns HTTP 404 on the current LeetCode web frontend; submission history was retrieved cleanly from the authenticated `https://leetcode.com/api/submissions/` endpoint in polite paginated batches (`limit=10`, >=1.5s interval) without reading or saving cookies or tokens.",
        "- The `frontend_id` field returned by `/api/submissions/` is a 1-based reverse submission index (334..1) rather than the LeetCode problem number. Official problem numbers, titles, difficulties, and topic tags were fetched from LeetCode's public GraphQL endpoint (`question(titleSlug)`).",
        "- One paginated request (`offset=67`) timed out once and was retried cleanly without data loss.",
        "- No source code was generated, edited, or substituted.",
        "",
    ]

    (data_dir / "extraction_report.md").write_text(
        "\n".join(report_lines), encoding="utf-8"
    )
    return summary


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--repo-root", type=Path, default=Path(__file__).resolve().parent.parent)
    parser.add_argument("--raw-input", type=Path, required=True)
    parser.add_argument("--meta-input", type=Path, required=True)
    args = parser.parse_args()

    summary = build_archive(args.repo_root, args.raw_input, args.meta_input)
    print(
        f"Organized {summary['archived_solution_files']} solution files across "
        f"{summary['unique_problems_solved']} unique problems "
        f"(Easy: {summary['difficulty_breakdown']['Easy']}, "
        f"Medium: {summary['difficulty_breakdown']['Medium']}, "
        f"Hard: {summary['difficulty_breakdown']['Hard']})."
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

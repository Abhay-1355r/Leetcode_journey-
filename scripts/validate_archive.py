#!/usr/bin/env python3
"""Validate the LeetCode archive integrity and run non-destructive compile checks."""

from __future__ import annotations

import argparse
import csv
import json
import subprocess
import sys
import tempfile
from pathlib import Path


CPP_PREAMBLE = """#include <algorithm>
#include <array>
#include <bitset>
#include <cctype>
#include <climits>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <functional>
#include <iostream>
#include <limits>
#include <list>
#include <map>
#include <numeric>
#include <queue>
#include <set>
#include <sstream>
#include <stack>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>
using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};
"""

C_PREAMBLE = """#include <limits.h>
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};
"""


def check_syntax(file_path: Path, language: str) -> tuple[bool, str]:
    with tempfile.NamedTemporaryFile(
        mode="w",
        suffix=".cpp" if language == "C++" else ".c",
        encoding="utf-8",
        delete=True,
    ) as tmp:
        preamble = CPP_PREAMBLE if language == "C++" else C_PREAMBLE
        tmp.write(preamble + "\n#line 1 \"" + str(file_path) + "\"\n")
        tmp.write(file_path.read_text(encoding="utf-8"))
        tmp.flush()

        compiler = "clang++" if language == "C++" else "clang"
        std_flag = "-std=c++17" if language == "C++" else "-std=c11"
        proc = subprocess.run(
            [compiler, std_flag, "-fsyntax-only", "-w", tmp.name],
            capture_output=True,
            text=True,
        )
        if proc.returncode == 0:
            return True, ""
        return False, proc.stderr.strip()


def validate(
    repo_root: Path,
    raw_path: Path | None = None,
    meta_path: Path | None = None,
    compile_check: bool = True,
) -> dict:
    errors: list[str] = []
    compile_failures: list[dict[str, str]] = []

    for required in ("README.md", "LICENSE", "data/submissions.json", "data/submissions.csv", "data/summary.json", "data/extraction_report.md"):
        if not (repo_root / required).is_file():
            errors.append(f"Missing required file: {required}")

    records = json.loads((repo_root / "data" / "submissions.json").read_text(encoding="utf-8"))
    summary = json.loads((repo_root / "data" / "summary.json").read_text(encoding="utf-8"))

    with (repo_root / "data" / "submissions.csv").open("r", encoding="utf-8", newline="") as f:
        csv_rows = list(csv.DictReader(f))
    if len(csv_rows) != len(records):
        errors.append(f"CSV row count ({len(csv_rows)}) != JSON record count ({len(records)})")

    seen_keys: set[tuple[int, str]] = set()
    indexed_files: set[str] = set()
    raw_by_id: dict[int, dict] = {}
    if raw_path and raw_path.is_file():
        raw_data = json.loads(raw_path.read_text(encoding="utf-8"))
        raw_by_id = {int(s["id"]): s for s in raw_data["accepted"]}

    meta_by_slug: dict[str, dict] = {}
    if meta_path and meta_path.is_file():
        meta_by_slug = json.loads(meta_path.read_text(encoding="utf-8"))

    cpp_checked = cpp_passed = c_checked = c_passed = 0

    for r in records:
        key = (int(r["problem_id"]), r["language"])
        if key in seen_keys:
            errors.append(f"Duplicate (problem_id, language) record: {key}")
        seen_keys.add(key)

        rel = r["source_file"]
        indexed_files.add(rel)
        src = repo_root / rel
        if not src.is_file():
            errors.append(f"Indexed source file missing: {rel}")
            continue
        content = src.read_text(encoding="utf-8")
        if not content.strip():
            errors.append(f"Source file is empty: {rel}")

        if not r.get("source_verified"):
            errors.append(f"Record not marked source_verified: {rel}")

        if raw_by_id:
            orig = raw_by_id.get(int(r["submission_id"]))
            if not orig:
                errors.append(f"Submission ID not found in raw extract: {r['submission_id']} ({rel})")
            else:
                expected = orig["code"].replace("\r\n", "\n")
                if not expected.endswith("\n"):
                    expected += "\n"
                if content != expected:
                    errors.append(f"Source code mismatch vs raw submission {r['submission_id']}: {rel}")

        if meta_by_slug:
            m = meta_by_slug.get(r["title_slug"])
            if not m:
                errors.append(f"Missing metadata for slug: {r['title_slug']}")
            else:
                if int(m["questionFrontendId"]) != int(r["problem_id"]):
                    errors.append(f"Problem ID mismatch for {rel}")
                if m["difficulty"] != r["difficulty"]:
                    errors.append(f"Difficulty mismatch for {rel}")

        if compile_check and r["language"] in ("C++", "C"):
            ok, stderr = check_syntax(src, r["language"])
            if r["language"] == "C++":
                cpp_checked += 1
                if ok:
                    cpp_passed += 1
            else:
                c_checked += 1
                if ok:
                    c_passed += 1
            if not ok:
                compile_failures.append(
                    {"file": rel, "language": r["language"], "error": stderr.splitlines()[0] if stderr else "unknown"}
                )

    # Check for orphan files in Easy/, Medium/, Hard/
    disk_files: set[str] = set()
    for diff in ("Easy", "Medium", "Hard"):
        folder = repo_root / diff
        if folder.is_dir():
            for p in folder.iterdir():
                if p.is_file():
                    disk_files.add(f"{diff}/{p.name}")

    orphans = sorted(disk_files - indexed_files)
    if orphans:
        errors.append(f"Orphan unindexed solution files: {orphans}")

    if summary["archived_solution_files"] != len(records):
        errors.append("summary.json archived_solution_files mismatch")

    return {
        "ok": len(errors) == 0,
        "errors": errors,
        "records": len(records),
        "unique_problems": len({r["problem_id"] for r in records}),
        "cpp_syntax_passed": f"{cpp_passed}/{cpp_checked}",
        "c_syntax_passed": f"{c_passed}/{c_checked}",
        "compile_failures": compile_failures,
    }


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--repo-root", type=Path, default=Path(__file__).resolve().parent.parent)
    parser.add_argument("--raw-input", type=Path, default=None)
    parser.add_argument("--meta-input", type=Path, default=None)
    parser.add_argument("--skip-compile", action="store_true")
    parser.add_argument("--json-out", type=Path, default=None)
    args = parser.parse_args()

    result = validate(
        args.repo_root.resolve(),
        args.raw_input,
        args.meta_input,
        compile_check=not args.skip_compile,
    )
    if args.json_out:
        args.json_out.write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")

    print(json.dumps(result, indent=2))
    return 0 if result["ok"] else 1


if __name__ == "__main__":
    raise SystemExit(main())

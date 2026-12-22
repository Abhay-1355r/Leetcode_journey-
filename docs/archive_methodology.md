# Archive Methodology

This document records how the `Leetcode_journey-` repository was reconstructed from genuine accepted LeetCode submissions.

## 1. Data Sources

1. **Authenticated Submission History (`https://leetcode.com/api/submissions/`):**
   Retrieved directly through an authenticated browser session for [`abhaypratapsinghpaliwal`](https://leetcode.com/u/abhaypratapsinghpaliwal/) using polite paginated requests (`limit=10`, at least 1.5 seconds between pages). No passwords, cookies, CSRF tokens, or session headers were read, exported, or committed.
   - Note: `https://leetcode.com/submissions/` returns HTTP 404 on the current LeetCode web frontend even when signed in, so the paginated `/api/submissions/` endpoint served by LeetCode was used instead.
2. **Public Problem Metadata (`https://leetcode.com/graphql/`):**
   The `frontend_id` field returned by `/api/submissions/` is a 1-based reverse submission index (`334` down to `1`), not the LeetCode problem number. Official `questionFrontendId`, `title`, `difficulty`, and `topicTags` values were fetched from LeetCode's public GraphQL endpoint (`question(titleSlug)`).

## 2. Verbatim Source Code Policy

- Every file inside `Easy/`, `Medium/`, and `Hard/` contains the exact submitted source code retrieved from LeetCode (CRLF normalized to LF, trailing newline ensured).
- No AI-generated code, refactors, comments, or missing-header edits were inserted into any solution file.
- Problems attempted without an accepted submission (currently `120. Triangle`) are documented in [`data/extraction_report.md`](../data/extraction_report.md) and excluded from the solution folders.

## 3. Multiple Accepted Submissions Policy

When a problem has more than one accepted submission:

- Distinct languages are archived separately (5 linked-list problems solved in both C++ and C have both `.cpp` and `.c` files).
- Within the same `(problem_id, language)` pair, the **most recent accepted submission** is selected as the archived version.
- Both `submission_date` (selected submission date) and `first_accepted_date` (first accepted submission date in that language) are recorded in [`data/submissions.json`](../data/submissions.json) and [`data/submissions.csv`](../data/submissions.csv).
- All 33 multi-AC problems and the exact selected submission IDs are tabulated in [`data/extraction_report.md`](../data/extraction_report.md).

## 4. Timezone Convention

All dates in the archive use **UTC (`+00:00`)**, which matches LeetCode's own profile submission calendar (`80` total active days and `7`-day max streak match the profile statistics exactly).

## 5. Git History Reconstruction

Historical commits preserve the actual LeetCode submission timeline without inventing dates or filler commits:

- Solutions archived on the same UTC submission date are grouped into a single commit.
- `GIT_AUTHOR_DATE` is set to the exact UTC timestamp of the submission(s) recorded in that commit.
- `GIT_COMMITTER_DATE` retains the genuine date and time when the archive commit was created.
- Prior repository history (the November 2025 initial commit from `FOSS_Trainee_67` and the December 2026 README/MIT license commit) is preserved intact without rebasing or force-pushing.

## 6. Reproducing the Pipeline

```bash
python3 scripts/extract_submissions.py \
  --browser-outputs-dir <exported-outputs-dir> \
  --raw-out /path/to/raw_submissions.json \
  --meta-out /path/to/problem_metadata.json

python3 scripts/organize_solutions.py \
  --repo-root . \
  --raw-input /path/to/raw_submissions.json \
  --meta-input /path/to/problem_metadata.json

python3 scripts/validate_archive.py \
  --repo-root . \
  --raw-input /path/to/raw_submissions.json \
  --meta-input /path/to/problem_metadata.json

python3 scripts/generate_git_history.py --dry-run
```

## 7. Compilation Checks

`scripts/validate_archive.py` checks C++ and C syntax using `clang++ -std=c++17 -fsyntax-only` and `clang -std=c11 -fsyntax-only` via temporary wrapper files that supply standard library headers and LeetCode's `ListNode` / `TreeNode` definitions. Archived source files are never modified by the validator.

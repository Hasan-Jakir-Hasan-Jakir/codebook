# Verification Pipeline & Contest Utilities

---

## 1. Automated Codebook Verification Pipeline

The repository includes a rigorous automated auditing system that tests every file in `codes/`, `maths/`, `contest/`, and `documents/` rather than relying on visual inspection.

### Components
- **[`.agents/agents/icpc-verifier.md`](../.agents/agents/icpc-verifier.md)**: Custom subagent definition for auditing a single codebook file in an isolated temp directory (`/tmp/icpc_test/<name>/`, deleted afterward):
  - **Code files**: Checks for UB, signed 32-bit overflow, precision errors, and edge cases (`N=0`, `N=1`, negatives, duplicates, disconnected graphs). Compiles with `g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address,undefined` and runs ≥ 1,000 randomized + edge-case tests against a brute-force oracle. Fixes bugs compactly in place and re-tests until 100% pass.
  - **Math / notes files**: Runs Python (`sympy` or brute-force enumeration) to verify identities, recurrences, signs, indices, and preconditions.
  - Returns one of three verdicts: `PASS`, `FIXED`, or `NEEDS_HUMAN_REVIEW`.

- **[`scripts/verify_codebook.py`](../scripts/verify_codebook.py)**: Parallel Antigravity workflow script (`run_workflow` compatible):
  - Discovers all topic files across `codes/`, `maths/`, `contest/`, `documents/` (skipping `assets/`, `control/`, `styles/`, `.git/`, `.agents/`, `scripts/`).
  - Resumes cleanly by skipping files already recorded in `verification_progress.jsonl`.
  - Fans out up to `max_workers` (1–5, default 5) parallel `icpc-verifier` agents with optional batch `limit` (default `5`; pass `0` or `None` for all remaining).
  - Appends each structured JSON verdict immediately (with `fsync`) to `verification_progress.jsonl` and regenerates `VERIFICATION_REPORT.md`.

- **[`scripts/overnight_verify.py`](../scripts/overnight_verify.py)**: Standalone sequential CLI runner (`python3 scripts/overnight_verify.py`):
  - Invokes `agy -p ... --output-format json --print-timeout 180s --dangerously-skip-permissions` (preferring `gemini-4-hydrogen-low` when available).
  - Handles quota/rate-limit errors automatically by sleeping 15 minutes (`QUOTA_WAIT_SECONDS = 900`) up to 24 retries before exiting with code `2` so it can be resumed later.
  - Appends to `verification_progress.jsonl` and updates `VERIFICATION_REPORT.md` after every file.

### Latest Verification Results
From [`VERIFICATION_REPORT.md`](../VERIFICATION_REPORT.md) (backed by [`verification_progress.jsonl`](../verification_progress.jsonl)):
- **Model**: `gemini-4-hydrogen-low`
- **Total Verified**: **197** files
- **PASS**: **177**
- **FIXED**: **20**
- **NEEDS_HUMAN_REVIEW**: **0**

To re-verify a specific file, remove its entry from `verification_progress.jsonl` and re-run either verification script.

---

## 2. Contest-Day Utilities (`contest/`)

| File | Purpose |
| :--- | :--- |
| [`contest/setup.txt`](../contest/setup.txt) | VS Code `tasks.json` (compile + 1s timeout with `input.txt`/`output.txt`), `keybindings.json` (`ctrl+shift+x`), bash aliases (`ulimit -s unlimited`, `cdg`, `cds`), workspace prep (`a..m.cpp`), and inline bash stress-test loop. |
| [`contest/stress.sh`](../contest/stress.sh) | Infinite stress-testing loop comparing `./bf` vs `./code` on `./gen` output using `diff -w`, sending a desktop notification (`notify-send`) on mismatch. |
| [`contest/troubleshoot.txt`](../contest/troubleshoot.txt) | Structured contest debugging checklist covering Pre-submit, WA, RTE, TLE, and MLE. |

# Verification & Contest Utilities

---

## 1. Codebook Verification (`icpc-verifier`)

- **[`.agents/agents/icpc-verifier.md`](../.agents/agents/icpc-verifier.md)**: Custom subagent definition for auditing a single codebook file in an isolated temp directory (`/tmp/icpc_test/<name>/`, deleted afterward):
  - **Code files**: Checks for UB, signed 32-bit overflow, precision errors, and edge cases (`N=0`, `N=1`, negatives, duplicates, disconnected graphs). Compiles with `g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address,undefined` and runs ≥ 1,000 randomized + edge-case tests against a brute-force oracle. Fixes bugs compactly in place and re-tests until 100% pass.
  - **Math / notes files**: Runs Python (`sympy` or brute-force enumeration) to verify identities, recurrences, signs, indices, and preconditions.
  - Returns one of three verdicts: `PASS`, `FIXED`, or `NEEDS_HUMAN_REVIEW`.

### Completed Audit Summary
All **197** topic files across `codes/`, `maths/`, `contest/`, and `documents/` were verified in an automated pass (**177 `PASS`**, **20 `FIXED`**, **0 `NEEDS_HUMAN_REVIEW`**). The batch runner scripts and log files have since been cleaned up; invoke the `icpc-verifier` subagent directly on individual files whenever adding or editing templates.

---

## 2. Contest-Day Utilities (`contest/`)

| File | Purpose |
| :--- | :--- |
| [`contest/setup.txt`](../contest/setup.txt) | VS Code `tasks.json` (compile + 1s timeout with `input.txt`/`output.txt`), `keybindings.json` (`ctrl+shift+x`), bash aliases (`ulimit -s unlimited`, `cdg`, `cds`), workspace prep (`a..m.cpp`), and inline bash stress-test loop. |
| [`contest/stress.sh`](../contest/stress.sh) | Infinite stress-testing loop comparing `./bf` vs `./code` on `./gen` output using `diff -w`, sending a desktop notification (`notify-send`) on mismatch. |
| [`contest/troubleshoot.txt`](../contest/troubleshoot.txt) | Structured contest debugging checklist covering Pre-submit, WA, RTE, TLE, and MLE. |

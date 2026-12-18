#!/usr/bin/env python3
import json, re, shutil, subprocess, sys, time
from pathlib import Path

TARGET_DIRS = ["codes", "maths", "contest", "documents"]
VALID_EXTS = {".cpp", ".cc", ".cxx", ".c", ".h", ".hpp", ".py", ".typ", ".tex", ".md", ".txt"}
PROGRESS_FILE = Path("verification_progress.jsonl")
REPORT_FILE = Path("VERIFICATION_REPORT.md")
QUOTA_WAIT_SECONDS = 900   # Sleep 15 min on quota/rate limit
MAX_QUOTA_RETRIES = 24     # Wait up to 6 hours for 5-hour rolling reset

QUOTA_RE = re.compile(
    r"(quota|rate.?limit|usage.?limit|limit exceeded|resource.?exhausted|429|too many requests|try again later)",
    re.IGNORECASE,
)

def pick_model_args():
    try:
        out = subprocess.run(
            ["agy", "models"], capture_output=True, text=True, stdin=subprocess.DEVNULL, timeout=30
        ).stdout
        if re.search(r"\bgemini-4-hydrogen-low\b", out):
            return ["--model", "gemini-4-hydrogen-low"]
        if re.search(r"\bgemini-4-hydrogen\b", out):
            return ["--model", "gemini-4-hydrogen", "--effort", "low"]
    except Exception:
        pass
    return ["--effort", "low"]

def discover_files():
    files = []
    for d in TARGET_DIRS:
        p = Path(d)
        if not p.exists():
            continue
        for f in sorted(p.rglob("*")):
            if f.is_file() and not any(part.startswith(".") for part in f.parts):
                if f.suffix.lower() in VALID_EXTS:
                    files.append(f.as_posix())
    return files

def load_done():
    records = {}
    if PROGRESS_FILE.exists():
        for line in PROGRESS_FILE.read_text(encoding="utf-8").splitlines():
            if not line.strip():
                continue
            try:
                rec = json.loads(line)
                if isinstance(rec, dict) and rec.get("file"):
                    records[rec["file"]] = rec
            except json.JSONDecodeError:
                pass
    return records

def write_report(records):
    counts = {"PASS": 0, "FIXED": 0, "NEEDS_HUMAN_REVIEW": 0}
    for r in records.values():
        st = r.get("status", "NEEDS_HUMAN_REVIEW")
        counts[st] = counts.get(st, 0) + 1
    lines = [
        "# ICPC Codebook Verification Report\n",
        f"- **Total Verified:** {len(records)}",
        f"- **PASS:** {counts['PASS']} | **FIXED:** {counts['FIXED']} | **NEEDS_HUMAN_REVIEW:** {counts['NEEDS_HUMAN_REVIEW']}\n",
        "| File | Status | Tokens | Summary |",
        "|---|---|---:|---|",
    ]
    for f in sorted(records):
        r = records[f]
        summary = str(r.get("summary", "")).replace("\n", " ").replace("|", "\\|")[:220]
        lines.append(f"| `{f}` | **{r.get('status')}** | {r.get('tokens', '-')} | {summary} |")
    REPORT_FILE.write_text("\n".join(lines) + "\n", encoding="utf-8")

def parse_verdict(text):
    m = re.search(r"VERDICT\s*:\s*(NEEDS_HUMAN_REVIEW|FIXED|PASS)\b", text, re.IGNORECASE)
    if m:
        return m.group(1).upper()
    m = re.search(r"\b(NEEDS_HUMAN_REVIEW|FIXED|PASS)\b", text)
    return m.group(1) if m else "NEEDS_HUMAN_REVIEW"

def extract_summary(text):
    lines = [ln.strip() for ln in text.splitlines() if ln.strip()]
    for ln in reversed(lines):
        if "VERDICT" in ln.upper():
            return ln
    return lines[-1] if lines else "No output"

def verify_one(filepath, idx, model_args):
    tmp_dir = f"/tmp/icpc_test/{idx}"
    prompt = (
        f"Audit ONLY the single ICPC codebook file `{filepath}`. "
        "Do NOT read or search unrelated files in the repo to save tokens. "
        "If it contains code (including code inside Typst .typ): check for UB, 32-bit overflow, precision issues, and corner cases (N=0, N=1, negatives, duplicates, disconnected graphs). "
        f"Compile a temporary test harness in `{tmp_dir}` with `g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address,undefined` and run it with `timeout 10s` against a brute-force oracle on 500-1000 randomized + edge-case tests. "
        f"If it contains math/formulas/notes: run a quick Python script (sympy or brute-force) in `{tmp_dir}` to verify identities, signs, indices, and edge constraints. "
        f"If any bug is found, fix `{filepath}` cleanly while keeping it compact for ICPC printing and preserving valid Typst syntax if `.typ`, then re-run tests until 100% pass. "
        f"Delete `{tmp_dir}` when done. "
        "End your final message with one line: VERDICT: PASS | FIXED | NEEDS_HUMAN_REVIEW followed by a 1-2 sentence summary."
    )
    cmd = [
        "agy", "-p", prompt,
        "--output-format", "json",
        "--print-timeout", "180s",
        "--dangerously-skip-permissions",
        *model_args,
    ]

    for attempt in range(1, MAX_QUOTA_RETRIES + 1):
        try:
            proc = subprocess.run(
                cmd, capture_output=True, text=True, stdin=subprocess.DEVNULL, timeout=240
            )
        except subprocess.TimeoutExpired:
            shutil.rmtree(tmp_dir, ignore_errors=True)
            return {
                "file": filepath,
                "status": "NEEDS_HUMAN_REVIEW",
                "tokens": 0,
                "summary": "Timed out after 240s.",
            }

        raw = (proc.stdout or "").strip()
        err = (proc.stderr or "").strip()
        data = {}
        if raw:
            for candidate in (raw, raw.splitlines()[-1]):
                try:
                    parsed = json.loads(candidate)
                    if isinstance(parsed, dict):
                        data = parsed
                        break
                except json.JSONDecodeError:
                    pass

        error_text = f"{data.get('error', '')} {err} {raw if not data else ''}"
        is_err = proc.returncode != 0 or data.get("status") == "ERROR" or bool(data.get("error"))

        if is_err and (proc.returncode == 3 or QUOTA_RE.search(error_text)):
            ts = time.strftime("%H:%M:%S")
            print(f"[{ts}] Quota hit on {filepath} (attempt {attempt}/{MAX_QUOTA_RETRIES}). Sleeping 15m...", flush=True)
            time.sleep(QUOTA_WAIT_SECONDS)
            continue

        shutil.rmtree(tmp_dir, ignore_errors=True)

        if is_err:
            return {
                "file": filepath,
                "status": "NEEDS_HUMAN_REVIEW",
                "tokens": (data.get("usage") or {}).get("total_tokens", 0),
                "summary": f"CLI error (code {proc.returncode}): {error_text[:200]}",
            }

        resp = data.get("response", raw)
        return {
            "file": filepath,
            "status": parse_verdict(resp),
            "tokens": (data.get("usage") or {}).get("total_tokens", 0),
            "summary": extract_summary(resp),
        }

    shutil.rmtree(tmp_dir, ignore_errors=True)
    return {
        "file": filepath,
        "status": "NEEDS_HUMAN_REVIEW",
        "tokens": 0,
        "summary": "Exceeded quota retry window (likely weekly limit reached).",
    }

def main():
    model_args = pick_model_args()
    all_files = discover_files()
    done = load_done()
    todo = [f for f in all_files if f not in done]

    print(f"Model args: {model_args}", flush=True)
    print(f"Found {len(all_files)} files | Done: {len(done)} | Remaining: {len(todo)}", flush=True)

    for idx, f in enumerate(todo, 1):
        print(f"[{idx}/{len(todo)}] Verifying {f} ...", flush=True)
        rec = verify_one(f, idx, model_args)
        done[f] = rec
        with PROGRESS_FILE.open("a", encoding="utf-8") as fp:
            fp.write(json.dumps(rec) + "\n")
        write_report(done)
        print(f"  -> {rec['status']} ({rec['tokens']} tokens)", flush=True)
        if "weekly limit" in rec.get("summary", "").lower():
            print("Stopped early due to prolonged quota lockout. Re-run python3 scripts/overnight_verify.py later to resume.", flush=True)
            sys.exit(2)

    print("ALL DONE! Open VERIFICATION_REPORT.md and run `git diff`.", flush=True)

if __name__ == "__main__":
    main()

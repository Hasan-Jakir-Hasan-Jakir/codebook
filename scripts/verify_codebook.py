"""Dynamic workflow to verify ICPC codebook topic files using icpc-verifier.

Discovers topic files in codes/, maths/, contest/, and documents/, skips
already-verified files recorded in verification_progress.jsonl, runs up to
5 parallel icpc-verifier workers, appends each JSON verdict immediately upon
completion, and regenerates VERIFICATION_REPORT.md at the end.

Optional Args:
    limit (int | None): Max number of unverified files to process in this run.
        Defaults to 5 (pilot batch). Pass 0 or None to process all remaining.
    max_workers (int): Parallel worker cap (clamped to 1..5, default 5).
    agent_type (str): Agent type name to run (defaults to "icpc-verifier").
"""

import asyncio
import json
import os
import re
from datetime import datetime, timezone
from pathlib import Path

TARGET_DIRS = ("codes", "maths", "contest", "documents")
SKIP_DIRS = {"assets", "control", "styles", ".git", ".agents", "scripts"}
SKIP_FILES = {"VERIFICATION_REPORT.md", "verification_progress.jsonl"}
PROGRESS_FILENAME = "verification_progress.jsonl"
REPORT_FILENAME = "VERIFICATION_REPORT.md"

VERDICT_SCHEMA = {
    "type": "object",
    "properties": {
        "file": {"type": "string"},
        "status": {
            "type": "string",
            "enum": ["PASS", "FIXED", "NEEDS_HUMAN_REVIEW"],
        },
        "bugs_found": {
            "type": "array",
            "items": {"type": "string"},
        },
        "test_summary": {"type": "string"},
    },
    "required": ["file", "status", "bugs_found", "test_summary"],
}


def discover_topic_files(root: Path) -> list[str]:
    discovered: list[str] = []
    for top in TARGET_DIRS:
        base = root / top
        if not base.is_dir():
            continue
        for dirpath, dirnames, filenames in os.walk(base):
            dirnames[:] = sorted(
                d for d in dirnames if d not in SKIP_DIRS
            )
            for fname in sorted(filenames):
                if fname in SKIP_FILES:
                    continue
                full = Path(dirpath) / fname
                rel = full.relative_to(root).as_posix()
                parts = rel.split("/")
                if any(part in SKIP_DIRS for part in parts[:-1]):
                    continue
                discovered.append(rel)
    discovered.sort()
    return discovered


def load_progress(progress_path: Path) -> list[dict]:
    records: list[dict] = []
    if not progress_path.exists():
        return records
    with progress_path.open("r", encoding="utf-8") as fh:
        for lineno, raw_line in enumerate(fh, start=1):
            line = raw_line.strip()
            if not line:
                continue
            try:
                obj = json.loads(line)
                if isinstance(obj, dict) and isinstance(obj.get("file"), str):
                    records.append(obj)
            except json.JSONDecodeError as exc:
                log(f"Warning: skipping malformed JSONL line {lineno}: {exc}")
    return records


def append_verdict(progress_path: Path, verdict: dict) -> None:
    with progress_path.open("a", encoding="utf-8") as fh:
        fh.write(json.dumps(verdict, ensure_ascii=False) + "\n")
        fh.flush()
        os.fsync(fh.fileno())


def sanitize_filename(rel_path: str) -> str:
    return re.sub(r"[^A-Za-z0-9._-]+", "_", rel_path).strip("_")


def build_prompt(root: Path, rel_path: str) -> str:
    abs_path = (root / rel_path).as_posix()
    tmp_dir = f"/tmp/icpc_test/{sanitize_filename(rel_path)}"
    is_typst = rel_path.lower().endswith(".typ")

    typst_clause = (
        "\n- **Typst file (`.typ`)**: Carefully verify any embedded code blocks, "
        "algorithms, formulas, and mathematical identities inside the document while "
        "strictly preserving valid Typst syntax, markup, and formatting."
        if is_typst
        else ""
    )

    return f"""Verify the single ICPC codebook topic file: `{rel_path}`
Absolute path: `{abs_path}`
Workspace root: `{root.as_posix()}`
Unique temporary directory for this run: `{tmp_dir}`

Instructions:
1. Follow your `icpc-verifier` methodology strictly (do NOT trust visual inspection alone).
2. Create and use ONLY `{tmp_dir}` for all temporary harnesses, binaries, and scripts so parallel workers never collide, and delete `{tmp_dir}` before finishing.
3. Scope of edits:
   - You may ONLY edit `{rel_path}` if you find and fix a real bug (keeping code compact for ICPC printing).
   - Do NOT modify any other file in the repository (never edit other topic files, `verification_progress.jsonl`, or `VERIFICATION_REPORT.md`).
4. Codebook conventions:
   - Many C++ snippets in `codes/` assume macros/typedefs from `codes/template.cpp` (e.g., `rep`, `sz`, `all`, `vi`, `ll`, `pii`). Copy or include whatever minimal preamble is needed into your temporary test harness in `{tmp_dir}`.
   - If a snippet has `#include "Foo.h"` for a sibling KACTL header, check whether `codes/Foo.cpp` exists and copy/alias it into `{tmp_dir}` for compilation without modifying the codebook unless the `#include` itself is a bug.{typst_clause}
5. For C++ files: compile with `g++ -std=c++20 -O2 -Wall -Wextra -fsanitize=address,undefined` and run a brute-force oracle + randomized stress test (>= 1,000 tests plus corner cases). For math/notes/scripts/config files: run Python (`sympy` or brute-force) or shell validation checks as appropriate.
6. When done, call `finish` with a JSON object containing:
   - `file`: `"{rel_path}"`
   - `status`: `"PASS"`, `"FIXED"`, or `"NEEDS_HUMAN_REVIEW"`
   - `bugs_found`: list of exact bug descriptions found/fixed (empty list `[]` if none)
   - `test_summary`: concise summary of compiler flags, tests/oracles/checks run, and edge cases covered
"""


def md_escape(text: str) -> str:
    return text.replace("|", "\\|").replace("\r\n", " ").replace("\n", " ").strip()


def regenerate_report(
    report_path: Path,
    progress_path: Path,
    all_files: list[str],
) -> dict:
    records = load_progress(progress_path)
    latest_by_file: dict[str, dict] = {}
    for rec in records:
        latest_by_file[rec["file"]] = rec

    ordered = [latest_by_file[f] for f in sorted(latest_by_file)]
    counts = {"PASS": 0, "FIXED": 0, "NEEDS_HUMAN_REVIEW": 0}
    for rec in ordered:
        st = rec.get("status", "NEEDS_HUMAN_REVIEW")
        counts[st] = counts.get(st, 0) + 1

    total_files = len(all_files)
    verified_count = sum(1 for f in all_files if f in latest_by_file)
    remaining_count = total_files - verified_count
    timestamp = datetime.now(timezone.utc).strftime("%Y-%m-%d %H:%M:%S UTC")

    lines: list[str] = [
        "# ICPC Codebook Verification Report",
        "",
        f"_Last regenerated: {timestamp}_",
        "",
        "## Summary",
        "",
        "| Metric | Count |",
        "| --- | ---: |",
        f"| Total topic files discovered | {total_files} |",
        f"| Verified files | {verified_count} |",
        f"| Remaining unverified files | {remaining_count} |",
        f"| PASS | {counts.get('PASS', 0)} |",
        f"| FIXED | {counts.get('FIXED', 0)} |",
        f"| NEEDS_HUMAN_REVIEW | {counts.get('NEEDS_HUMAN_REVIEW', 0)} |",
        "",
    ]

    needs_review = [r for r in ordered if r.get("status") == "NEEDS_HUMAN_REVIEW"]
    if needs_review:
        lines.extend(["## Needs Human Review", ""])
        for rec in needs_review:
            lines.append(f"### `{rec['file']}`")
            bugs = rec.get("bugs_found") or []
            if bugs:
                for b in bugs:
                    lines.append(f"- {b}")
            else:
                lines.append("- Flagged for human review (see test summary).")
            lines.append(f"- **Tests**: {rec.get('test_summary', '')}")
            lines.append("")

    fixed_items = [r for r in ordered if r.get("status") == "FIXED"]
    if fixed_items:
        lines.extend(["## Fixed Files", ""])
        for rec in fixed_items:
            lines.append(f"### `{rec['file']}`")
            bugs = rec.get("bugs_found") or []
            for b in bugs:
                lines.append(f"- {b}")
            lines.append(f"- **Tests**: {rec.get('test_summary', '')}")
            lines.append("")

    lines.extend([
        "## All Verified Files",
        "",
        "| File | Status | Bugs Found | Test Summary |",
        "| --- | --- | --- | --- |",
    ])
    for rec in ordered:
        bugs = rec.get("bugs_found") or []
        bugs_cell = "; ".join(bugs) if bugs else "None"
        lines.append(
            f"| `{md_escape(rec['file'])}` "
            f"| **{md_escape(str(rec.get('status', '')))}** "
            f"| {md_escape(bugs_cell)} "
            f"| {md_escape(str(rec.get('test_summary', '')))} |"
        )
    lines.append("")

    report_path.write_text("\n".join(lines), encoding="utf-8")
    return {
        "total_files": total_files,
        "verified": verified_count,
        "remaining": remaining_count,
        "counts": counts,
    }


try:
    cfg = args or {}
except NameError:
    cfg = {}
raw_limit = cfg.get("limit", 5)
limit = None if raw_limit in (None, 0) else int(raw_limit)
max_workers = max(1, min(int(cfg.get("max_workers", 5)), 5))
agent_type = str(cfg.get("agent_type") or "icpc-verifier")

workspace_root = Path(WORKSPACES[0]) if WORKSPACES else Path.cwd()
progress_path = workspace_root / PROGRESS_FILENAME
report_path = workspace_root / REPORT_FILENAME

phase("Discover")
all_files = discover_topic_files(workspace_root)
existing_records = load_progress(progress_path)
verified_set = {rec["file"] for rec in existing_records}
unverified = [f for f in all_files if f not in verified_set]
batch = unverified[:limit] if limit is not None else unverified

log(
    f"Discovered {len(all_files)} topic files "
    f"({len(verified_set)} already verified, {len(unverified)} unverified)."
)
log(f"Selected {len(batch)} file(s) for this run (max_workers={max_workers}): {batch}")

phase("Verify")
sem = asyncio.Semaphore(max_workers)
write_lock = asyncio.Lock()
run_results: list[dict] = []
run_errors: list[dict] = []


async def verify_one(rel_path: str) -> dict:
    async with sem:
        log(f"Starting verification: {rel_path}")
        try:
            raw = await agent(
                build_prompt(workspace_root, rel_path),
                schema=VERDICT_SCHEMA,
                role=f"Verify {rel_path}",
                type_name=agent_type,
                workspace="inherit",
            )
            verdict = {
                "file": rel_path,
                "status": raw["status"],
                "bugs_found": [str(b) for b in (raw.get("bugs_found") or [])],
                "test_summary": str(raw.get("test_summary") or "").strip(),
            }
            async with write_lock:
                append_verdict(progress_path, verdict)
            log(
                f"Finished {rel_path}: {verdict['status']} "
                f"(bugs={len(verdict['bugs_found'])})"
            )
            return verdict
        except Exception as exc:
            log(f"ERROR verifying {rel_path}: {exc}")
            return {"file": rel_path, "error": str(exc)}


if batch:
    batch_outputs = await parallel(batch, verify_one)
    for item in batch_outputs:
        if "error" in item:
            run_errors.append(item)
        else:
            run_results.append(item)
else:
    log("No unverified files left to process.")

phase("Report")
summary = regenerate_report(report_path, progress_path, all_files)
log(
    f"Regenerated {REPORT_FILENAME}: "
    f"{summary['verified']}/{summary['total_files']} verified "
    f"(PASS={summary['counts']['PASS']}, "
    f"FIXED={summary['counts']['FIXED']}, "
    f"NEEDS_HUMAN_REVIEW={summary['counts']['NEEDS_HUMAN_REVIEW']})."
)

print(
    json.dumps(
        {
            "batch_completed": len(run_results),
            "batch_errors": run_errors,
            "verdicts": run_results,
            "summary": summary,
        },
        indent=2,
        ensure_ascii=False,
    )
)

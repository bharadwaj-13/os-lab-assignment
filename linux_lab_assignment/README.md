# Linux Systems Programming Lab

This repository contains solutions for a 5-part Linux/OS lab assignment
covering shell scripting, process management (fork/signals), low-level file
system calls, log-monitoring pipelines, and vi crash recovery.

## Structure

| Folder | Topic |
|---|---|
| `Question1/` | Shell script: duplicate submission detection, backup, reporting |
| `Question2/` | C program: fork(), zombie prevention, signal-based termination |
| `Question3/` | C program: file processing with open/read/write/lseek/close |
| `Question4/` | Log monitoring pipeline: tail, grep, tee, /dev/null |
| `Question5/` | Written evaluation of vi crash-recovery mechanisms |

Each folder contains:
- The source file(s) (`.sh` / `.c` / `.md`)
- `explanation.md` (or `commands_and_explanations.md`) — every command listed
  with 1-2 sentences explaining what it does and what was observed
- A `screenshots/` folder — add your terminal screenshots here (one per
  numbered step in the explanation file)
- Any output files generated when you actually run the commands
  (e.g. `report.txt`, `errors.log`, `employees.dat`, `error_report.txt`)

## How to reproduce

See `SETUP_INSTRUCTIONS.md` in the repo root for the exact step-by-step
process used to set this up and run every question.

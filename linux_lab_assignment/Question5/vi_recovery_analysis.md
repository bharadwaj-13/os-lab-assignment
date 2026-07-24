# Question 5: vi/vim Crash Recovery Analysis

## Scenario
A developer is editing a critical configuration file in `vi` when the system
crashes before the file is saved. What recovery options exist, and which is
most reliable?

## The five mechanisms compared

| Mechanism | What it is | Survives a crash? | Why / why not |
|---|---|---|---|
| **Swap file** (`.filename.swp`) | A file vim continuously writes to disk in the background, containing the buffer's current state and a change log | **Yes** | It lives on disk, updated periodically and on many keystrokes/events, independent of whether you ever ran `:w`. This is the only mechanism designed specifically for crash recovery. |
| **Undo history** | In-memory tree of changes for the `u` / `Ctrl-r` commands | **No** (unless `undofile`/`undodir` persistent undo is explicitly enabled) | By default undo history exists only in the editor's process memory. When the process is killed by a crash, that memory is gone. |
| **Registers** (yank/delete buffers, e.g. `"a`, unnamed `"`) | In-memory clipboard-like storage for cut/copied text | **No** | Same as undo history — pure RAM, no default disk persistence. |
| **Backup files** (`~` files, e.g. `filename~`) | A copy of the file *as it was before the current save*, made only if the `backup`/`writebackup` option is on and only at the moment of `:w` | **Partially** | Protects the *previous saved version*, not unsaved edits made after the last save. Useless here since the crash happened *before* any save. |
| **Auto-recovery (`vim -r`)** | vim's built-in feature that detects a leftover swap file on the next launch and offers to reconstruct the buffer from it | **Yes** | This is the mechanism, not a separate data source — it is literally "read the swap file back in." It only works because the swap file exists. |

## Why the swap file is the answer

The key distinction is **when the data is written to disk**:

- Undo history and registers are purely in-memory (RSS of the `vim` process). A crash (power loss, kernel panic, `kill -9`, VM/container restart) wipes RAM, so these are gone with no default persistence.
- Backup files (`~`) are only created/refreshed at explicit save time, so if the crash happens mid-edit *before* a single `:w`, the backup file (if any existed at all) only reflects an older revision — not the lost work.
- The **swap file** is the only mechanism vim writes to disk continuously *during editing*, specifically so that unsaved work can be reconstructed later. That is precisely the failure mode described in the scenario (crash before save).

Auto-recovery (`vim -r`) is not a separate/competing mechanism — it is the *retrieval procedure* for the swap file. So in practice "swap file" and "auto-recovery" are two halves of the same solution: the swap file is the data, `-r` is the tool that reads it back.

## Most reliable recovery strategy

**Recover from the swap file using vim's auto-recovery.**

```bash
# 1. Re-open the file normally; vim detects the leftover swap file
#    and prints a warning ("swap file ... already exists").
vim config.conf

# 2. At the recovery prompt choose (R)ecover, or run recovery directly:
vim -r config.conf

# 3. Compare the recovered buffer with the on-disk file, then save:
:w config.conf.recovered
```

### Justification
1. It is the only one of the five mechanisms whose data is actually persisted to disk *before* the crash occurs, which is the exact condition described (crash before save).
2. It requires no prior special configuration (unlike persistent undo, which must be turned on ahead of time via `set undofile`).
3. It is built into vim/vi by default (`updatecount` / `updatetime` control how often the swap file is flushed, but the mechanism is always on unless `-n`/`noswapfile` was used).

### Recommended supplementary practice
Since swap-file recovery only reconstructs the buffer up to the last swap-file flush, a defense-in-depth approach for genuinely critical files should also:
- Enable persistent undo (`set undofile`, `set undodir=~/.vim/undodir`) so undo history itself survives restarts.
- Enable `set backup` with a dedicated `backupdir` so previous saved revisions are always kept.
- Save frequently (`:w`) during long edits of critical configuration files, since no recovery mechanism is a substitute for regular saving.

## Live demo (see commands.txt / screenshots in this folder)
This folder includes a demonstration: opening a file in vim, making unsaved
edits, force-killing the vim process (simulating a crash) instead of
quitting normally, then reopening the file to show the swap-file recovery
prompt and using `vim -r` to recover the lost edits.

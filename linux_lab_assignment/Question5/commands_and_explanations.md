# Question 5 — Live Demo Commands

Since this question is conceptual, `vi_recovery_analysis.md` contains the full
written evaluation. Run the demo below on **your own machine** (any Linux/WSL/Mac
terminal with `vi`/`vim` installed) to generate real screenshots showing the
recovery working end-to-end.

### Step 1 — Create the critical config file
```bash
echo "server_name=production-01
port=8080
max_connections=100" > config.conf
cat config.conf
```
**Explanation:** Creates a baseline file we'll pretend is a critical, already-saved
configuration file.

### Step 2 — Open it in vi and make UNSAVED edits, then simulate a crash
```bash
vi config.conf
```
Inside vi:
1. Press `i` to enter insert mode.
2. Add a line: `max_connections=500` (simulating an important unsaved change).
3. Press `Esc`.
4. **Do NOT save.** Instead, open a second terminal and force-kill the vi process
   to simulate a system crash:
```bash
ps aux | grep vi
kill -9 <PID_OF_VI>
```
**Explanation:** `kill -9` (SIGKILL) cannot be caught or ignored, so vi has no
chance to run its normal cleanup — this faithfully simulates a real crash/power
loss rather than a graceful `:q`.

### Step 3 — Confirm the swap file survived
```bash
ls -la .config.conf.swp
```
**Explanation:** The swap file is still on disk because vi writes it continuously
during editing, independent of whether `:w` was ever run — this is the artifact
that makes recovery possible.

### Step 4 — Reopen the file normally and observe vi's recovery prompt
```bash
vi config.conf
```
**Explanation:** vi detects the leftover swap file and displays a recovery
warning/menu (e.g. "ATTENTION: Found a swap file..."), offering options including
`(R)ecover`.

### Step 5 — Recover using vim's built-in recovery mode
```bash
vim -r config.conf
```
**Explanation:** This reconstructs the buffer from the swap file, restoring the
unsaved `max_connections=500` line even though it was never written to
`config.conf` before the crash.

### Step 6 — Save the recovered content and clean up the swap file
```bash
:w
:q
rm .config.conf.swp
```
**Explanation:** Once recovery is confirmed and the file is safely saved, the
now-unneeded swap file should be removed so vi doesn't keep warning about it on
future opens.

Take a screenshot of the recovery prompt in Step 4 and the recovered file content
in Step 5/6 — these are the most important screenshots for this question.

# Question 4 — Explanation Log

Run these inside `Question4/` and paste your real output/screenshots under each step.

### Step 1 — Make the script executable
```bash
chmod +x monitor.sh
```
**Explanation:** Grants execute permission so the monitoring pipeline can be
launched directly.

### Step 2 — Start the monitor (in one terminal / tab)
```bash
./monitor.sh
```
**Explanation:** This starts `tail -f app.log` watching the log file
continuously; nothing appears yet because the log is empty, which is expected —
the tool is now "live."

### Step 3 — In a second terminal, append log lines while the monitor is running
```bash
echo "$(date) INFO Server started" >> app.log
echo "$(date) ERROR Database connection failed" >> app.log
echo "$(date) INFO Handling request" >> app.log
echo "$(date) ERROR Disk full on /var" >> app.log
```
**Explanation:** Simulates a live application writing to its log file; only the
two `ERROR` lines should instantly appear in the first terminal, because `grep`
filtered out the `INFO` lines.

### Step 4 — Stop the monitor and check the report file
```bash
# Ctrl+C in the first terminal, then:
cat error_report.txt
```
**Explanation:** Confirms that both `ERROR` lines were durably saved to
`error_report.txt` via `tee -a`, independent of what scrolled past on screen —
this is the "separate report file" requirement.

---

## Why this pipeline is efficient

- **`tail -f`**: Instead of re-reading the whole file repeatedly (polling), `tail -f`
  uses the kernel to be notified of new bytes appended to the file, so it reacts
  to new log lines with near-zero delay and near-zero CPU cost while idle.
- **Pipe (`|`)**: Streams `tail`'s output directly into `grep`'s input in memory,
  without ever creating an intermediate temp file — each new line flows through the
  pipeline as soon as it's written.
- **`grep --line-buffered "ERROR"`**: Filters the stream down to only the lines
  that matter. `--line-buffered` is essential here — without it, `grep` block-buffers
  its output when writing to a pipe (rather than a terminal), which would delay
  real-time delivery to `tee` by seconds until a full buffer fills.
- **`tee -a error_report.txt`**: Duplicates the filtered stream to two destinations
  at once — the terminal (real-time visibility) and the report file (`-a` appends,
  so history isn't lost between runs) — without needing two separate commands.
- **`2>/dev/null`**: Discards `tail`'s stderr (e.g. harmless "file truncated"
  notices) so only meaningful ERROR-related output reaches the user, keeping the
  terminal free of noise ("suppress unnecessary output").

Overall, this pipeline processes the log **incrementally and in real time**, using
O(1) memory relative to log size (it never loads the whole file), and cleanly
separates "what to show now" from "what to keep as a permanent record."

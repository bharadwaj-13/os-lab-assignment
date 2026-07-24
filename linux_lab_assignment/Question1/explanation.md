# Question 1 — Explanation Log

Run these commands **in this order** inside `Question1/` and paste your real
terminal output under each one (replacing the samples). Take one screenshot
per numbered step.

---

### Step 1 — Create a test submissions folder with some duplicates
```bash
mkdir -p submissions
echo "print('hello world')" > submissions/alice_hw1.py
cp submissions/alice_hw1.py submissions/bob_hw1.py      # exact duplicate of alice's
echo "print('different code')" > submissions/carol_hw1.py
cp submissions/alice_hw1.py submissions/dave_hw1.py     # another duplicate of alice's
echo "x = 42" > submissions/eve_hw1.py
```
**Explanation:** This creates 5 sample submissions where `bob` and `dave` are byte-for-byte
copies of `alice`'s file, simulating students who copied each other's work, so the
script has real duplicates to detect.

### Step 2 — Make the script executable
```bash
chmod +x dedupe_backup.sh
```
**Explanation:** Linux files are not executable by default; `chmod +x` adds the
execute permission bit so the script can be run directly with `./dedupe_backup.sh`.

### Step 3 — Run the script
```bash
./dedupe_backup.sh
```
**Explanation:** This executes the deduplication pipeline: it hashes every file with
`md5sum`, compares hashes to detect duplicates, copies unique files into `backup/`,
and logs every action/error using output redirection (`>>`).

### Step 4 — View the report
```bash
cat report.txt
```
**Explanation:** `report.txt` lists which files were flagged as duplicates and shows
the final counts (processed/duplicate/backed-up), because every stage of the script
appended its summary lines to this file with `>>`.

### Step 5 — View the errors log
```bash
cat errors.log
```
**Explanation:** All `stderr` output and manually-logged warnings (e.g. skipping a
sub-directory) were redirected here with `2>>` and `>>`, keeping error diagnostics
completely separate from the main report so the report stays clean and readable.

### Step 6 — Verify the backup folder
```bash
ls -l backup/
```
**Explanation:** Only unique files (`alice`, `carol`, `eve`) should appear here —
`bob` and `dave` were correctly excluded because `cp` was only called on first-seen
hashes.

---

## Key command/technique justification

- **`md5sum`**: Computes a content hash so duplicates are detected by *content*, not
  filename — two files with different names but identical contents are still caught.
- **`>` vs `>>`**: `>` is used once at the start of a run to clear old report/error
  files (fresh run each time); `>>` is used afterward so multiple lines accumulate
  in the same file instead of overwriting each other.
- **`2>>`**: Redirects only *stderr* (file descriptor 2) into the error log while
  leaving normal stdout untouched, cleanly separating "what happened" from "what
  went wrong."
- **`cp`**: Chosen over `mv` because the original submissions must remain untouched
  in `submissions/` — only unique files are *copied* into `backup/`.
- **`grep -m1 "^$hash "`**: Searches the running hash list for a prior match; `-m1`
  stops at the first hit for efficiency once a duplicate is confirmed.
- **`$?`**: Captures the exit status of the preceding `cp` command to confirm the
  backup actually succeeded before incrementing the backup counter.



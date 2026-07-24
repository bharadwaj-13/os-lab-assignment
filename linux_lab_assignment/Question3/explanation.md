# Question 3 — Explanation Log

Run these inside `Question3/` and paste your real output/screenshots under each step.

### Step 1 — Compile
```bash
gcc -o employee_records employee_records.c
```
**Explanation:** Builds the utility, which uses only the low-level POSIX system
calls `open`, `read`, `write`, `lseek`, `close` (no `fopen`/`fprintf`), as required
for direct, unbuffered control over the file.

### Step 2 — Run it
```bash
./employee_records
```
**Explanation:** This creates `employees.dat`, writes 5 fixed-size employee
records, retrieves record #2, updates only that record in place (a "raise"),
retrieves it again to prove the update worked, retrieves record #4 directly, and
finally attempts an out-of-range record to show the error-handling path.

### Step 3 — Inspect the file on disk
```bash
ls -l employees.dat
xxd employees.dat | head -20
```
**Explanation:** Confirms the file size equals `5 * sizeof(struct Employee)` bytes
exactly, proving records are stored as fixed-size binary blocks rather than
variable-length text — this is what makes direct offset math with `lseek` possible.

---

## How each system call contributes

- **`open()`**: Obtains a file descriptor with explicit flags (`O_CREAT`,
  `O_WRONLY`, `O_TRUNC`, `O_RDONLY`) and permission bits (`0644`), giving fine-grained
  control that library functions like `fopen` abstract away.
- **`write()`**: Writes the raw bytes of a `struct Employee` directly to the file at
  the current file offset — because every record is the same fixed size, records
  end up laid out back-to-back at predictable byte boundaries.
- **`lseek()`**: This is the key to efficient updates/retrieval. Instead of reading
  the whole file to find a record, `lseek(fd, record_num * sizeof(struct Employee), SEEK_SET)`
  jumps the file offset directly to the start of any record in O(1) time.
- **`read()`**: After seeking, reads exactly `sizeof(struct Employee)` bytes back
  into memory — retrieving any record "from any location" without scanning prior
  records.
- **`close()`**: Releases the file descriptor and ensures the kernel's buffers for
  that descriptor are properly released; called after every operation so file
  descriptors aren't leaked across the multiple open/close cycles used for create,
  update, and retrieve.

Because records are fixed-size, an update never needs to "rewrite the entire
file" — `lseek` + `write` overwrite just the target record's bytes in place, which
is both faster and safer (less data movement, smaller risk window) than the
read-modify-rewrite-whole-file approach a naive implementation might use.

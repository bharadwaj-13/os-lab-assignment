# Question 2 — Explanation Log

Run these inside `Question2/` and paste your real output/screenshots under each step.

### Step 1 — Compile
```bash
gcc -o child_manager child_manager.c
```
**Explanation:** Compiles the C source into an executable binary; no errors here
confirm the fork/signal/wait system calls used are syntactically and semantically
valid on this system.

### Step 2 — Run it
```bash
./child_manager
```
**Explanation:** The parent forks 4 children; three do short simulated "work" and
exit normally, while one (child #2) is deliberately made to hang, so we can observe
both the normal-exit path and the unresponsive/timeout path in one run.

### Step 3 — Confirm no zombies were left behind
```bash
ps aux | grep -i defunct
```
**Explanation:** `defunct` is how `ps` labels zombie processes; an empty result
confirms the `SIGCHLD` handler successfully reaped every child via `waitpid(WNOHANG)`
as soon as it exited, so none lingered in the zombie state.

---

## How process creation, waiting, and signal handling work together

1. **`fork()`** creates each child as a near-exact copy of the parent (own PID, own
   memory copy-on-write), letting the "server" hand off work without blocking its
   own control flow.
2. **Zombie prevention via `SIGCHLD` + `waitpid(..., WNOHANG)`**: When a child
   terminates, the kernel sends `SIGCHLD` to the parent. Our handler calls
   `waitpid` in a loop with `WNOHANG` (non-blocking) so it reaps *every* child that
   has exited so far without ever blocking the parent's monitoring loop. Without
   this step, exited children remain as zombie entries in the process table because
   their exit status hasn't been collected by the parent yet.
3. **Monitoring loop**: The parent tracks each child's start time and repeatedly
   checks elapsed time, which is how it detects a child has become "unresponsive"
   (still running past `TIMEOUT_SECONDS`).
4. **Signal-based termination**: `SIGTERM` is sent first, which gives a
   well-behaved process a chance to clean up; if it's still alive shortly after
   (truly unresponsive / ignoring the signal), `SIGKILL` is sent, which the kernel
   enforces unconditionally since `SIGKILL` cannot be caught, blocked, or ignored.

Together, `fork()` handles creation, the `SIGCHLD`/`waitpid` pair handles cleanup
(preventing zombies), and `kill()` with `SIGTERM`/`SIGKILL` handles enforcement
against runaway/unresponsive processes — mirroring how a real web server would
supervise worker processes.

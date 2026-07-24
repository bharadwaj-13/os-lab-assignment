/* ==========================================================
 * child_manager.c
 * Simulates a server spawning worker (child) processes.
 * - Uses fork() to create children.
 * - Uses a SIGCHLD handler + waitpid(WNOHANG) to reap children
 *   immediately when they finish, preventing zombies.
 * - Monitors how long each child has been running.
 * - Sends SIGTERM (then SIGKILL if needed) to children that
 *   run longer than a timeout, simulating "unresponsive"
 *   process termination.
 * ========================================================== */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <time.h>
#include <string.h>

#define NUM_CHILDREN 4
#define TIMEOUT_SECONDS 3

typedef struct {
    pid_t pid;
    time_t start_time;
    int alive;
    int terminated_forcefully;
} ChildInfo;

ChildInfo children[NUM_CHILDREN];

/* SIGCHLD handler: reaps any child that has exited so it never
 * becomes a zombie. WNOHANG makes waitpid non-blocking so the
 * handler returns immediately if no child has exited yet. */
void sigchld_handler(int signo) {
    (void)signo;
    int status;
    pid_t pid;
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        for (int i = 0; i < NUM_CHILDREN; i++) {
            if (children[i].pid == pid) {
                children[i].alive = 0;
                printf("[PARENT] Reaped child PID %d (no zombie left behind)\n", pid);
                fflush(stdout);
            }
        }
    }
}

void child_work(int id) {
    /* Simulate different workloads: most children finish quickly,
     * but child #2 hangs forever to simulate an unresponsive worker. */
    srand(getpid());
    if (id == 2) {
        printf("[CHILD %d] PID %d: simulating an unresponsive / hung process...\n", id, getpid());
        fflush(stdout);
        while (1) {
            sleep(1); /* never exits on its own */
        }
    } else {
        int work_time = (id + 1); /* 1,2,4 seconds of "work" */
        printf("[CHILD %d] PID %d: working for %d second(s)\n", id, getpid(), work_time);
        fflush(stdout);
        sleep(work_time);
        printf("[CHILD %d] PID %d: finished work, exiting normally\n", id, getpid());
        exit(0);
    }
}

int main(void) {
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = sigchld_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART; /* restart interrupted syscalls */
    sigaction(SIGCHLD, &sa, NULL);

    printf("[PARENT] PID %d starting %d child processes\n", getpid(), NUM_CHILDREN);
    fflush(stdout); /* flush BEFORE forking so children don't inherit
                        an unflushed copy of this buffered line (which
                        would otherwise print once per child) */

    for (int i = 0; i < NUM_CHILDREN; i++) {
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork failed");
            exit(1);
        } else if (pid == 0) {
            /* child process */
            child_work(i);
            _exit(0);
        } else {
            /* parent process */
            children[i].pid = pid;
            children[i].start_time = time(NULL);
            children[i].alive = 1;
            children[i].terminated_forcefully = 0;
        }
    }

    /* Monitoring loop: check each child's running time. If a child
     * exceeds TIMEOUT_SECONDS, treat it as unresponsive and kill it. */
    int all_done = 0;
    while (!all_done) {
        all_done = 1;
        for (int i = 0; i < NUM_CHILDREN; i++) {
            if (children[i].alive) {
                all_done = 0;
                time_t elapsed = time(NULL) - children[i].start_time;
                if (elapsed >= TIMEOUT_SECONDS && !children[i].terminated_forcefully) {
                    printf("[PARENT] Child PID %d exceeded %ds timeout -> sending SIGTERM\n",
                           children[i].pid, TIMEOUT_SECONDS);
                    fflush(stdout);
                    kill(children[i].pid, SIGTERM);
                    children[i].terminated_forcefully = 1;
                } else if (elapsed >= TIMEOUT_SECONDS + 2 && children[i].terminated_forcefully) {
                    /* Still alive 2s after SIGTERM -> escalate to SIGKILL */
                    printf("[PARENT] Child PID %d ignored SIGTERM -> sending SIGKILL\n", children[i].pid);
                    fflush(stdout);
                    kill(children[i].pid, SIGKILL);
                }
            }
        }
        sleep(1);
    }

    printf("[PARENT] All children accounted for. No zombies remain. Exiting.\n");
    return 0;
}

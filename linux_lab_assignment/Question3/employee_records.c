/* ==========================================================
 * employee_records.c
 * Secure file-processing utility using ONLY Linux system
 * calls (open, read, write, lseek, close) - no fopen/fprintf.
 *
 * Employee records are FIXED SIZE, which is what makes
 * direct-access update/retrieve possible via lseek():
 *   offset_of_record(n) = n * sizeof(struct Employee)
 * ========================================================== */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define FILENAME "employees.dat"
#define NAME_LEN 50

struct Employee {
    int   id;
    char  name[NAME_LEN];
    float salary;
};

/* ---- Create the file and write a batch of records ---- */
void create_and_write(struct Employee *emps, int count) {
    /* O_CREAT: create if not exists, O_WRONLY: write only,
       O_TRUNC: start empty so re-running the demo is clean.
       0644: rw-r--r-- permissions for the new file. */
    int fd = open(FILENAME, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd < 0) {
        perror("open (create/write) failed");
        exit(1);
    }

    for (int i = 0; i < count; i++) {
        ssize_t written = write(fd, &emps[i], sizeof(struct Employee));
        if (written != sizeof(struct Employee)) {
            perror("write failed");
            close(fd);
            exit(1);
        }
    }
    printf("[CREATE] Wrote %d employee records to %s\n", count, FILENAME);
    close(fd);
}

/* ---- Update ONE record in place, without rewriting the file ---- */
void update_record(int record_num, struct Employee updated) {
    int fd = open(FILENAME, O_WRONLY);
    if (fd < 0) {
        perror("open (update) failed");
        return;
    }

    /* lseek jumps directly to the byte offset of the target record,
       so we touch only those bytes -> O(1) update instead of O(n) rewrite. */
    off_t offset = (off_t)record_num * sizeof(struct Employee);
    if (lseek(fd, offset, SEEK_SET) == (off_t)-1) {
        perror("lseek (update) failed");
        close(fd);
        return;
    }

    ssize_t written = write(fd, &updated, sizeof(struct Employee));
    if (written != sizeof(struct Employee)) {
        perror("write (update) failed");
    } else {
        printf("[UPDATE] Record %d updated in place (offset %ld, no full rewrite)\n",
               record_num, (long)offset);
    }
    close(fd);
}

/* ---- Retrieve ONE record directly by index (random access) ---- */
int retrieve_record(int record_num, struct Employee *out) {
    int fd = open(FILENAME, O_RDONLY);
    if (fd < 0) {
        perror("open (retrieve) failed");
        return -1;
    }

    off_t offset = (off_t)record_num * sizeof(struct Employee);
    if (lseek(fd, offset, SEEK_SET) == (off_t)-1) {
        perror("lseek (retrieve) failed");
        close(fd);
        return -1;
    }

    ssize_t bytes_read = read(fd, out, sizeof(struct Employee));
    close(fd);

    if (bytes_read == 0) {
        fprintf(stderr, "Record %d does not exist (EOF)\n", record_num);
        return -1;
    } else if (bytes_read != sizeof(struct Employee)) {
        perror("read (retrieve) failed");
        return -1;
    }
    return 0;
}

void print_employee(struct Employee *e) {
    printf("   ID: %-4d Name: %-20s Salary: %.2f\n", e->id, e->name, e->salary);
}

int main(void) {
    struct Employee staff[5] = {
        {101, "Alice Rao",     55000.00},
        {102, "Bharat Singh",  48000.00},
        {103, "Chitra Menon",  62000.00},
        {104, "Dinesh Kumar",  51000.00},
        {105, "Esha Verma",    58000.00}
    };

    /* 1. Create file and write records */
    create_and_write(staff, 5);

    /* 4. Retrieve a record (before update) */
    struct Employee e;
    printf("\n[RETRIEVE] Record #2 before update:\n");
    if (retrieve_record(2, &e) == 0) print_employee(&e);

    /* 3. Update that record in place (e.g. give a raise) */
    struct Employee promoted = {103, "Chitra Menon", 75000.00};
    update_record(2, promoted);

    /* 4. Retrieve again to prove the update worked without rewriting file */
    printf("\n[RETRIEVE] Record #2 after update:\n");
    if (retrieve_record(2, &e) == 0) print_employee(&e);

    /* Retrieve a record near the "end" to show random access works
       for any location, not just sequential reads */
    printf("\n[RETRIEVE] Record #4 (direct random access, no scanning):\n");
    if (retrieve_record(4, &e) == 0) print_employee(&e);

    /* Attempt to retrieve a record that does not exist -> error path */
    printf("\n[RETRIEVE] Attempting out-of-range record #10:\n");
    retrieve_record(10, &e);

    return 0;
}

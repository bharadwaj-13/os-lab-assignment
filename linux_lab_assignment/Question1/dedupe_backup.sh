#!/bin/bash
# ==========================================================
# dedupe_backup.sh
# Detects duplicate student submissions, backs up unique
# files, and produces a report. All errors go to errors.log
# ==========================================================

SUBMIT_DIR="./submissions"     # folder containing all submitted files
BACKUP_DIR="./backup"          # unique files will be copied here
REPORT_FILE="./report.txt"     # summary report
ERROR_FILE="./errors.log"      # all stderr / error messages
HASH_FILE="./hashes.tmp"       # temp file: hash -> first filename seen

# --- Setup: fresh run each time ---
mkdir -p "$BACKUP_DIR" 2>>"$ERROR_FILE"
> "$REPORT_FILE"
> "$ERROR_FILE"
> "$HASH_FILE"

total_count=0
dup_count=0
backup_count=0

# Check submissions directory exists
if [ ! -d "$SUBMIT_DIR" ]; then
    echo "ERROR: Submission directory '$SUBMIT_DIR' not found." >> "$ERROR_FILE"
    echo "Fatal: $SUBMIT_DIR missing. See errors.log" 
    exit 1
fi

echo "Duplicate Submission Report - $(date)" >> "$REPORT_FILE"
echo "----------------------------------------" >> "$REPORT_FILE"

# Loop over every regular file in the submissions directory
for file in "$SUBMIT_DIR"/*; do
    # Skip if not a regular file (e.g. sub-directories)
    if [ ! -f "$file" ]; then
        echo "WARNING: Skipping non-regular file '$file'" >> "$ERROR_FILE"
        continue
    fi

    total_count=$((total_count+1))

    # Compute MD5 hash of the file's CONTENT (not name) to detect duplicates
    hash=$(md5sum "$file" 2>>"$ERROR_FILE" | awk '{print $1}')

    if [ -z "$hash" ]; then
        echo "ERROR: Could not compute hash for '$file'" >> "$ERROR_FILE"
        continue
    fi

    # Check if this hash has already been seen
    existing=$(grep -m1 "^$hash " "$HASH_FILE" | cut -d' ' -f2-)

    if [ -n "$existing" ]; then
        # Duplicate found
        dup_count=$((dup_count+1))
        echo "DUPLICATE: '$file' is identical to '$existing'" >> "$REPORT_FILE"
    else
        # First time we see this content -> unique, back it up
        echo "$hash $file" >> "$HASH_FILE"
        cp "$file" "$BACKUP_DIR/" 2>>"$ERROR_FILE"
        if [ $? -eq 0 ]; then
            backup_count=$((backup_count+1))
        else
            echo "ERROR: Failed to back up '$file'" >> "$ERROR_FILE"
        fi
    fi
done

# --- Final summary appended to report ---
{
    echo "----------------------------------------"
    echo "Total files processed : $total_count"
    echo "Duplicate files found  : $dup_count"
    echo "Files backed up        : $backup_count"
    echo "Errors encountered      : $(wc -l < "$ERROR_FILE")"
} >> "$REPORT_FILE"

rm -f "$HASH_FILE"

echo "Done. See $REPORT_FILE for summary and $ERROR_FILE for errors."

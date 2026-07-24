#!/bin/bash
# ==========================================================
# monitor.sh
# Real-time log monitoring tool.
#   - tail -f watches the log file for newly appended lines
#   - grep --line-buffered filters only ERROR lines as they arrive
#   - tee duplicates the ERROR stream: one copy to the terminal,
#     one copy appended to error_report.txt
#   - 2>/dev/null suppresses noisy/irrelevant stderr so only
#     meaningful output reaches the screen and report
# ==========================================================

LOG_FILE="app.log"
REPORT_FILE="error_report.txt"

if [ ! -f "$LOG_FILE" ]; then
    touch "$LOG_FILE"
fi

echo "Monitoring '$LOG_FILE' for ERROR entries in real time..."
echo "Errors are being appended to '$REPORT_FILE'"
echo "Press Ctrl+C to stop."
echo "-------------------------------------------------------"

# --line-buffered forces grep to flush output line-by-line instead
# of block-buffering, which is essential for real-time behaviour
# when grep's output is itself piped further (into tee).
tail -f "$LOG_FILE" 2>/dev/null | grep --line-buffered "ERROR" | tee -a "$REPORT_FILE"

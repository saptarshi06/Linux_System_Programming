#!/bin/bash

# Define the log file (check for common locations)
if [ -f /var/log/auth.log ]; then
    LOG_FILE="/var/log/auth.log"
elif [ -f /var/log/secure ]; then
    LOG_FILE="/var/log/secure"
else
    echo "Error: Authentication log file not found."
    exit 1
fi

OUTPUT_FILE="failed_logins_report.txt"

echo "Processing login attempts from $LOG_FILE..."

# 1. grep: Filter for failed password attempts
# 2. sed: Clean up any double spaces or extra noise
# 3. awk: Extract Date, Time, User, and the trailing error message
grep "Failed password" "$LOG_FILE" | \
sed 's/  */ /g' | \
awk '{
    # Search for the word "for" to find where the username starts
    for(i=1; i<=NF; i++) {
        if($i == "for") {
            user = $(i+1);
            # The error message is usually everything after the user and "from"
            # We will capture the core failure reason.
            print $1, $2, $3, "| User:", user, "| Status: Failed Password"
        }
    }
}' > "$OUTPUT_FILE"

echo "Extraction complete. Results saved to $OUTPUT_FILE"

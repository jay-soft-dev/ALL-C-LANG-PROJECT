#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LOGS 5
#define MAX_ATTEMPTS 3

// Structure to mimic real production log data
typedef struct {
    char ip_address[20];
    char username[50];
    int login_status; // 1 = Success, 0 = Failed
    char payload[100]; // Input text entered by user
} SystemLog;

// Function to analyze logs for security breaches
void analyze_server_logs(SystemLog logs[], int size) {
    int failed_attempts = 0;
    char suspect_ip[20] = "";

    printf("COMPANY SECURITY ENGINE: RUNNING LOG ANALYSIS \n");

    for (int i = 0; i < size; i++) {
        printf("\n[PROCESSING LOG%d] From IP: %s\n", i + 1, logs[i].ip_address);

        // RULE 1: Detect SQL Injection (Look for malicious characters like ' or =)
        if (strstr(logs[i].payload, "' OR") != NULL || strstr(logs[i].payload, "1=1") != NULL) {
            printf("CRITICAL ALERT: SQL INJECTION ATTEMPT DETECTED!\n");
            printf(" MALICIOUS PAYLOAD: %s\n", logs[i].payload);
            printf(" ACTION: IP %s HAS BEEN BAN-LISTED IMMEDIATELY.\n", logs[i].ip_address);
            continue;
        }

        // RULE 2: Detect Brute Force Attack (Tracking consecutive failed logins)
        if (logs[i].login_status == 0) {
            failed_attempts++;
            strcpy(suspect_ip, logs[i].ip_address);
            printf(" WARNING: Failed login attempt for user '%s'\n", logs[i].username);

            if (failed_attempts >= MAX_ATTEMPTS) {
                printf(" ALERT: BRUTE FORCE ATTACK PATTERN RECOGNIZED!\n");
                printf(" ACTION: REPEATED FAILURES FROM IP %s. TRIGGERING LOCKOUT.\n", suspect_ip);
            }
        } else {
            // Reset counter if a successful login occurs from a different flow
            printf(" INFO: Successful login for user '%s'\n", logs[i].username);
        }
    }
    printf("\n");
}

int main() {
    // Hardcoded production-like log stream data to analyze
    SystemLog log_stream[MAX_LOGS] = {
        {"192.168.1.5", "admin", 0, "password123"},
        {"192.168.1.5", "admin", 0, "admin@2026"},
        {"192.168.1.5", "admin", 0, "secret1234"}, // 3rd failure from same IP (Brute force trigger)
        {"10.0.0.42", "jay_dev", 1, "regular_login"},
        {"172.16.2.9", "unknown", 0, "admin' OR '1'='1"} // SQL Injection attack vector
    };

    // Run the corporate security analysis tool
    analyze_server_logs(log_stream, MAX_LOGS);

    return 0;
}
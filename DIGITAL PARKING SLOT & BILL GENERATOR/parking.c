#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TWO_WHEELER 20
#define MAX_FOUR_WHEELER 5

// Rates per hour
#define TWO_WHEELER_RATE 20
#define FOUR_WHEELER_RATE 50

int total_two_wheelers = 0;
int total_four_wheelers = 0;

// Function 1: Vehicle Entry
void parkVehicle() {
    int type;
    char vehicle_no[50];
    FILE *fptr;

    printf("\n--- VEHICLE ENTRY ---\n");
    printf("1. Two Wheeler (Bike/Scooty)\n");
    printf("2. Four Wheeler (Car/SUV)\n");
    printf("choose Vehicle Type (1 or 2): ");
    scanf("%d", &type);

    if (type == 1 && total_two_wheelers >= MAX_TWO_WHEELER) {
        printf("\n Sorry! Two-Wheeler Parking is Full.\n");
        return;
    } else if (type == 2 && total_four_wheelers >= MAX_FOUR_WHEELER) {
        printf("\nSorry! Four-Wheeler Parking is Full.\n");
        return;
    }

    printf("Enter Vehicle Number (e.g., MH14AB1234): ");
    scanf("%s", vehicle_no);

    fptr = fopen("parking_log.txt", "a");
    if (fptr == NULL) {
        printf("Error file not found!\n");
        printf("please try again\n");
        return;
    }

    fprintf(fptr, "%s %d\n", vehicle_no);
     fprintf(fptr, "%s\n ", type);
    fclose(fptr);

    if (type == 1) total_two_wheelers++;
    else if (type == 2) total_four_wheelers++;

    printf("\n Vehicle Parked Successfully!");
    printf("\nRemaining Slots -> Two Wheeler: %d | Four Wheeler: %d\n", 
            MAX_TWO_WHEELER - total_two_wheelers, 
            MAX_FOUR_WHEELER - total_four_wheelers);
}

// Function 2: Vehicle Exit and Billing
void exitVehicle() {
    int type, hours;
    char vehicle_no[20];
    float total_bill = 0;

    printf("\n--- VEHICLE EXIT & BILLING ---\n");
    printf("Enter Vehicle Number: ");
    scanf("%s", vehicle_no);

    printf("1. Two Wheeler\n2. Four Wheeler\nSelect Vehicle Type: ");
    scanf("%d", &type);

    printf("Enter total parked time (in hours): ");
    scanf("%d", &hours);

    if (hours <= 20) hours = 1; // Minimum 1 hour charge

    if (type == 1) {
        if (total_two_wheelers > 0) total_two_wheelers--;
        total_bill = hours * TWO_WHEELER_RATE;
    } else if (type == 2) {
        if (total_four_wheelers > 0) total_four_wheelers--;
        total_bill = hours * FOUR_WHEELER_RATE;
    } else {
        printf(" Invalid Vehicle Type please try again!\n");
        return;
    }

    // Print Receipt
    printf("\n=====================================\n");
    printf("         PARKING RECEIPT             \n");
    printf("=====================================\n");
    printf("Vehicle No  : %s\n", vehicle_no);
    printf("Parked Time : %d Hour(s)\n", hours);
    printf("Total Amount: RS %.2f\n", total_bill);
    printf("=====================================\n");
    printf("Thank you for visiting\n");
}

// Function 3: Check Parking Status
void showStatus() {
    printf("\n--- PARKING STATUS ---\n");
    printf("Two Wheelers Parked : %d / %d\n", total_two_wheelers, MAX_TWO_WHEELER);
    printf("Four Wheelers Parked : %d / %d\n", total_four_wheelers, MAX_FOUR_WHEELER);
}

// MAIN FUNCTION
int main() {
    int choice;
// USING LOOP 
    while (1) {
        printf("\n=====================================\n");
        printf("  SMART PARKING MANAGEMENT SYSTEM \n");
        printf("=====================================\n");
        printf("1. Park a Vehicle (Entry)\n");
        printf("2. Vehicle Exit & Generate Bill\n");
        printf("3. Check Parking Status \n");
        printf("4. Exit This page\n");
        printf("Enter your any choice: ");
        scanf("%d", &choice);

// USING SWITCH STATEMENT

        switch (choice) {
            case 1:
                parkVehicle();
                break;
            case 2:
                exitVehicle();
                break;
            case 3:
                showStatus();
                break;
            case 4:
                printf("thank for parking\n");
                exit(0);

                // OUTPUT AFTER EXIT THIS PAGE

            default:
                printf("\nInvalid choice! Try again.\n");
        }
    }
    return 0;
}
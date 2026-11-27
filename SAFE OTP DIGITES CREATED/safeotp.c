#include <stdio.h>

int main() {
    // Arrays to store user input and generated security tokens
    int id_array[6];
    int token_array[6];
    int secret_key = 7; // A simple key used for mathematical encryption logic

    printf(" CYBER TOKEN OTP GENERATOR\n");
    printf("Please enter your 6-Digit User ID (One digit at a time):\n");

    // 1. Loop to take 6 individual digits as input from the user
    for(int i = 0; i < 6; i++) {
        printf("Digit %d: ", i + 1);
        scanf("%d", &id_array[i]);
    }

    // 2. Loop to print the original ID entered by the user
    printf("\nYour Entered ID OTP digit: ");
    for(int i = 0; i < 6; i++) {
        printf("%d", id_array[i]);
    }

    // 3. Core Logic: Multiplying each digit by the secret key 
    // and using the modulo (%) operator to keep it a single digit
    for(int i = 0; i < 6; i++) {
        int temp = id_array[i] * secret_key;
        token_array[i] = temp % 10; 
    }

    // 4. Loop to print the final generated secure token on the screen
    printf("\n");
    printf("\nGENERATED SECURITY TOKEN OTP:");
    for(int i = 0; i < 6; i++) {
        printf("%d", token_array[i]);
    }
    printf("\n---------------------------------\n");

    printf("Use this token for secure login verification.\n");
    return 0;
}
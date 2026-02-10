/*
 * Question 2: Control Flow & Repetition
 * Menu-driven Simple Banking System
 */

#include <stdio.h>
#include <stdbool.h>

int main() {
    int choice;
    double balance = 1000.0;  // Initial balance
    double amount;
    int transactionCount = 0;
    bool exit = false;
    
    printf("=== Simple Banking System ===\n\n");
    
    // Main loop - continues until user exits
    while (!exit) {
        // Display menu
        printf("\n--- Main Menu ---\n");
        printf("1. Check Balance\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. View Transaction Count\n");
        printf("5. Exit\n");
        printf("Enter your choice (1-5): ");
        scanf("%d", &choice);
        
        // Process user choice using switch
        switch (choice) {
            case 1:
                printf("\nYour current balance: $%.2f\n", balance);
                break;
                
            case 2:
                printf("\nEnter amount to deposit: $");
                scanf("%lf", &amount);
                
                if (amount <= 0) {
                    printf("Invalid amount! Deposit must be positive.\n");
                    continue;  // Skip rest of loop iteration
                }
                
                balance += amount;
                transactionCount++;
                printf("Deposit successful! New balance: $%.2f\n", balance);
                break;
                
            case 3:
                printf("\nEnter amount to withdraw: $");
                scanf("%lf", &amount);
                
                if (amount <= 0) {
                    printf("Invalid amount! Withdrawal must be positive.\n");
                    continue;  // Skip rest of loop iteration
                }
                
                if (amount > balance) {
                    printf("Insufficient funds! Your balance: $%.2f\n", balance);
                    continue;  // Skip rest of loop iteration
                }
                
                balance -= amount;
                transactionCount++;
                printf("Withdrawal successful! New balance: $%.2f\n", balance);
                break;
                
            case 4:
                printf("\nTotal transactions performed: %d\n", transactionCount);
                
                // Demonstrate nested loop
                printf("Transaction history markers: ");
                for (int i = 1; i <= transactionCount; i++) {
                    printf("* ");
                    if (i % 10 == 0) {
                        printf("\n                              ");
                    }
                }
                printf("\n");
                break;
                
            case 5:
                printf("\nThank you for using our banking system!\n");
                printf("Final balance: $%.2f\n", balance);
                exit = true;  // Set flag to exit loop
                break;  // Exit switch (not the while loop)
                
            default:
                printf("\nInvalid choice! Please enter a number between 1 and 5.\n");
                break;
        }
    }
    
    return 0;
}

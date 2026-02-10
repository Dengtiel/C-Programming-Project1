/*
 * Question 3: Functions & Recursion
 * Mathematical Calculator with Recursive Functions
 */

#include <stdio.h>

// Function prototypes
int factorial(int n);
int fibonacci(int n);
int power(int base, int exp);
void printMenu();
int getValidInput(int min, int max);

// Main function
int main() {
    int choice, number, base, exponent, result;
    
    printf("=== Mathematical Calculator ===\n");
    
    do {
        printMenu();
        choice = getValidInput(1, 4);
        
        switch (choice) {
            case 1:
                printf("Enter a number (0-12): ");
                number = getValidInput(0, 12);
                result = factorial(number);
                printf("%d! = %d\n\n", number, result);
                break;
                
            case 2:
                printf("Enter position in Fibonacci sequence (0-30): ");
                number = getValidInput(0, 30);
                result = fibonacci(number);
                printf("Fibonacci(%d) = %d\n\n", number, result);
                break;
                
            case 3:
                printf("Enter base: ");
                scanf("%d", &base);
                printf("Enter exponent (0-10): ");
                exponent = getValidInput(0, 10);
                result = power(base, exponent);
                printf("%d^%d = %d\n\n", base, exponent, result);
                break;
                
            case 4:
                printf("Exiting program. Goodbye!\n");
                break;
        }
    } while (choice != 4);
    
    return 0;
}

// Recursive function: Calculate factorial
int factorial(int n) {
    // Base case
    if (n == 0 || n == 1) {
        return 1;
    }
    // Recursive case
    return n * factorial(n - 1);
}

// Recursive function: Calculate Fibonacci number
int fibonacci(int n) {
    // Base cases
    if (n == 0) {
        return 0;
    }
    if (n == 1) {
        return 1;
    }
    // Recursive case
    return fibonacci(n - 1) + fibonacci(n - 2);
}

// Recursive function: Calculate power
int power(int base, int exp) {
    // Base case
    if (exp == 0) {
        return 1;
    }
    // Recursive case
    return base * power(base, exp - 1);
}

// Reusable function: Display menu
void printMenu() {
    printf("\n--- Choose an operation ---\n");
    printf("1. Calculate Factorial\n");
    printf("2. Calculate Fibonacci Number\n");
    printf("3. Calculate Power\n");
    printf("4. Exit\n");
    printf("Enter choice: ");
}

// Reusable function: Get validated input within range
int getValidInput(int min, int max) {
    int input;
    scanf("%d", &input);
    
    while (input < min || input > max) {
        printf("Invalid input! Enter a number between %d and %d: ", min, max);
        scanf("%d", &input);
    }
    
    return input;
}

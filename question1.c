/*
 * Question 1: C Program Lifecycle and Compilation
 * Simple calculator program demonstrating formatted output
 */

#include <stdio.h>
#include <math.h>

int main() {
    // Variable declarations
    double radius, area, circumference;
    const double PI = 3.14159265359;
    
    // Input
    printf("=== Circle Calculator ===\n");
    printf("Enter the radius of the circle: ");
    scanf("%lf", &radius);
    
    // Calculations
    area = PI * radius * radius;
    circumference = 2 * PI * radius;
    
    // Formatted output
    printf("\n--- Results ---\n");
    printf("Radius:         %.2f units\n", radius);
    printf("Area:           %.2f square units\n", area);
    printf("Circumference:  %.2f units\n", circumference);
    printf("Pi value used:  %.10f\n", PI);
    
    return 0;
}

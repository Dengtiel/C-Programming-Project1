/*
 * Question 4: Embedded Systems - Standard C Simulation
 * Smart Temperature Control System (Simulation Version)
 * 
 * This is a simulation version that runs on standard C compilers
 * The Arduino version is the main deliverable for embedded systems
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define TEMP_THRESHOLD 28.0
#define HYSTERESIS 2.0

// Function to simulate temperature sensor reading
float simulateTemperatureReading() {
    // Simulate realistic temperature variation (20-40°C)
    return 20.0 + (rand() % 200) / 10.0;
}

// Function to calculate fan speed based on temperature
int calculateFanSpeed(float temperature) {
    if (temperature < TEMP_THRESHOLD) {
        return 0;
    }
    
    // Proportional control: map temperature to fan speed
    // 28°C = 50%, 40°C+ = 100%
    int speed = (int)((temperature - TEMP_THRESHOLD) / 12.0 * 50) + 50;
    
    if (speed > 100) speed = 100;
    if (speed < 50) speed = 50;
    
    return speed;
}

int main() {
    float temperature;
    int fanSpeed;
    bool fanOn = false;
    char fanStatus[10];
    
    // Initialize random seed
    srand(time(NULL));
    
    printf("======================================================\n");
    printf("   SMART TEMPERATURE CONTROL SYSTEM - SIMULATION\n");
    printf("======================================================\n\n");
    printf("System Components:\n");
    printf("  - Sensor:     DHT11 Temperature Sensor\n");
    printf("  - Controller: Arduino Microcontroller\n");
    printf("  - Actuator:   DC Cooling Fan (Variable Speed)\n\n");
    printf("Control Parameters:\n");
    printf("  - Temperature Threshold: %.1f°C\n", TEMP_THRESHOLD);
    printf("  - Hysteresis: ±%.1f°C\n\n", HYSTERESIS);
    printf("======================================================\n\n");
    
    printf("Starting simulation (10 cycles, 2-second intervals)...\n\n");
    printf("Cycle | Temp (°C) | Fan Status | Fan Speed | Action\n");
    printf("------|-----------|------------|-----------|------------------\n");
    
    // Simulate 10 monitoring cycles
    for (int cycle = 1; cycle <= 10; cycle++) {
        // Step 1: Read temperature from sensor
        temperature = simulateTemperatureReading();
        
        // Step 2: Process data and make control decision
        if (temperature >= TEMP_THRESHOLD && !fanOn) {
            // Turn fan ON - temperature exceeded threshold
            fanOn = true;
            fanSpeed = calculateFanSpeed(temperature);
            sprintf(fanStatus, "ON");
            printf("  %2d  |   %5.1f   |    %-6s  |    %3d%%   | Fan activated\n", 
                   cycle, temperature, fanStatus, fanSpeed);
            
        } else if (temperature < (TEMP_THRESHOLD - HYSTERESIS) && fanOn) {
            // Turn fan OFF - temperature dropped below threshold with hysteresis
            fanOn = false;
            fanSpeed = 0;
            sprintf(fanStatus, "OFF");
            printf("  %2d  |   %5.1f   |    %-6s  |    %3d%%   | Fan deactivated\n", 
                   cycle, temperature, fanStatus, fanSpeed);
            
        } else if (fanOn) {
            // Fan is already on - adjust speed if needed
            int newSpeed = calculateFanSpeed(temperature);
            sprintf(fanStatus, "ON");
            
            if (newSpeed != fanSpeed) {
                fanSpeed = newSpeed;
                printf("  %2d  |   %5.1f   |    %-6s  |    %3d%%   | Speed adjusted\n", 
                       cycle, temperature, fanStatus, fanSpeed);
            } else {
                printf("  %2d  |   %5.1f   |    %-6s  |    %3d%%   | Maintaining speed\n", 
                       cycle, temperature, fanStatus, fanSpeed);
            }
            
        } else {
            // Fan is off and temperature is below threshold
            sprintf(fanStatus, "OFF");
            printf("  %2d  |   %5.1f   |    %-6s  |    %3d%%   | No action needed\n", 
                   cycle, temperature, fanStatus, fanSpeed);
        }
        
        // Simulate 2-second delay between readings
        // In real embedded system: delay(2000);
    }
    
    printf("\n======================================================\n");
    printf("Simulation complete.\n");
    printf("\nData Flow Summary:\n");
    printf("1. SENSING:    Temperature sensor → Analog signal → ADC\n");
    printf("2. PROCESSING: Controller compares temp vs threshold\n");
    printf("3. CONTROL:    Calculate proportional fan speed\n");
    printf("4. ACTUATION:  PWM signal → Transistor → Fan motor\n");
    printf("5. FEEDBACK:   Monitor temperature change → Adjust\n");
    printf("======================================================\n");
    
    return 0;
}

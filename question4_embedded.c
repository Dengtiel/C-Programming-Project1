 * Question 4: Embedded Systems
 * Smart Temperature Control System (Arduino-style)
 * 
 * Components:
 * - Sensor: DHT11 Temperature & Humidity Sensor
 * - Controller: Arduino/Microcontroller
 * - Actuator: Cooling Fan (DC Motor)
 */

// Pin Definitions
#define TEMP_SENSOR_PIN A0
#define FAN_PIN 9
#define LED_PIN 13

// Threshold values
#define TEMP_THRESHOLD 28.0    // Temperature in Celsius
#define HYSTERESIS 2.0         // Prevent rapid on/off switching

// Global variables
float currentTemp = 0.0;
int fanSpeed = 0;
bool fanState = false;

// Function prototypes
float readTemperature();
void controlFan(float temperature);
void displayStatus(float temp, int speed);

void setup() {
    // Initialize serial communication
    Serial.begin(9600);
    
    // Configure pins
    pinMode(TEMP_SENSOR_PIN, INPUT);
    pinMode(FAN_PIN, OUTPUT);
    pinMode(LED_PIN, OUTPUT);
    
    Serial.println("=== Smart Temperature Control System ===");
    Serial.println("System Initialized...\n");
}

void loop() {
    // Step 1: Read temperature from sensor
    currentTemp = readTemperature();
    
    // Step 2: Process data and control actuator
    controlFan(currentTemp);
    
    // Step 3: Display system status
    displayStatus(currentTemp, fanSpeed);
    
    // Update every 2 seconds
    delay(2000);
}

// Function: Read temperature from sensor
float readTemperature() {
    // Read analog value from temperature sensor
    int sensorValue = analogRead(TEMP_SENSOR_PIN);
    
    // Convert analog reading to temperature (0-1023 maps to 0-50°C)
    float temperature = (sensorValue / 1023.0) * 50.0;
    
    return temperature;
}

// Function: Control fan based on temperature
void controlFan(float temperature) {
    if (temperature >= TEMP_THRESHOLD && !fanState) {
        // Turn on fan - temperature exceeded threshold
        fanState = true;
        digitalWrite(LED_PIN, HIGH);  // Indicator LED on
        
        // Calculate fan speed based on temperature
        // Higher temperature = faster fan
        fanSpeed = map(temperature, TEMP_THRESHOLD, 50, 128, 255);
        fanSpeed = constrain(fanSpeed, 128, 255);
        
        analogWrite(FAN_PIN, fanSpeed);
        
    } else if (temperature < (TEMP_THRESHOLD - HYSTERESIS) && fanState) {
        // Turn off fan - temperature dropped below threshold with hysteresis
        fanState = false;
        digitalWrite(LED_PIN, LOW);   // Indicator LED off
        fanSpeed = 0;
        analogWrite(FAN_PIN, 0);
        
    } else if (fanState) {
        // Fan is already on, adjust speed if needed
        fanSpeed = map(temperature, TEMP_THRESHOLD, 50, 128, 255);
        fanSpeed = constrain(fanSpeed, 128, 255);
        analogWrite(FAN_PIN, fanSpeed);
    }
}

// Function: Display system status on serial monitor
void displayStatus(float temp, int speed) {
    Serial.print("Temperature: ");
    Serial.print(temp, 1);
    Serial.print("°C | Fan: ");
    
    if (fanState) {
        Serial.print("ON | Speed: ");
        Serial.print((speed / 255.0) * 100, 0);
        Serial.println("%");
    } else {
        Serial.println("OFF");
    }
}

/*
 * ALTERNATIVE: Standard C Version (for simulation)
 */

#ifdef STANDARD_C_VERSION

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

float simulateTemperatureReading() {
    return 20.0 + (rand() % 20);  // Random temp between 20-40°C
}

int main() {
    float temperature;
    int fanSpeed;
    bool fanOn = false;
    
    srand(time(NULL));
    
    printf("=== Temperature Control System Simulation ===\n\n");
    
    for (int i = 0; i < 10; i++) {
        // Read sensor
        temperature = simulateTemperatureReading();
        
        // Control logic
        if (temperature > 28.0) {
            fanOn = true;
            fanSpeed = (int)((temperature - 28.0) / 12.0 * 100);
            if (fanSpeed > 100) fanSpeed = 100;
        } else if (temperature < 26.0) {
            fanOn = false;
            fanSpeed = 0;
        }
        
        // Display status
        printf("Cycle %d: Temp = %.1f°C | Fan: %s", 
               i + 1, temperature, fanOn ? "ON" : "OFF");
        if (fanOn) {
            printf(" | Speed: %d%%", fanSpeed);
        }
        printf("\n");
    }
    
    return 0;
}

#endif

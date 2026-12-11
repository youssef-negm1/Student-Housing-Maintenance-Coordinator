#pragma once
#include <iostream>
#include <string>
using namespace std;


// Remove any leftover characters from the input (like letters)
void clearInput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

// Safely prompt the user and validate integer input to prevent input stream failures
int readInt(const string& prompt) {
    int val; // Stores the valid integer entered by the user
    while (true) {
        cout << prompt; // Display the prompt message
        if (cin >> val) { // Check if cin successfully extracted a valid integer
            return val;   // Return the validated integer and exit the loop
        }
        cin.clear();      // Reset the error state flags on cin caused by non-numeric input
        clearInput();     // Discard leftover invalid characters from the input buffer
        cout << "Invalid input. Please enter a valid number.\n";
    }
}

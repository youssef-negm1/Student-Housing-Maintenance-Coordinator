#pragma once
#include <iostream>  
#include <string>
#include "Models.h"
using namespace std;


// One room in the list

// The class that manages the list of rooms
class RoomList {
private:
    DormRoom* head = NULL;      // the first room (NULL means no rooms yet)

public:
    // Add a room to the end of the list
    void addRoom(DormRoom room) {
        DormRoom* newRoom = new DormRoom(room);
        newRoom->next = NULL;

        // If the list is empty, this room is the first one
        if (head == NULL) {
            head = newRoom;
            return;
        }

        // Otherwise, go to the last room and connect the new one after it
        DormRoom* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newRoom;
    }

    // Delete a room from the linked list by its room number
    void deleteRoom(int roomNum) {
        // If the list is empty, nothing can be deleted
        if (head == NULL) {
            return;
        }

        // Case 1: The room to delete is the first node (head)
        if (head->roomNumber == roomNum) {
            DormRoom* toDelete = head; // Save pointer to the current head
            head = head->next;         // Move head to the second node
            delete toDelete;           // Free the memory of the deleted room
            return;
        }

        // Case 2: Search for the node right before the target room
        DormRoom* temp = head;
        while (temp->next != NULL && temp->next->roomNumber != roomNum) {
            temp = temp->next;
        }

        // If the target room was found in the list
        if (temp->next != NULL) {
            DormRoom* toDelete = temp->next; // Save pointer to the target node
            temp->next = toDelete->next;     // Bypass the target node in the chain
            delete toDelete;                 // Free the memory of the deleted room
        }
    }

    // Print details of all rooms currently stored in the linked list
    void displayAll() {
        // Check if the list has no rooms
        if (head == NULL) {
            cout << "No rooms registered.\n";
            return;
        }

        // Start from the head and print each room's details
        DormRoom* temp = head;
        while (temp != NULL) {
            cout << "Room " << temp->roomNumber
                << " | Building: " << temp->building
                << " | Open Requests: " << temp->openRequests << "\n";
            temp = temp->next; // Advance to the next room node
        }
    }

    // Count and return the total number of rooms in the linked list
    int getSize() {
        int count = 0;          // Counter to track the number of nodes
        DormRoom* temp = head;  // Start from the first room

        // Traverse the entire list and increment the counter for each node
        while (temp != NULL) {
            count++;
            temp = temp->next;
        }

        return count;
    }

    // Copy all room records from the linked list into a dynamic array for sorting
    void copyToArray(DormRoom* arr) {
        int i = 0;              // Array index tracker
        DormRoom* temp = head;  // Start from the head of the list

        // Loop through every node in the linked list
        while (temp != NULL) {
            arr[i] = *temp;        // Copy the room struct values into the array element
            arr[i].next = NULL;    // Detach the pointer so the array copy does not point into the list
            i++;                   // Move to the next array index
            temp = temp->next;     // Move to the next linked list node
        }
    }

    // Find a room by its number
    // Returns the room if found, or NULL if not
    DormRoom* findRoom(int num) {
        DormRoom* temp = head;
        while (temp != NULL) {
            if (temp->roomNumber == num) {
                return temp;
            }
            temp = temp->next;
        }
        return NULL;
    }

    // Delete all rooms and free the memory
    // This runs automatically when the object is destroyed
    ~RoomList() {
        DormRoom* temp = head;
        while (temp != NULL) {
            DormRoom* next = temp->next;   // save the next room first
            delete temp;               // delete the current room
            temp = next;
        }
        head = NULL;
    }
};

// Sort an array of DormRoom structs in descending order based on openRequests
void insertionSortRooms(DormRoom* rooms, int n) {
    // Start from the second element (index 1) assuming the first element is already sorted
    for (int i = 1; i < n; i++) {//start from the second room
        DormRoom key = rooms[i]; // Store the current room to place it in the right position
        int j = i - 1; // Index of the previous room to compare backwards
        // Shift rooms with fewer open requests to the right (descending order)
        while (j >= 0 && rooms[j].openRequests < key.openRequests) {
            rooms[j + 1] = rooms[j]; // Move the smaller element one position to the right
            j--; // Move backwards to check the next room 
        }

        rooms[j + 1] = key; // Insert the current room into its correct sorted position
    }
}

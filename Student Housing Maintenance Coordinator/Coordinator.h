#pragma once
#include <iostream>
#include <string>
#include "Models.h"
#include "Stack.h"
#include "RoomList.h"
#include "Queue.h"
#include "BST.h"
using namespace std;



// Coordinates room management, request tracking, and repair history
class MaintenanceCoordinator {
private:
    RoomList rooms;           // Linked list of all dorm rooms
    queue pendingQueue;       // FIFO queue for incoming requests
    RequestBST requestIndex;  // BST for fast request lookup by ID
    Stack completedStack;     // LIFO stack for undo history
    int nextReqID = 999;        //counter for the request ID
    bool sampleDataLoaded = false; // choese data to sample test

public:
    // Register a new dorm room if it does not already exist
    void addRoom(int roomNum, const string& building) {
        if (roomNum <= 0) {
            cout << "Invalid room number. Must be greater than 0.\n";
            return;
        }
        if (rooms.findRoom(roomNum) != nullptr) {
            cout << "Room " << roomNum << " already exists.\n";
            return;
        }
        DormRoom newRoom = { roomNum, building, 0 };
        rooms.addRoom(newRoom);
        cout << "Room " << roomNum << " added successfully.\n";
    }

    // Delete a room only if it has no active maintenance requests
    void removeRoom(int roomNum) {
        DormRoom* room = rooms.findRoom(roomNum);
        if (room == nullptr) {
            cout << "Room " << roomNum << " not found.\n";
            return;
        }
        if (room->openRequests > 0) {
            cout << "Cannot delete room with " << room->openRequests << " open requests.\n";
            return;
        }
        rooms.deleteRoom(roomNum);
        cout << "Room " << roomNum << " deleted successfully.\n";
    }

    // Display all registered dorm rooms
    void displayAllRooms() {
        rooms.displayAll();
    }

    // Log a new pending request in the BST, queue it, and increment room faults
    void submitRequest(int roomNum, const string& issue) {
        DormRoom* room = rooms.findRoom(roomNum);
        if (room == nullptr) {
            cout << "Room " << roomNum << " does not exist.\n";
            return;
        }
        int reqID = ++nextReqID;
        MaintenanceRequest newReq = { reqID,roomNum, issue, "Pending" };
        if (!requestIndex.insert(newReq)) {
            cout << "Request id " << reqID << " already exists.\n";
            return;
        }
        pendingQueue.enqueue(reqID);
        room->openRequests++;
        cout << "Request ID:  " << reqID << " queued for room " << roomNum << ".\n";
    }

    // Complete the next valid pending request in FIFO order
    void processNextRequest() {
        if (completedStack.isFull()) {
            cout << "Completed repairs history is full.\n";
            return;
        }
        while (!pendingQueue.isEmpty()) {
            int reqID = pendingQueue.dequeue();
            MaintenanceRequest* req = requestIndex.search(reqID);

            // Process only if the request still exists and is still pending
            if (req != nullptr && req->status == "Pending") {
                req->status = "Completed";
                completedStack.push(reqID);

                DormRoom* room = rooms.findRoom(req->roomNumber);
                if (room != nullptr && room->openRequests > 0) {
                    room->openRequests--;
                }
                cout << "Completed request " << reqID << " (room " << req->roomNumber << ").\n";
                return;
            }
        }
        cout << "No pending requests in queue.\n";
    }

    // Revert the last completed repair back to pending (LIFO)
    void undoLastRepair() {
        while (!completedStack.isEmpty()) {
            int reqID = completedStack.pop();
            MaintenanceRequest* req = requestIndex.search(reqID);

            // Re-queue only if the request still exists and is marked completed
            if (req != nullptr && req->status == "Completed") {
                req->status = "Pending";
                pendingQueue.enqueue(reqID);
                DormRoom* room = rooms.findRoom(req->roomNumber);
                if (room != nullptr) {
                    room->openRequests++;
                }
                cout << "Undid repair for request " << reqID << ".\nReturned to pending queue.\n";
                return;
            }
        }
        cout << "No completed repairs to undo.\n";
    }

    // Search for a request by ID and print its details
    void searchRequest(int reqID) {
        MaintenanceRequest* req = requestIndex.search(reqID);
        if (req == nullptr) {
            cout << "Request " << reqID << " not found.\n";
            return;
        }
        cout << "Request id: " << reqID << "\n";
        cout << "Room: " << req->roomNumber << "\n";
        cout << "Status: " << req->status << "\n";
        cout << "Issue: " << req->issueDescription << "\n";
    }

    // Update the issue description of an existing request
    void updateRequest(int reqID, const string& newIssue) {
        MaintenanceRequest* req = requestIndex.search(reqID);
        if (req == nullptr) {
            cout << "Request " << reqID << " not found.\n";
            return;
        }
        req->issueDescription = newIssue;
        cout << "Request " << reqID << " updated successfully.\n";
    }

    // Delete a pending request from the queue and the BST
    void deleteRequest(int reqID) {
        // Find the request in the BST
        MaintenanceRequest* req = requestIndex.search(reqID);
        if (req == nullptr) {
            cout << "Request " << reqID << " not found.\n";
            return;
        }

        // Only pending requests can be deleted
        if (req->status != "Pending") {
            cout << "Only pending requests can be deleted.\n";
            return;
        }

        // Remove the request from the queue
        if (!pendingQueue.removeByID(reqID)) {
            cout << "Request " << reqID << " was not found in the pending queue.\n";
            return;
        }

        // Find the room and update its open request count
        DormRoom* room = rooms.findRoom(req->roomNumber);
        if (room != nullptr && room->openRequests > 0) {
            room->openRequests--;
        }

        // Remove the request from the BST
        requestIndex.remove(reqID);
        cout << "Request " << reqID << " removed successfully.\n";
    }

    // Print all requests sorted by ID (Inorder) and by tree structure (Preorder)
    void displayAllRequests() {
        cout << "Requests sorted by ID (Inorder)\n";
        requestIndex.displayInorder();
        cout << "\nRequests tree structure (Preorder)\n";
        requestIndex.displayPreorder();
    }

    // Copy rooms to an array, sort descending by open requests, and display ranking
    void rankRoomsByFaults() {
        int n = rooms.getSize();
        if (n == 0) {
            cout << "No rooms registered.\n";
            return;
        }
        DormRoom* arr = new DormRoom[n];
        rooms.copyToArray(arr);
        insertionSortRooms(arr, n);

        cout << "Rooms ranked by open requests\n";
        for (int i = 0; i < n; i++) {
            cout << i + 1 << ": Room " << arr[i].roomNumber
                << "\nBuilding: " << arr[i].building
                << "\nOpen Requests: " << arr[i].openRequests << "\n";
        }
        delete[] arr;
    }

    // Display current pending queue and completed stack summary
    void inspectSystemStatus() {
        cout << "Pending queue size: " << pendingQueue.size();
        if (!pendingQueue.isEmpty()) {
            cout << "\nNext to process: " << pendingQueue.frontVal();
        }
        cout << "\nCompleted stack size: " << completedStack.size();
        if (!completedStack.isEmpty()) {
            cout << "\nLast completed: " << completedStack.topVal();
        }
        
        cout << "\nPending queue contents:\n";
        pendingQueue.display();

        cout << "\nCompleted stack contents:\n";
        completedStack.display();

        cout << "\nRequests in BST: " << requestIndex.countRequests();
        cout << "\nBST height: " << requestIndex.treeHeight() << "\n";
    }

    // Add sample data to load for sample testing
    void loadSampleData() {
        if (sampleDataLoaded) {
            cout << "Sample data is already loaded.\n";
            return;
        }
        if (rooms.getSize() > 0 || nextReqID != 999) {
            cout << "Load sample data before adding rooms or requests.\n";
            return;
        }
        addRoom(101, "Building A");
        addRoom(102, "Building A");
        addRoom(103, "Building A");
        addRoom(104, "Building A");
        addRoom(105, "Building A");
        addRoom(106, "Building B");
        addRoom(107, "Building B");
        addRoom(108, "Building B");
        addRoom(109, "Building B");
        addRoom(110, "Building B");

        submitRequest(101, "Broken light");
        submitRequest(102, "Leaking tap");
        submitRequest(103, "Broken door handle");
        submitRequest(104, "Window does not close");
        submitRequest(105, "Damaged desk");
        submitRequest(106, "Power Supply need rabair");
        submitRequest(107, "Water heater is not working");
        submitRequest(108, "Ceiling paint is peeling");
        submitRequest(109, "Drawer is stuck");
        submitRequest(110, "Bathroom pipe is leaking");
        submitRequest(101, "Room light is flickering");
        submitRequest(102, "Broken chair");
        submitRequest(103, "Door lock is stuck");
        submitRequest(104, "Sink is blocked");
        submitRequest(105, "Wall needs repair");

        sampleDataLoaded = true;
        cout << "Sample data loaded.\n";
    }


};
#include <iostream>
#include <string>
#include "Models.h"
#include "Stack.h"
#include "RoomList.h"
#include "Queue.h"
#include "BST.h"
#include "Coordinator.h"
#include "Utils.h"
using namespace std;

int main() {
    MaintenanceCoordinator coordinator;

    while (true) {
        cout << "\nChoose your role\n";
        cout << "1. Admin\n";
        cout << "2. Student\n";
        cout << "0. Exit\n";

        int role = readInt("Enter your choice: ");

        if (role == 0) {
            cout << "Exiting...\n";
            break;
        }
        //Admin
        if (role == 1)  {
            while (true) {
                cout << "\nAdmin Menu\n";
                cout << "1. Load Sample Data\n";
                cout << "2. Add Room\n";
                cout << "3. Remove Room\n";
                cout << "4. Process Next Request\n";
                cout << "5. Undo Last Repair\n";
                cout << "6. Display All Requests\n";
                cout << "7. Inspect System Status\n";
                cout << "0. Back to Role Menu\n";

                int choice = readInt("Enter your choice: ");
                int roomNum;
                string building;
                string issue;

                switch (choice) {
                case 0:
                    break;

                case 1:
                    coordinator.loadSampleData();
                    break;

                case 2:
                    roomNum = readInt("Enter Room Number: ");
                    cout << "Enter Building Name: ";
                    getline(cin >> ws, building);
                    coordinator.addRoom(roomNum, building);
                    break;

                case 3:
                    roomNum = readInt("Enter Room Number to remove: ");
                    coordinator.removeRoom(roomNum);
                    break;

                case 4:
                    coordinator.processNextRequest();
                    break;

                case 5:
                    coordinator.undoLastRepair();
                    break;

                case 6:
                    coordinator.displayAllRequests();
                    break;

                case 7:
                    coordinator.inspectSystemStatus();
                    cout << "\n";
                    break;

                default:
                    cout << "Invalid choice. Please choose from 0 to 7.\n";
                }

                if (choice == 0) {
                    break;
                }

                cout << "\n1. Return to Admin Menu\n";
                cout << "2. Return to Role Menu\n";
                cout << "0. Exit\n";

                int nextAction = readInt("Enter your choice: ");

                if (nextAction == 2) {
                    break;
                }
                if (nextAction == 0) {
                    return 0;
                }
                if (nextAction != 1) {
                    cout << "Invalid choice. Returning to Admin Menu.\n";
                }
            }
        }
        //Student
        else if (role == 2) {
            while (true) {
                cout << "\nStudent Menu\n";
                cout << "1. Display All Rooms\n";
                cout << "2. Submit Maintenance Request\n";
                cout << "3. Search Request by ID\n";
                cout << "4. Update Request Issue\n";
                cout << "5. Delete Request\n";
                cout << "6. Rank Rooms by Active Problems\n";
                cout << "0. Back to Role Menu\n";

                int choice = readInt("Enter your choice: ");
                int roomNum;
                int reqID;
                string issue;

                switch (choice) {
                case 0:
                    break;

                case 1:
                    coordinator.displayAllRooms();
                    break;

                case 2:
                    roomNum = readInt("Enter Room Number: ");
                    cout << "Enter your problem: ";
                    getline(cin >> ws, issue);
                    coordinator.submitRequest(roomNum, issue);
                    break;

                case 3:
                    reqID = readInt("Enter Request ID: ");
                    coordinator.searchRequest(reqID);
                    break;

                case 4:
                    reqID = readInt("Enter Request ID to update: ");
                    cout << "Enter the new problem description: ";
                    getline(cin >> ws, issue);
                    coordinator.updateRequest(reqID, issue);
                    break;

                case 5:
                    reqID = readInt("Enter Request ID to delete: ");
                    coordinator.deleteRequest(reqID);
                    break;

                case 6:
                    coordinator.rankRoomsByFaults();
                    break;

                default:
                    cout << "Invalid choice. Please choose from 0 to 6.\n";
                }

                if (choice == 0) {
                    break;
                }

                cout << "\n1. Return to Student Menu\n";
                cout << "2. Return to Role Menu\n";
                cout << "0. Exit\n";

                int nextAction = readInt("Enter your choice: ");

                if (nextAction == 2) {
                    break;
                }
                if (nextAction == 0) {
                    return 0;
                }
                if (nextAction != 1) {
                    cout << "Invalid choice. Returning to Student Menu.\n";
                }

            }
        }
        else {
            cout << "Invalid role. Please choose 0, 1, or 2.\n";
        }
    }

    return 0;
}


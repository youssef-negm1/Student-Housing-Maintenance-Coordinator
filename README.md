# Student Housing Maintenance Coordinator
**CS212 Data Structures — Project 109**

## Problem Definition
Dorm staff need a quick way to track which rooms exist, which maintenance requests are open, which have been completed, and which problems keep recurring. This console application models that workflow end to end in C++.

## Project Scope
The system manages dorm rooms and their maintenance requests. It does not include billing, tenant accounts, or scheduling of repair staff — only room registration, request tracking, and reporting.

---

## Data Structures Used

| Structure | Class | Role | Why it fits |
| :--- | :--- | :--- | :--- |
| **Singly Linked List** | `RoomList` | Stores every registered `DormRoom` | Rooms are added and removed often and don't need random access, so a list avoids the cost of shifting an array |
| **Queue (linked-node)** | `queue` | Holds `MaintenanceRequest` IDs waiting to be handled | Requests must be served in the order they were submitted (FIFO), matching a real maintenance workflow |
| **Stack (array-based)** | `Stack` | Remembers completed repair IDs | Only the most recently completed repair needs to be undone, which is exactly a LIFO operation |
| **Binary Search Tree** | `RequestBST` | Indexes every `MaintenanceRequest` by `requestID` | Lets the system insert, search, update, and delete a request in roughly O(log n) time instead of scanning a list |

All four structures are implemented manually (no `std::stack`, `std::queue`, `std::list`, or `std::map`) and are wired together inside one facade class, `MaintenanceCoordinator`, so a single action (like completing a repair) updates the queue, the stack, the BST, and the room's open-request count together.

---

## Searching / Sorting Algorithm
Room ranking (menu option 11) copies all rooms into a dynamic array and sorts it with **insertion sort**, descending by `openRequests`. Insertion sort was chosen because the room list is expected to stay small, and the algorithm is simple to implement and explain, with O(n²) worst case but close to O(n) when the list is nearly sorted already.

---

## Features (Menu)
1. Add Room
2. Remove Room *(blocked if the room still has open requests)*
3. Display All Rooms
4. Submit Maintenance Request
5. Process Next Request (FIFO)
6. Undo Last Repair (LIFO)
7. Search Request by ID (BST)
8. Update Request Issue
9. Delete Request
10. Display All Requests *(inorder + preorder)*
11. Rank Rooms by Active Problems *(insertion sort)*
12. Inspect System Status
13. Load Data
0. Exit

---

## Input Validation
`readInt()` and `clearInput()` guard every numeric menu choice: non-numeric input is rejected and re-prompted instead of crashing or looping forever. Business rules are also checked — for example, a room number must be greater than 0, a duplicate room cannot be re-added, and a room with open requests cannot be deleted.

---

## Setup
No external libraries are required beyond the C++ standard library (`<iostream>`, `<string>`).

**Compile**
```bash
g++ -o maintenance main.cpp
```

**Run**
```bash
./maintenance
```

In **Visual Studio**, open the file in a Console Application project and press **Start (F5)** or **Start Without Debugging (Ctrl+F5)**.

---

## Example Usage
```text
1. Add Room
Enter Room Number: 101
Enter Building Name: Building A
Room 101 added successfully.

4. Submit Maintenance Request
Enter Room Number: 101
Please enter your problem: Leaking faucet
Request 1 queued for room 101.

5. Process Next Request
Completed request 1 (room 101).
```
Name: Habiba Mohamed Abd-Elmonem Ali 200083594
Name: Maya Medhat Mostafa Hassan 200069131
Name: Youssef Ibrahim Fawzy Negm  20007182
Name: Mahmoud Awais Ahmed Mahmoud  200069164
Name: Raheem Mohamed Abdulrahim Sayed 200064817

6. Process Next Request
Completed request 1 (room 101).

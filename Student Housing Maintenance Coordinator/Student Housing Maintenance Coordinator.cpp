#include <iostream>
#include <string>
using namespace std;

struct DormRoom {
    int roomNumber = 0; //room number
    string building; //bulding name
    int openRequests=0;//number of active (uncompleted) maintenance requests for the room
    DormRoom* next = NULL;      // points to the next room
};

struct MaintenanceRequest {
    int requestID=0; //unique key for BST lookup/sorting and queue/stack tracking 
    int roomNumber=0; //link the request back to DormRoom in the linked list
    string issueDescription; //the problem
    string status; //completed or Pending 
};
class Stack {
private:      
    int stack[100] = {};
    int n = 100;
    int top = -1;
public:
    // check if the stack is empty
    bool isEmpty() {
        return top == -1;
    }
    // check if the stack is full
    bool isFull() {
        return top == n - 1;
    }
    // return the size of the stack
    int size() {
        return top + 1;
    }
    // push an element to the stack
    void push(int value) {
        if (isFull()) {
            cout << "Stack Overflow\n";
        }
        else {
            top++;
            stack[top] = value;
            cout << value << " pushed to stack\n";
        }
    }
    // remove an element from the stack
    int pop() {
        if (isEmpty()) {
            cout << "Stack Underflow\n";
            return -1;
        }
        else {
            int val = stack[top];
            cout << val << " popped from stack\n";
            top--;
            return val;
        }
    }
    // return the top element of the stack
    int topVal() {
        if (isEmpty()) {
            cout << "Stack is empty!\n";
            return -1;
        }

        return stack[top];
    }

    // display the elements of the stack
    void display() {
        if (isEmpty()) {
            cout << "Stack is empty\n";
        }
        else {
            cout << "Stack elements (top to bottom):\n";

            for (int i = top; i >= 0; i--) {
                cout << stack[i] << endl;
            }
        }
    };
};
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

// Remove any leftover characters from the input (like letters)
void clearInput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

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



//create node
struct node {
    int data;   //stores the requests
    node* next; //points to the next node
};
//queue class manages requests
class queue {
private:
    node* front;
    node* rear;
    int count;
public:
    //constructor initialize an empty queue
    queue() {
        front = nullptr;
        rear = nullptr;
        count = 0;
    }
    //adds a new request to the queue 
    void enqueue(int id) {
        node* newnode = new node();  //create a new node 
        newnode->data = id;          //stores the request id in the new node
        newnode->next = nullptr;

        //check if the queue is empty
        if (rear == nullptr) {
            front = newnode;  //the new node becomes the first node
            rear = newnode;   //the new node also becomes the last node
        }
        else {

            rear->next = newnode;  //connects to the new node
            rear = newnode;        //updates rear to point to the new last node
        }
        count++; // Increment the total number of elements in the queue
    }
    // remove the first request in the queue 

    int dequeue() {

        //check if the queue is empty
        if (front == nullptr) {
            cout << "queue is empty" << endl;
            return -1;
        }

        node* temp = front; //saves the address of the first node
        int removedID = front->data; // Store the request ID before deleting the node
        front = front->next;  //moves front to the next data

        //check if the queue became empty
        if (front == nullptr) {

            rear = nullptr; //resets rear because no nodes remain
        }
        delete temp;   // removed the node from the memory
        count--;      // Decrement the queue size counter
        return removedID; // Return the dequeued request ID
    }

    // Return the request ID at the front of the queue without removing it
    int frontVal() {
        // Return -1 if the queue has no pending requests
        if (front == nullptr) {
            return -1;
        }
        return front->data; // Return the ID stored in the front node
    }

    // Return the total number of requests currently waiting in the queue
    int size() {
        return count;
    }
    
    // checks if the queue contains no requests
    bool isEmpty() {
        return front == nullptr; // Returns true if the queue is empty
    }

    // display all requests in the queue
    void display() {

        if (front == nullptr) { // Checks if the queue is empty

            cout << "Queue is empty!" << endl; // Displays an empty message

            return; // Stops the function

        }

        node* temp = front;
        // Continue until the end of the queue
        while (temp != nullptr) {
            cout << temp->data << endl; // Prints the current request ID
            temp = temp->next; // Moves to the next node
        }
    }

    // Remove a specific request ID from the pending queue
    bool removeByID(int reqID) {
        node* current = front;
        node* previous = nullptr;

        while (current != nullptr) {
            if (current->data == reqID) {
                if (previous == nullptr) {
                    front = current->next;
                }
                else {
                    previous->next = current->next;
                }

                if (current == rear) {
                    rear = previous;
                }

                delete current;
                count--;

                if (front == nullptr) {
                    rear = nullptr;
                }

                return true;
            }

            previous = current;
            current = current->next;
        }

        return false;
    }

    // Destructor: free all remaining nodes in the queue to prevent memory leaks
    ~queue() {
        while (!isEmpty()) {
            dequeue();
        }
    }

};

// node of BST
struct RequestNode {
    MaintenanceRequest data;
    RequestNode* left;
    RequestNode* right;

    RequestNode(MaintenanceRequest request) {
        data = request;
        left = nullptr;
        right = nullptr;
    }
};

class RequestBST {
private:
    RequestNode* root = nullptr; // Root pointer of the Binary Search Tree

public:

// insert a request
RequestNode* insertRequest(RequestNode* root, MaintenanceRequest request) {
    if (root == nullptr) {
        return new RequestNode(request);
    }

    if (request.requestID < root->data.requestID) {
        root->left = insertRequest(root->left, request);
    }
    else if (request.requestID > root->data.requestID) {
        root->right = insertRequest(root->right, request);
    }
    else {
        cout << "Duplicate request ID\n";
    }

    return root;
}

// search for a request
RequestNode* searchRequest(RequestNode* root, int requestID) {
    if (root == nullptr || root->data.requestID == requestID) {
        return root;
    }

    if (requestID < root->data.requestID) {
        return searchRequest(root->left, requestID);
    }

    return searchRequest(root->right, requestID);
}

// inorder traversal
void inorderTraversal(RequestNode* root) {
    if (root == nullptr) {
        return;
    }

    inorderTraversal(root->left);

    cout << root->data.requestID << " "
        << root->data.roomNumber << " "
        << root->data.issueDescription << " "
        << root->data.status << endl;

    inorderTraversal(root->right);
}

// preorder traversal
void preorderTraversal(RequestNode* root) {
    if (root == nullptr) {
        return;
    }

    cout << root->data.requestID << " "
        << root->data.roomNumber << " "
        << root->data.issueDescription << " "
        << root->data.status << endl;

    preorderTraversal(root->left);
    preorderTraversal(root->right);
}

// find the smallest node
RequestNode* findSmallest(RequestNode* root) {
    while (root->left != nullptr) {
        root = root->left;
    }

    return root;
}

// delete a request
RequestNode* deleteRequest(RequestNode* root, int requestID) {
    if (root == nullptr) {
        return root;
    }

    if (requestID < root->data.requestID) {
        root->left = deleteRequest(root->left, requestID);
    }
    else if (requestID > root->data.requestID) {
        root->right = deleteRequest(root->right, requestID);
    }
    else {
        if (root->left == nullptr) {
            RequestNode* temp = root->right;
            delete root;
            return temp;
        }

        if (root->right == nullptr) {
            RequestNode* temp = root->left;
            delete root;
            return temp;
        }

        RequestNode* temp = findSmallest(root->right);
        root->data = temp->data;
        root->right = deleteRequest(root->right,
            temp->data.requestID);
    }

    return root;
}

// count nodes
int countRequests(RequestNode* root) {
    if (root == nullptr) {
        return 0;
    }

    return 1 + countRequests(root->left)
        + countRequests(root->right);
}

// calculate height
int treeHeight(RequestNode* root) {
    if (root == nullptr) {
        return 0;
    }

    int leftHeight = treeHeight(root->left);
    int rightHeight = treeHeight(root->right);

    if (leftHeight > rightHeight) {
        return leftHeight + 1;
    }

    return rightHeight + 1;
}

// delete the whole tree
void deleteTree(RequestNode* root) {
    if (root == nullptr) {
        return;
    }

    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

// Insert a new request (returns false if ID already exists)
bool insert(MaintenanceRequest req) {
    if (searchRequest(root, req.requestID) != nullptr) {
        return false;
    }
    root = insertRequest(root, req);
    return true;
}

// Search for a request by ID and return pointer to its data (or nullptr)
MaintenanceRequest* search(int reqID) {
    RequestNode* found = searchRequest(root, reqID);
    if (found == nullptr) {
        return nullptr;
    }
    return &(found->data);
}

// Remove a request from the BST by ID
void remove(int reqID) {
    root = deleteRequest(root, reqID);
}

// Display requests sorted by ID (Inorder)
void displayInorder() {
    if (root == nullptr) {
        cout << "No requests in tree.\n";
        return;
    }
    inorderTraversal(root);
}

//  Display tree structure (Preorder)
void displayPreorder() {
    if (root == nullptr) {
        cout << "No requests in tree.\n";
        return;
    }
    preorderTraversal(root);
}

//  Destructor: free all BST nodes when RequestBST is destroyed
~RequestBST() {
    deleteTree(root);
    root = nullptr;
}
};

// Coordinates room management, request tracking, and repair history
class MaintenanceCoordinator {
private:
    RoomList rooms;           // Linked list of all dorm rooms
    queue pendingQueue;       // FIFO queue for incoming requests
    RequestBST requestIndex;  // BST for fast request lookup by ID
    Stack completedStack;     // LIFO stack for undo history
    int nextReqID = 0;        //counter for the request ID
    bool sampleDataLoaded = false;  // to add data simpale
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
        cout << "Request " << reqID << " queued for room " << roomNum << ".\n";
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

    // Delete a request from the BST and update room fault count if it was pending
    // Delete a pending request from the queue and the BST
    void deleteRequest(int reqID) {
        MaintenanceRequest* req = requestIndex.search(reqID);

        if (req == nullptr) {
            cout << "Request " << reqID << " not found.\n";
            return;
        }

        if (req->status != "Pending") {
            cout << "Only pending requests can be deleted.\n";
            return;
        }

        if (!pendingQueue.removeByID(reqID)) {
            cout << "Request " << reqID
                << " was not found in the pending queue.\n";
            return;
        }

        DormRoom* room = rooms.findRoom(req->roomNumber);

        if (room != nullptr && room->openRequests > 0) {
            room->openRequests--;
        }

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
    }

    // Load sample rooms and maintenance requests once
    void loadSampleData() {
        if (sampleDataLoaded) {
            cout << "Sample data is already loaded.\n";
            return;
        }

        if (rooms.getSize() > 0 || nextReqID != 0) {
            cout << "Load sample data before adding rooms or requests.\n";
            return;
        }

        nextReqID = 999;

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
        submitRequest(106, "Power Supply needs repair");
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
int main() {
    MaintenanceCoordinator coordinator;
    int choice;
    while (true) {
        cout << "   Maintenance Coordinator Menu\n\n";
        cout << "Choose from the menu\n";
        cout << "1. Add Room\n";
        cout << "2. Remove Room\n";
        cout << "3. Display All Rooms\n";
        cout << "4. Submit Maintenance Request\n";
        cout << "5. Process Next Request\n";
        cout << "6. Undo Last Repair\n";
        cout << "7. Search Request by ID\n";
        cout << "8. Update Request Issue\n";
        cout << "9. Delete Request\n";
        cout << "10. Display All Requests\n";
        cout << "11. Rank Rooms by Active Problems\n";
        cout << "12. Inspect System Status\n";
        cout << "13. Load Sample Data\n";
        cout << "0. Exit\n";
        cout << "ENTER YOUR CHOICE.\n";
        if (!(cin >> choice)) {
            cin.clear();
            clearInput();
            cout << "Invalid Input Please Enter a Number From 0 to 13.\n";
            continue;
        }
        if (choice == 0) {
            cout << "Exiting....\n ";
            break;
        }
        int roomNum, reqID;
        string building, issue;
        switch (choice) {
        case 1:
            roomNum = readInt("Enter Room Number: ");
            cout << "Enter Building Name: ";
            getline(cin >> ws, building);
            coordinator.addRoom(roomNum, building);
            break;
            
        case 2:
            roomNum = readInt("Enter Room Number to remove: ");
            coordinator.removeRoom(roomNum);
            break;

        case 3:
            coordinator.displayAllRooms();
            break;
            
        case 4:
            roomNum = readInt("Enter Room Number: ");
            cout << "Please enter your problem ";
            getline(cin >> ws, issue);
            coordinator.submitRequest(roomNum, issue);
                break;

        case 5:
            coordinator.processNextRequest();
            break;

        case 6: 
            coordinator.undoLastRepair();
            break;

        case 7:
            reqID = readInt("Please Enter Request ID: ");
            coordinator.searchRequest(reqID);
            break;

        case 8:
            reqID = readInt("Enter the Request ID to update: ");
            cout << "Enter The New Problem Description: ";
            getline(cin >> ws, issue);
            coordinator.updateRequest(reqID, issue);
            break;

        case 9:
            reqID = readInt("Enter Request ID to delete: ");
            coordinator.deleteRequest(reqID);
            break;
            
        case 10:
            coordinator.displayAllRequests();
            break;

        case 11:
            coordinator.rankRoomsByFaults();
            break;

        case 12:
            coordinator.inspectSystemStatus();
            cout << "\n";
            break;
        case 13:
            coordinator.loadSampleData();
            break;
            
        default:
            cout << "Invalid Choice Please enter a number from 0 to 13.\n";
            continue;
        }
        int nextAction;
        while (true) {
            cout << "1. Return to main menu\n";
            cout << "0. Exit\n";
        
        if (cin >> nextAction && (nextAction == 1 || nextAction == 0)) {
            break;
        }
        cin.clear();
        clearInput();
        cout << "Invalid input please enter 1 or 0 \n";

    }
    if (nextAction == 0) {
        cout << "Exiting....\n";
        break;
    }
}
return 0;
}

#pragma once
#include <iostream>
#include <string>
using namespace std;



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

    // Remove a request from the queue by its ID
    bool removeByID(int id) {
        node* current = front;
        node* previous = nullptr;

        while (current != nullptr && current->data != id)  // Find the request in the queue
        {
            previous = current;
            current = current->next;
        }

        if (current == nullptr)// Stop if the request is not in the queue
        {
            return false;
        }

        if (previous == nullptr) // Move the front to the next request
        {
            front = current->next;
        }
        else 
        {
            previous->next = current->next;
        }

        if (current == rear) // Move the rear to the previous request
        {
            rear = previous;
        }
        // Delete the request and update the queue size
        delete current;
        count--;
        return true;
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

    // Destructor: free all remaining nodes in the queue to prevent memory leaks
    ~queue() {
        while (!isEmpty()) {
            dequeue();
        }
    }

};

#pragma once
#include <iostream>  
using namespace std;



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


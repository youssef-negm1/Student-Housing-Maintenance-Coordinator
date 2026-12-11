#pragma once
#include <iostream>  
#include <string>
using namespace std;

struct DormRoom {
    int roomNumber = 0; //room number
    string building; //bulding name
    int openRequests = 0;//number of active (uncompleted) maintenance requests for the room
    DormRoom* next = NULL;      // points to the next room
};


struct MaintenanceRequest {
    int requestID = 0; //unique key for BST lookup/sorting and queue/stack tracking 
    int roomNumber = 0; //link the request back to DormRoom in the linked list
    string issueDescription; //the problem
    string status; //completed or Pending 
};

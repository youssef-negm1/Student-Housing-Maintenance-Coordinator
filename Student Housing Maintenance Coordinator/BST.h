#pragma once
#include <iostream>
#include <string>
#include "Models.h"

using namespace std;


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

        cout << "Request ID: " << root->data.requestID
            << " | Room: " << root->data.roomNumber
            << " | Issue: " << root->data.issueDescription
            << " | Status: " << root->data.status << endl;

        inorderTraversal(root->right);
    }

    // preorder traversal
    void preorderTraversal(RequestNode* root) {
        if (root == nullptr) {
            return;
        }

        cout << "Request ID: " << root->data.requestID
            << " | Room: " << root->data.roomNumber
            << " | Issue: " << root->data.issueDescription
            << " | Status: " << root->data.status << endl;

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

    int countRequests() {
        return countRequests(root);
    }

    int treeHeight() {
        return treeHeight(root);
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


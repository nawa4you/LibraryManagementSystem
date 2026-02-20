
#ifndef AVLTREE_H
#define AVLTREE_H

#include <algorithm> 
#include <iostream>

template <typename T>
class AVLTree {
public:
    struct Node {
        T data;
        Node* left;
        Node* right;
        int height;

        Node(T val) : data(val), left(nullptr), right(nullptr), height(1) {}
    };

    Node* root;

    
    int getHeight(Node* node) {
        if (node == nullptr) return 0;
        return node->height;
    }

    int getBalance(Node* node) {
        if (node == nullptr) return 0;
        return getHeight(node->left) - getHeight(node->right);
    }

    // rotation
    Node* rightRotate(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = std::max(getHeight(y->left), getHeight(y->right)) + 1;
        x->height = std::max(getHeight(x->left), getHeight(x->right)) + 1;

        return x;
    }

    Node* leftRotate(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = std::max(getHeight(x->left), getHeight(x->right)) + 1;
        y->height = std::max(getHeight(y->left), getHeight(y->right)) + 1;

        return y;
    }

    // insert
    Node* insert(Node* node, T data) {
        if (node == nullptr) return new Node(data);

        if (data.getID() < node->data.getID())
            node->left = insert(node->left, data);
        else if (data.getID() > node->data.getID())
            node->right = insert(node->right, data);
        else
            return node; 

        node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
        int balance = getBalance(node);

        // Balancing
        if (balance > 1 && data.getID() < node->left->data.getID())
            return rightRotate(node);
        if (balance < -1 && data.getID() > node->right->data.getID())
            return leftRotate(node);
        if (balance > 1 && data.getID() > node->left->data.getID()) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        if (balance < -1 && data.getID() < node->right->data.getID()) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        return node;
    }
     
    void inOrderDisplay(Node* node) {
        if (node == nullptr) return;
        inOrderDisplay(node->left);  // Left
        node->data.display();        // Node  
        inOrderDisplay(node->right); // Right
    }

public:
    AVLTree() : root(nullptr) {}

    // public wrappers

    //  Insert
    void insert(T data) {
        root = insert(root, data);
    }

    //  Display
    void displayAll() {
        if (root == nullptr) {
            std::cout << " (Empty) \n";
            return;
        }
        inOrderDisplay(root);
    }

    // Search (The new part)
    T* search(int id) {
        Node* current = root;
        while (current != nullptr) {
            if (id == current->data.getID()) {
                return &current->data; // Found: Return pointer to data
            }
            else if (id < current->data.getID()) {
                current = current->left;
            }
            else {
                current = current->right;
            }
        }
        return nullptr; 
    }
};

#endif
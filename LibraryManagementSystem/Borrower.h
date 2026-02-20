#ifndef BORROWER_H
#define BORROWER_H

#include <iostream>
#include <string>

class Borrower {
private:
    int id;
    std::string name;

    // Dynamic Array Variables [cite: 42-43]
    int* loanHistory;
    int capacity;
    int currentSize;

public:
    // Constructor
    Borrower(int id, std::string name);

    

    // Getters
    int getID() const;
    std::string getName() const;

    // Dynamic Array Methods
    bool borrowBook(int bookID); 
    void returnBook(int bookID);   
    void display() const;   
    Borrower() : id(0), name(""), loanHistory(nullptr), capacity(0), currentSize(0) {}


};

#endif
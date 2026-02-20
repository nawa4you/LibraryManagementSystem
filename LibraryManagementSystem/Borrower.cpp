#include "Borrower.h"
#include <iostream>

// Constructor 
Borrower::Borrower(int id, std::string name) {
    this->id = id;
    this->name = name;
    this->capacity = 5;       // Initial capacity 5 books can be borrowed
    this->currentSize = 0;    
    this->loanHistory = new int[capacity];  
}

int Borrower::getID() const { return id; }
std::string Borrower::getName() const { return name; }

// Method to add book ID to history
bool Borrower::borrowBook(int bookID) {
    if (currentSize >= capacity) {
        return false; 
    }

    loanHistory[currentSize] = bookID;
    currentSize++;
    return true;
}


void Borrower::display() const {
    std::cout << "ID: " << id << " | Name: " << name << "\n";
    std::cout << "   Loaned Book IDs: ";

    if (currentSize == 0) {
        std::cout << "No loans";
    }
    else {
       
        for (int i = 0; i < currentSize; i++) {
            std::cout << loanHistory[i] << (i < currentSize - 1 ? ", " : "");
        }
    }
    std::cout << "\n-----------------------------------\n";
}


// Method to remove a book ID from history (Shift Left Logic)
void Borrower::returnBook(int bookID) {
    int foundIndex = -1;

    // find the book in the dynamic array
    for (int i = 0; i < currentSize; i++) {
        if (loanHistory[i] == bookID) {
            foundIndex = i;
            break;
        }
    }

    // shift Left to fill the gap
    if (foundIndex != -1) {
        for (int j = foundIndex; j < currentSize - 1; j++) {
            loanHistory[j] = loanHistory[j + 1];
        }
        currentSize--; // Decrease the active size of the array
        std::cout << "   [Borrower Record]: Book ID " << bookID << " removed from history.\n";
    }
    else {
        std::cout << "   [Borrower Record Warning]: This borrower does not have Book ID " << bookID << ".\n";
    }
}


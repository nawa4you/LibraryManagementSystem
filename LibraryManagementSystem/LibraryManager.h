#ifndef LIBRARYMANAGER_H
#define LIBRARYMANAGER_H

#include <iostream>
#include <string>
#include <queue> 
#include "AVLTree.h"
#include "Book.h"
#include "Borrower.h"

// priority queue struct
struct OverdueRecord {
    int bookID;
    int daysOverdue;

    
    bool operator<(const OverdueRecord& other) const {
        return daysOverdue < other.daysOverdue;
    }
};

class LibraryManager {
private:
    AVLTree<Book> bookTree;
    AVLTree<Borrower> borrowerTree;
    std::priority_queue<OverdueRecord> overdueQueue;


    bool checkBookExists(int id) {
        return bookTree.search(id) != nullptr;
    }

    bool checkBorrowerExists(int id) {
        return borrowerTree.search(id) != nullptr;
    }

public:
    

    //checks if the book ID already exists to prevent duplicates when creating new book. i didnt use auto gen id / GUID as it is a bit harder to implement
    void addBook(int id, std::string title, std::string author) {
        if (checkBookExists(id)) {
            std::cout << "Error: Book ID " << id << " already exists in the system.\n";
            return;
        }
        Book newBook(id, title, author);
        bookTree.insert(newBook);
        std::cout << "Success: Book '" << title << "' added to inventory.\n";
    }
 // Adds a new borrower... verifies that the ID is unique before insertion
    void addBorrower(int id, std::string name) {
        if (checkBorrowerExists(id)) {
            std::cout << "Error: Borrower ID " << id << " already exists.\n";
            return;
        }
        Borrower newBorrower(id, name);
        borrowerTree.insert(newBorrower);
        std::cout << "Success: Borrower '" << name << "' registered.\n";
    }

   





 
    Book* getBookByID(int id) {
        return bookTree.search(id);
    }

 
    Borrower* getBorrowerByID(int id) {
        return borrowerTree.search(id);
    }


    // Handles the transaction of lending a book
    void issueBook(int bookID, int borrowerID) {
       
        if (!checkBookExists(bookID)) {
            std::cout << "Error: Book ID " << bookID << " not found.\n";
            return;
        }
        if (!checkBorrowerExists(borrowerID)) {
            std::cout << "Error: Borrower ID " << borrowerID << " not found.\n";
            return;
        }

        Book* book = getBookByID(bookID);
        Borrower* borrower = getBorrowerByID(borrowerID);

        if (!book->checkAvailability()) {
            std::cout << "Error: Book '" << book->getTitle() << "' is already checked out.\n";
            return;
        }

        // Add to array and update availability atomically
        if (borrower->borrowBook(bookID)) {
            book->setAvailability(false);
            std::cout << "Success: Book issued to " << borrower->getName() << ".\n";
        }
        else {
            std::cout << "Error: Borrower " << borrower->getName() << " has reached the 5-book limit.\n";
        }
    }

    // Processes the return of a borrowed book
    void returnBook(int bookID, int borrowerID) {
        if (!checkBookExists(bookID) || !checkBorrowerExists(borrowerID)) {
            std::cout << "Error: Invalid Book or Borrower ID.\n";
            return;
        }

        Book* book = getBookByID(bookID);
        Borrower* borrower = getBorrowerByID(borrowerID);

        // Remove from dynamic array
        borrower->returnBook(bookID);

        // Update Book availability
        book->setAvailability(true);
        std::cout << "Success: Book '" << book->getTitle() << "' returned.\n";
    }

   

    // mark book as overdue...using bookid and daysOverdue params
    void registerOverdueBook(int bookID, int daysOverdue) {
        if (!checkBookExists(bookID)) {
            std::cout << "Error: Book ID " << bookID << " does not exist.\n";
            return;
        }

        Book* book = getBookByID(bookID);
        if (book->checkAvailability()) {
            std::cout << "Error: Book is currently available, it cannot be overdue.\n";
            return;
        }

        overdueQueue.push({ bookID, daysOverdue });
        std::cout << "ALERT: Fine recorded! Added to Overdue Priority Queue (" << daysOverdue << " days late).\n";
    }

  
    void processOverdueFines() {
        if (overdueQueue.empty()) {
            std::cout << "No overdue fines pending.\n";
            return;
        }

        OverdueRecord top = overdueQueue.top();
        overdueQueue.pop();

        std::cout << "\nprocessing fine...based on hugh priority\n";

        
        Book* book = getBookByID(top.bookID);

        if (book != nullptr) {
            std::cout << "Book Details: '" << book->getTitle() << "' by " << book->getAuthor() << " (ID: " << top.bookID << ")\n";
        }
        else {
            std::cout << "Book ID: " << top.bookID << " (Record not found in current inventory)\n";
        }

        std::cout << "Severity: " << top.daysOverdue << " days overdue.\n";







        // for the penalty, i assumed a standard fine rate ( 500 per day)
        int fineAmount = top.daysOverdue * 500; //top is the top of the overdue queue

        std::cout << "Actions Taken:\n";
        std::cout << "\n-Borrower account flagged.\n";
        std::cout << "-Fine of " << fineAmount << " applied to borrower's account.\n";
        std::cout << "-Automated notification sent to borrower.\n";
        std::cout << "\nStatus: Resolved and removed from Priority Queue.\n";
        std::cout << "----------------------------------------\n";
    }

    

    void displayAllBooks() {
        std::cout << "\nBook Inventory=>\n";
        bookTree.displayAll();
    }


    void displayAllBorrowers() {
        std::cout << "\Borrower List=>\n";
        borrowerTree.displayAll();
    }
};

#endif
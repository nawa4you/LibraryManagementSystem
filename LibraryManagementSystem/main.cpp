#include <iostream>
#include <string>
#include "LibraryManager.h"


void printMenu() {
    std::cout << "\n                    LIBRARY SYSTEM \n";
    std::cout << "\+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++x\n";
    std::cout << "1.        Display Menu                                       +\n";
    std::cout << "2.        Add Book                                           +\n";
    std::cout << "3.        Add Borrower                                       +\n";
    std::cout << "4.        Issue Book                                         +\n";
    std::cout << "5.        Return Book                                        +\n";
    std::cout << "6.        Display Inventory                                  +\n";
    std::cout << "7.        Display Borrowers                                  +\n";
    std::cout << "8.        Exit                                               +\n";
    std::cout << "9.        overview of fine / overdue books                   +\n";
    std::cout << "        +++++++++++++++++++++++++++++++++++++++++++++++++++++x\n";
    std::cout << "Enter your choice: ";
}

int main() {
    LibraryManager libManager;
    int choice;

    
    int bookID, borrowerID, days;  
    std::string title, author, name;

    do {
        printMenu();
        std::cin >> choice;

        // Fix for infinite loop if user enters non-integer
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(32767, '\n');
            choice = -1;  //used ai for this implementation
        }

        switch (choice) {
        case 1:
            // Menu is already printed
            break;

        case 2: // Add Book
            std::cout << "Enter Book ID: ";
            std::cin >> bookID;
            std::cin.ignore(); // to clear newline buffer error
            std::cout << "Enter Title: ";
            std::getline(std::cin, title);
            std::cout << "Enter Author: ";
            std::getline(std::cin, author);

            libManager.addBook(bookID, title, author);
            break;

        case 3: 
            std::cout << "Enter Borrower ID: ";
            std::cin >> borrowerID; 
            std::cin.ignore();
            std::cout << "Enter Name: ";
            std::getline(std::cin, name);

            libManager.addBorrower(borrowerID, name);
            break;

        case 4: 
            std::cout << "\n--- CURRENT SYSTEM RECORDS ---\n";
            libManager.displayAllBorrowers(); 
            libManager.displayAllBooks();     
            std::cout << "\n------------------------------\n";

            std::cout << "Enter Book ID to Issue: ";
            std::cin >> bookID;
            std::cout << "Enter Borrower ID: ";
            std::cin >> borrowerID;

            libManager.issueBook(bookID, borrowerID);
            break;

        case 5: 
            std::cout << "Enter Book ID to Return: ";
            std::cin >> bookID;
            std::cout << "Enter Borrower ID: ";
            std::cin >> borrowerID;
            std::cout << "Enter Days Overdue (0 if on time): ";
            std::cin >> days;

            // First, return the book
            libManager.returnBook(bookID, borrowerID);

            // Then, if it's late, register it in the priority queue
            if (days > 0) {
                
                libManager.registerOverdueBook(bookID, days);
                libManager.returnBook(bookID, borrowerID);
            }
            else {
                libManager.returnBook(bookID, borrowerID);
            }
            break;

        case 6: 
            libManager.displayAllBooks(); 
            break;

        case 7: 
            libManager.displayAllBorrowers(); 
            break;

        case 8:
            std::cout << "Exiting system. Goodbye!\n";
            break;

        case 9:  
            libManager.processOverdueFines();
            break;

        default:
            std::cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 8);

    return 0;
}
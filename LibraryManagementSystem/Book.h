#ifndef BOOK_H
#define BOOK_H

#include <iostream>
#include <string>

class Book {
private:
    int id;
    std::string title;
    std::string author;
    bool isAvailable; // True if available, False if checked out

public:
    // Constructor strictly as defined in PDF Part 1.1
    Book(int id, const std::string& bookTitle, const std::string& bookAuthor);

    // Getters
    int getID() const;
    std::string getTitle() const;
    std::string getAuthor() const;
    bool checkAvailability() const;

    // Setter for availability
    void setAvailability(bool status);

    void display() const;
};

#endif

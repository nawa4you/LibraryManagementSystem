#include "Book.h"

Book::Book(int id, const std::string& bookTitle, const std::string& bookAuthor) {
    this->id = id;
    this->title = bookTitle;
    this->author = bookAuthor;
    this->isAvailable = true; 
}

int Book::getID() const { return id; }
std::string Book::getTitle() const { return title; }
std::string Book::getAuthor() const { return author; }
bool Book::checkAvailability() const { return isAvailable; }

void Book::setAvailability(bool status) {
    this->isAvailable = status;
}
void Book::display() const {
    std::cout << "ID: " << id
        << " Title: " << title
        << " Author: " << author
        << " Status: " << (isAvailable ? "Available" : "Checked Out")
        << std::endl;
}
#include "Book.h"
#include <iostream>
#include <sstream>
using namespace std;

Book::Book() {
    isbn = 0;
    title = "";
    author = "";
    description = "";
    publicationYear = 0;
    borrowed = false;
    borrowedByUsername = "";
    daysBorrowed = 0;
}

Book::Book(long long isbn, string title, string author, string description, int publicationYear) {
    this->isbn = isbn;
    this->title = title;
    this->author = author;
    this->description = description;
    this->publicationYear = publicationYear;
    borrowed = false;
    borrowedByUsername = "";
    daysBorrowed = 0;
}

long long Book::getISBN() const { return isbn; }
string Book::getTitle() const { return title; }
string Book::getAuthor() const { return author; }
string Book::getDescription() const { return description; }
int Book::getPublicationYear() const { return publicationYear; }
bool Book::isBorrowed() const { return borrowed; }
string Book::getBorrowedByUsername() const { return borrowedByUsername; }
int Book::getDaysBorrowed() const { return daysBorrowed; }

void Book::borrowBook(string username) {
    borrowed = true;
    borrowedByUsername = username;
    daysBorrowed = 14;
}

void Book::returnBook() {
    borrowed = false;
    borrowedByUsername = "";
    daysBorrowed = 0;
}

void Book::extendLoan(int extraDays) {
    if (borrowed) {
        daysBorrowed += extraDays;
    }
}

void Book::updateStatus(bool borrowedStatus, string username, int days) {
    borrowed = borrowedStatus;
    borrowedByUsername = username;
    daysBorrowed = days;
}

string Book::toFileLine() const {
    stringstream ss;
    ss << isbn << "|" << title << "|" << author << "|" << description << "|"
       << publicationYear << "|" << borrowed << "|" << borrowedByUsername << "|" << daysBorrowed;
    return ss.str();
}

Book Book::fromFileLine(string line) {
    stringstream ss(line);
    string part;
    string parts[8];
    int index = 0;

    while (getline(ss, part, '|') && index < 8) {
        parts[index] = part;
        index++;
    }

    if (index < 5) {
        return Book();
    }

    Book b(stoll(parts[0]), parts[1], parts[2], parts[3], stoi(parts[4]));
    if (index >= 8) {
        b.updateStatus(stoi(parts[5]) != 0, parts[6], stoi(parts[7]));
    }
    return b;
}

void Book::display() const {
    cout << "ISBN: " << isbn << endl;
    cout << "Title: " << title << endl;
    cout << "Author: " << author << endl;
    cout << "Description: " << description << endl;
    cout << "Year: " << publicationYear << endl;
    cout << "Status: " << (borrowed ? "Borrowed" : "Available") << endl;
    if (borrowed) {
        cout << "Borrowed by: " << borrowedByUsername << endl;
        cout << "Loan days: " << daysBorrowed << endl;
    }
    cout << "-----------------------------" << endl;
}

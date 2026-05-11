#include "Book.h"
#include <iostream>
#include <sstream>
#include<vector>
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

    ss << isbn << ","
        << "\"" << title << "\","
        << "\"" << author << "\","
        << "\"" << description << "\","
        << publicationYear << ","
        << borrowed << ","
        << borrowedByUsername << ","
        << daysBorrowed;

    return ss.str();
}


Book Book::fromFileLine(string line) {
    vector<string> fields;
    string field;
    bool inQuotes = false;

    for (size_t i = 0; i < line.size(); i++) {
        char c = line[i];

        if (c == '"') {
            inQuotes = !inQuotes;
        }
        else if (c == ',' && !inQuotes) {
            fields.push_back(field);
            field.clear();
        }
        else {
            field += c;
        }
    }
    fields.push_back(field);

    //  SAFETY CHECK
    if (fields.size() < 8) {
        return Book(); // skip bad row
    }

    try {
        long long isbn = stoll(fields[0]);
        string title = fields[1];
        string author = fields[2];
        string description = fields[3];
        int year = stoi(fields[4]);

        Book b(isbn, title, author, description, year);

        bool borrowed = (fields[5] == "1");
        string username = fields[6];
        int days = stoi(fields[7]);

        b.updateStatus(borrowed, username, days);

        return b;
    }
    catch (...) {
        // If ANY conversion fails → skip row safely
        return Book();
    }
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

#ifndef BOOK_H
#define BOOK_H

#include <string>
using namespace std;

class Book {
private:
    long long isbn;
    string title;
    string author;
    string description;
    int publicationYear;
    bool borrowed;
    string borrowedByUsername;
    int daysBorrowed;

public:
    Book();
    Book(long long isbn, string title, string author, string description, int publicationYear);

    long long getISBN() const;
    string getTitle() const;
    string getAuthor() const;
    string getDescription() const;
    int getPublicationYear() const;
    bool isBorrowed() const;
    string getBorrowedByUsername() const;
    int getDaysBorrowed() const;

    void borrowBook(string username);
    void returnBook();
    void extendLoan(int extraDays);
    void updateStatus(bool borrowedStatus, string username, int days);

    string toFileLine() const;
    static Book fromFileLine(string line);
    void display() const;
};

#endif

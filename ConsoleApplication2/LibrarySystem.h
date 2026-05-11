#ifndef LIBRARY_SYSTEM_H
#define LIBRARY_SYSTEM_H

#include "Book.h"
#include "User.h"
#include "HashTable.h"
#include <vector>
#include <string>
using namespace std;

class LibrarySystem {
private:
    vector<Book> books;
    vector<User*> users;
    HashTable bookHash;

    int findUserIndex(string username) const;
    void rebuildHashTable();
    void seedDefaultDataIfEmpty();
    void memberMenu(User* user);
    void employeeMenu(User* user);
    void adminMenu(User* user);

public:
    LibrarySystem();
    ~LibrarySystem();

    void loadBooks();
    void saveBooks() const;
    void loadUsers();
    void saveUsers() const;
    void loadAll();
    void saveAll() const;

    User* login();
    void registerMember();
    void run();

    void viewCatalog() const;
    void addBookInteractive();
    void removeBookInteractive();
    void addEmployeeInteractive();
    void removeEmployeeInteractive();
    void borrowBookInteractive(User* user);
    void returnBookInteractive(User* user);
    void grantExtensionInteractive();
    void updateStatusInteractive();
    void linearSearchInteractive();
    void binarySearchInteractive();
    void hashSearchInteractive();
    void sortByISBNInsertion();
    void sortByAuthorMerge();
    void sortByYearQuick();
    void runStressTest();
    void linearISBNSearchInteractive();

};

#endif

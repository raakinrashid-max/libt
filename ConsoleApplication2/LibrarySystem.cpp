#include "LibrarySystem.h"
#include "Algorithms.h"
#include "PerformanceMonitor.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <ctime>
using namespace std;

LibrarySystem::LibrarySystem() : bookHash(211) {
    srand((unsigned int)time(0));
}

LibrarySystem::~LibrarySystem() {
    for (int i = 0; i < (int)users.size(); i++) {
        delete users[i];
    }
}


void LibrarySystem::loadAll() {
    loadBooks();
    loadUsers();
    seedDefaultDataIfEmpty();

    if (!books.empty()) {
        Algorithms::mergeSortByISBN(books, 0, (int)books.size() - 1);
    }

    rebuildHashTable();
}


void LibrarySystem::saveAll() const {
    saveBooks();
    saveUsers();
}


void LibrarySystem::loadBooks() {
    ifstream file("books.csv");

    string line;

    // skip header
    getline(file, line);

    while (getline(file, line)) {
        Book b = Book::fromFileLine(line);
        books.push_back(b);
    }

    file.close();
}


void LibrarySystem::saveBooks() const {
    ofstream file("books.csv");
    for (int i = 0; i < (int)books.size(); i++) {
        file << books[i].toFileLine() << endl;
    }
    file.close();
}

void LibrarySystem::loadUsers() {
    for (int i = 0; i < (int)users.size(); i++) delete users[i];
    users.clear();

    ifstream file("users.txt");
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string role, username, password, name;
        getline(ss, role, '|');
        getline(ss, username, '|');
        getline(ss, password, '|');
        getline(ss, name, '|');

        if (role == "MEMBER") users.push_back(new LibraryMember(username, password, name));
        else if (role == "EMPLOYEE") users.push_back(new Employee(username, password, name));
        else if (role == "ADMIN") users.push_back(new Admin(username, password, name));
    }
    file.close();
}

void LibrarySystem::saveUsers() const {
    ofstream file("users.txt");
    for (int i = 0; i < (int)users.size(); i++) {
        file << users[i]->toFileLine() << endl;
    }
    file.close();
}

void LibrarySystem::seedDefaultDataIfEmpty() {
    if (users.size() == 0) {
        users.push_back(new Admin("admin", "admin123", "Default Admin"));
        users.push_back(new Employee("emp", "emp123", "Default Employee"));
        users.push_back(new LibraryMember("member", "member123", "Default Member"));
    }

    if (books.size() == 0) {
        books.push_back(Book(9780131103627, "The C Programming Language", "Kernighan", "Programming classic", 1988));
        books.push_back(Book(9780321563842, "Effective C++", "Meyers", "C++ best practices", 2005));
        books.push_back(Book(9780262033848, "Introduction to Algorithms", "Cormen", "Algorithms and data structures", 2009));
        books.push_back(Book(9780132350884, "Clean Code", "Martin", "Software design and readability", 2008));
        books.push_back(Book(9780201633610, "Design Patterns", "Gamma", "Object oriented reusable design", 1994));
        Algorithms::insertionSortByISBN(books);
    }
}

int LibrarySystem::findUserIndex(string username) const {
    for (int i = 0; i < (int)users.size(); i++) {
        if (users[i]->getUsername() == username) return i;
    }
    return -1;
}

void LibrarySystem::rebuildHashTable() {
    bookHash.clear();
    for (int i = 0; i < (int)books.size(); i++) {
        bookHash.insert(books[i].getISBN(), i);
    }
}

User* LibrarySystem::login() {
    string username, password;
    cout << "Username: ";
    cin >> username;
    cout << "Password: ";
    cin >> password;

    int index = findUserIndex(username);
    if (index != -1 && users[index]->checkPassword(password)) {
        cout << "Login successful. Role: " << users[index]->getRole() << endl;
        return users[index];
    }
    cout << "Invalid login.\n";
    return nullptr;
}

void LibrarySystem::registerMember() {
    string username, password, name;
    cout << "Choose username: ";
    cin >> username;
    if (findUserIndex(username) != -1) {
        cout << "Username already exists.\n";
        return;
    }
    cout << "Choose password: ";
    cin >> password;
    cin.ignore();
    cout << "Full name: ";
    getline(cin, name);
    users.push_back(new LibraryMember(username, password, name));
    saveUsers();
    cout << "Member registered.\n";
}

void LibrarySystem::viewCatalog() const {
    if (books.size() == 0) {
        cout << "No books found.\n";
        return;
    }
    for (int i = 0; i < (int)books.size(); i++) {
        cout << "Index: " << i << endl;
        books[i].display();
    }
}

void LibrarySystem::addBookInteractive() {
    long long isbn;
    string title, author, description;
    int year;
    cout << "ISBN number: ";
    cin >> isbn;
    cin.ignore();
    cout << "Title: ";
    getline(cin, title);
    cout << "Author: ";
    getline(cin, author);
    cout << "Description: ";
    getline(cin, description);
    cout << "Publication year: ";
    cin >> year;

    books.push_back(Book(isbn, title, author, description, year));
    Algorithms::insertionSortByISBN(books);
    rebuildHashTable();
    saveBooks();
    cout << "Book added and catalog re-sorted by ISBN using insertion sort.\n";
}

void LibrarySystem::removeBookInteractive() {
    long long isbn;
    cout << "ISBN to remove: ";
    cin >> isbn;
   
    int index = Algorithms::binarySearchISBN(books, isbn);
    if (index == -1) {
        cout << "Book not found.\n";
        return;
    }
    books.erase(books.begin() + index);
    rebuildHashTable();
    saveBooks();
    cout << "Book removed.\n";
}

void LibrarySystem::addEmployeeInteractive() {
    string username, password, name;
    cout << "New employee username: ";
    cin >> username;
    if (findUserIndex(username) != -1) {
        cout << "Username already exists.\n";
        return;
    }
    cout << "Password: ";
    cin >> password;
    cin.ignore();
    cout << "Full name: ";
    getline(cin, name);
    users.push_back(new Employee(username, password, name));
    saveUsers();
    cout << "Employee added.\n";
}

void LibrarySystem::removeEmployeeInteractive() {
    string username;
    cout << "Employee username to remove: ";
    cin >> username;
    int index = findUserIndex(username);
    if (index == -1 || users[index]->getRole() != "EMPLOYEE") {
        cout << "Employee not found or user is not a regular employee.\n";
        return;
    }
    delete users[index];
    users.erase(users.begin() + index);
    saveUsers();
    cout << "Employee removed.\n";
}

void LibrarySystem::borrowBookInteractive(User* user) {
    long long isbn;
    cout << "ISBN to borrow: ";
    cin >> isbn;
    int index = bookHash.search(isbn);
    if (index == -1) {
        cout << "Book not found.\n";
        return;
    }
    if (books[index].isBorrowed()) {
        cout << "Book is already borrowed.\n";
        return;
    }
    books[index].borrowBook(user->getUsername());
    saveBooks();
    cout << "Book borrowed for 14 days.\n";
}

void LibrarySystem::returnBookInteractive(User* user) {
    long long isbn;
    cout << "ISBN to return: ";
    cin >> isbn;
    int index = bookHash.search(isbn);
    if (index == -1) {
        cout << "Book not found.\n";
        return;
    }
    if (!books[index].isBorrowed() || books[index].getBorrowedByUsername() != user->getUsername()) {
        cout << "This book is not borrowed by you.\n";
        return;
    }
    books[index].returnBook();
    saveBooks();
    cout << "Book returned.\n";
}

void LibrarySystem::grantExtensionInteractive() {
    long long isbn;
    int days;
    cout << "ISBN to extend: ";
    cin >> isbn;
    cout << "Extra days: ";
    cin >> days;
    int index = bookHash.search(isbn);
    if (index == -1 || !books[index].isBorrowed()) {
        cout << "Book not found or not borrowed.\n";
        return;
    }
    books[index].extendLoan(days);
    saveBooks();
    cout << "Extension granted.\n";
}

void LibrarySystem::updateStatusInteractive() {
    long long isbn;
    int status;
    string username;
    int days;
    cout << "ISBN: ";
    cin >> isbn;
    int index = bookHash.search(isbn);
    if (index == -1) {
        cout << "Book not found.\n";
        return;
    }
    cout << "Borrowed? 1=yes 0=no: ";
    cin >> status;
    if (status == 1) {
        cout << "Borrowed by username: ";
        cin >> username;
        cout << "Loan days: ";
        cin >> days;
        books[index].updateStatus(true, username, days);
    } else {
        books[index].returnBook();
    }
    saveBooks();
    cout << "Status updated.\n";
}

void LibrarySystem::linearSearchInteractive() {
    string keyword;
    cin.ignore();
    cout << "Keyword: ";
    getline(cin, keyword);

    PerformanceMonitor pm;
    pm.start();
    vector<int> results = Algorithms::linearSearchKeyword(books, keyword);
    pm.stop();

    cout << "Found " << results.size() << " result(s).\n";
    for (int i = 0; i < (int)results.size(); i++) {
        books[results[i]].display();
    }
    pm.printResult("Linear Search O(n)");
}

void LibrarySystem::binarySearchInteractive() {
    long long isbn;
    cout << "ISBN: ";
    cin >> isbn;
   
   

    PerformanceMonitor pm;
    pm.start();
    int index = Algorithms::binarySearchISBN(books, isbn);
    pm.stop();

    if (index == -1) cout << "Book not found.\n";
    else books[index].display();
    pm.printResult("Binary Search O(log n)");
}

void LibrarySystem::hashSearchInteractive() {
    long long isbn;
    cout << "ISBN: ";
    cin >> isbn;

    PerformanceMonitor pm;
    pm.start();
    int index = bookHash.search(isbn);
    pm.stop();

    if (index == -1) cout << "Book not found.\n";
    else books[index].display();
    pm.printResult("Hash Table Search average O(1)");
}

void LibrarySystem::sortByISBNInsertion() {
    PerformanceMonitor pm;
    pm.start();
    Algorithms::insertionSortByISBN(books);
    pm.stop();
    rebuildHashTable();
    saveBooks();
    pm.printResult("Insertion Sort by ISBN");
}

void LibrarySystem::sortByAuthorMerge() {
    PerformanceMonitor pm;
    pm.start();
    if (books.size() > 0) Algorithms::mergeSortByAuthor(books, 0, (int)books.size() - 1);
    pm.stop();
    rebuildHashTable();
    saveBooks();
    pm.printResult("Merge Sort by Author");
}

void LibrarySystem::sortByYearQuick() {
    PerformanceMonitor pm;
    pm.start();
    if (books.size() > 0) Algorithms::quickSortByYear(books, 0, (int)books.size() - 1);
    pm.stop();
    rebuildHashTable();
    saveBooks();
    pm.printResult("Quick Sort by Publication Year");
}

void LibrarySystem::runStressTest() {
    vector<Book> testBooks;
    int n;
    cout << "How many synthetic books? Enter 1000 or more: ";
    cin >> n;
    if (n < 1000) n = 1000;

    for (int i = 0; i < n; i++) {
        long long isbn = 1000000000000LL + (rand() % 900000000) + i * 13;
        string title = "Generated Book " + to_string(i);
        string author = "Author " + to_string(rand() % 200);
        string desc = (i % 10 == 0) ? "data structures algorithms graph tree" : "general synthetic library book";
        int year = 1950 + rand() % 76;
        testBooks.push_back(Book(isbn, title, author, desc, year));
    }

    long long targetISBN = testBooks[n / 2].getISBN();

    vector<Book> insertionBooks = testBooks;
    vector<Book> mergeBooks = testBooks;
    vector<Book> quickBooks = testBooks;

    PerformanceMonitor pm;

    pm.start();
    Algorithms::insertionSortByISBN(insertionBooks);
    pm.stop();
    pm.printResult("Stress Test: Insertion Sort O(n^2) by ISBN");

    pm.start();
    Algorithms::mergeSortByAuthor(mergeBooks, 0, (int)mergeBooks.size() - 1);
    pm.stop();
    pm.printResult("Stress Test: Merge Sort O(n log n) by Author");

    pm.start();
    Algorithms::quickSortByYear(quickBooks, 0, (int)quickBooks.size() - 1);
    pm.stop();
    pm.printResult("Stress Test: Quick Sort average O(n log n) by Year");

    pm.start();
    vector<int> linearResults = Algorithms::linearSearchKeyword(testBooks, "algorithms");
    pm.stop();
    pm.printResult("Stress Test: Linear Search O(n) keyword search");
    cout << "Linear keyword matches: " << linearResults.size() << endl;

    Algorithms::insertionSortByISBN(testBooks);
    pm.start();
    int binaryIndex = Algorithms::binarySearchISBN(testBooks, targetISBN);
    pm.stop();
    pm.printResult("Stress Test: Binary Search O(log n) ISBN search");
    cout << "Binary search index: " << binaryIndex << endl;

    HashTable stressHash(n * 2 + 1);
    for (int i = 0; i < (int)testBooks.size(); i++) {
        stressHash.insert(testBooks[i].getISBN(), i);
    }

    pm.start();
    int hashIndex = stressHash.search(targetISBN);
    pm.stop();
    pm.printResult("Stress Test: Hash Table average O(1) ISBN search");
    cout << "Hash search index: " << hashIndex << endl;
}

void LibrarySystem::memberMenu(User* user) {
    int choice;
    do {
        user->showMenu();
        cout << "Choice: ";
        cin >> choice;
        if (choice == 1) viewCatalog();
        else if (choice == 2) linearSearchInteractive();
        else if (choice == 3) binarySearchInteractive();
        else if (choice == 4) hashSearchInteractive();
        else if (choice == 5) borrowBookInteractive(user);
        else if (choice == 6) returnBookInteractive(user);
    } while (choice != 0);
}

void LibrarySystem::employeeMenu(User* user) {
    int choice;
    do {
        user->showMenu();
        cout << "Choice: ";
        cin >> choice;
        if (choice == 1) viewCatalog();
        else if (choice == 2) linearSearchInteractive();
        else if (choice == 3) binarySearchInteractive();
        else if (choice == 4) hashSearchInteractive();
        else if (choice == 5) grantExtensionInteractive();
        else if (choice == 6) updateStatusInteractive();
        else if (choice == 7) sortByAuthorMerge();
        else if (choice == 8) sortByYearQuick();
        else if (choice == 9) sortByISBNInsertion();
        else if (choice == 10) runStressTest();
    } while (choice != 0);
}

void LibrarySystem::adminMenu(User* user) {
    int choice;
    do {
        user->showMenu();
        cout << "Choice: ";
        cin >> choice;
        if (choice == 1) viewCatalog();
        else if (choice == 2) linearSearchInteractive();
        else if (choice == 3) binarySearchInteractive();
        else if (choice == 4) hashSearchInteractive();
        else if (choice == 5) addBookInteractive();
        else if (choice == 6) removeBookInteractive();
        else if (choice == 7) addEmployeeInteractive();
        else if (choice == 8) removeEmployeeInteractive();
        else if (choice == 9) grantExtensionInteractive();
        else if (choice == 10) updateStatusInteractive();
        else if (choice == 11) sortByAuthorMerge();
        else if (choice == 12) sortByYearQuick();
        else if (choice == 13) sortByISBNInsertion();
        else if (choice == 14) runStressTest();
        else if (choice == 15)  linearISBNSearchInteractive();

    } while (choice != 0);
}

void LibrarySystem::run() {
    loadAll();
    int choice;

    do {
        cout << "\n===== LIBRARY MANAGEMENT SYSTEM =====\n";
        cout << "1. Login\n";
        cout << "2. Register as Member\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) {
            User* currentUser = login();
            if (currentUser != nullptr) {
                if (currentUser->getRole() == "MEMBER") memberMenu(currentUser);
                else if (currentUser->getRole() == "EMPLOYEE") employeeMenu(currentUser);
                else if (currentUser->getRole() == "ADMIN") adminMenu(currentUser);
            }
        } else if (choice == 2) {
            registerMember();
        }
    } while (choice != 0);

    saveAll();
    cout << "Data saved. Goodbye.\n";
}
void LibrarySystem::linearISBNSearchInteractive() {

    long long isbn;

    cout << "ISBN: ";
    cin >> isbn;

    PerformanceMonitor pm;

    pm.start();

    int index = Algorithms::linearSearchISBN(books, isbn);

    pm.stop();

    if (index == -1) {
        cout << "Book not found.\n";
    }
    else {
        books[index].display();
    }

    pm.printResult("Linear Search O(n)");
}

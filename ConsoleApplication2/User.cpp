#include "User.h"
#include <iostream>
#include <sstream>
using namespace std;

User::User() {
    username = "";
    password = "";
    name = "";
}

User::User(string username, string password, string name) {
    this->username = username;
    this->password = password;
    this->name = name;
}

User::~User() {}

string User::getUsername() const { return username; }
string User::getName() const { return name; }
bool User::checkPassword(string password) const { return this->password == password; }

string User::toFileLine() const {
    stringstream ss;
    ss << getRole() << "|" << username << "|" << password << "|" << name;
    return ss.str();
}

LibraryMember::LibraryMember() : User() {}
LibraryMember::LibraryMember(string username, string password, string name) : User(username, password, name) {}
string LibraryMember::getRole() const { return "MEMBER"; }
void LibraryMember::showMenu() const {
    cout << "\nMEMBER MENU\n";
    cout << "1. View catalog\n";
    cout << "2. Search by keyword using Linear Search\n";
    cout << "3. Search by ISBN using Binary Search\n";
    cout << "4. Search by ISBN using Hash Table\n";
    cout << "5. Borrow book\n";
    cout << "6. Return book\n";
    cout << "0. Logout\n";
}

Employee::Employee() : User() {}
Employee::Employee(string username, string password, string name) : User(username, password, name) {}
string Employee::getRole() const { return "EMPLOYEE"; }
void Employee::showMenu() const {
    cout << "\nEMPLOYEE MENU\n";
    cout << "1. View catalog\n";
    cout << "2. Search by keyword using Linear Search\n";
    cout << "3. Search by ISBN using Binary Search\n";
    cout << "4. Search by ISBN using Hash Table\n";
    cout << "5. Grant extension\n";
    cout << "6. Update borrowed status manually\n";
    cout << "7. Sort by author using Merge Sort\n";
    cout << "8. Sort by year using Quick Sort\n";
    cout << "9. Sort new arrivals using Insertion Sort\n";
    cout << "10. Run stress test\n";
    cout << "0. Logout\n";
}

Admin::Admin() : Employee() {}
Admin::Admin(string username, string password, string name) : Employee(username, password, name) {}
string Admin::getRole() const { return "ADMIN"; }
void Admin::showMenu() const {
    cout << "\nADMIN MENU\n";
    cout << "1. View catalog\n";
    cout << "2. Search by keyword using Linear Search\n";
    cout << "3. Search by ISBN using Binary Search\n";
    cout << "4. Search by ISBN using Hash Table\n";
    cout << "5. Add book\n";
    cout << "6. Remove book\n";
    cout << "7. Add employee\n";
    cout << "8. Remove employee\n";
    cout << "9. Grant extension\n";
    cout << "10. Update borrowed status manually\n";
    cout << "11. Sort by author using Merge Sort\n";
    cout << "12. Sort by year using Quick Sort\n";
    cout << "13. Sort new arrivals using Insertion Sort\n";
    cout << "14. Run stress test\n";
    cout << "15. Search by ISBN using Linear Search\n";
    cout << "0. Logout\n";
}

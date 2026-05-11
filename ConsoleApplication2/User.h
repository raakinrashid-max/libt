#ifndef USER_H
#define USER_H

#include <string>
using namespace std;

class User {
protected:
    string username;
    string password;
    string name;

public:
    User();
    User(string username, string password, string name);
    virtual ~User();

    string getUsername() const;
    string getName() const;
    bool checkPassword(string password) const;

    virtual string getRole() const = 0;
    virtual void showMenu() const = 0;
    virtual string toFileLine() const;
};

class LibraryMember : public User {
public:
    LibraryMember();
    LibraryMember(string username, string password, string name);
    string getRole() const;
    void showMenu() const;
};

class Employee : public User {
public:
    Employee();
    Employee(string username, string password, string name);
    string getRole() const;
    void showMenu() const;
};

class Admin : public Employee {
public:
    Admin();
    Admin(string username, string password, string name);
    string getRole() const;
    void showMenu() const;
};

#endif

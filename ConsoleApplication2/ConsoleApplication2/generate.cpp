#include <iostream>
#include <fstream>
using namespace std;

int main() {
    ofstream file("books.txt");

    for (int i = 1; i <= 100000; i++) {
        file << 1000000000 + i << "|"
            << "Book Title " << i << "|"
            << "Author " << i << "|"
            << "Description for book " << i << "|"
            << (1900 + (i % 120)) << "|0||0\n";
    }

    file.close();
    cout << "books.txt with 100,000 records made" << endl;

    return 0;
}
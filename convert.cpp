#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

string cleanCSVField(string field) {
    bool needsQuotes = field.find(',') != string::npos ||
        field.find('"') != string::npos;

    string result = "";

    for (char c : field) {
        if (c == '"') result += "\"\"";
        else result += c;
    }

    if (needsQuotes) {
        result = "\"" + result + "\"";
    }

    return result;
}

int main() {
    ifstream in("books.txt");

    if (!in.is_open()) {
        cout << "Could not open books.txt\n";
        return 1;
    }

    ofstream out("books.csv");

    if (!out.is_open()) {
        cout << "Could not create books.csv\n";
        return 1;
    }

    out << "ISBN,Title,Author,Description,Year,Borrowed,BorrowedBy,DaysBorrowed\n";

    string line;
    int count = 0;

    while (getline(in, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string field;
        bool first = true;

        while (getline(ss, field, '|')) {
            if (!first) out << ",";
            out << cleanCSVField(field);
            first = false;
        }

        out << "\n";
        count++;
    }

    in.close();
    out.close();

    cout << "Done. " << count << " book(s) converted.\n";
    cout << "Created books.csv\n";

    return 0;
}

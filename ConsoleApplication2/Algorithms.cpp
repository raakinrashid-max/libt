#include "Algorithms.h"
#include <cctype>
using namespace std;

static string toLowerManual(string text) {
    for (int i = 0; i < (int)text.size(); i++) {
        text[i] = (char)tolower(text[i]);
    }
    return text;
}

vector<int> Algorithms::linearSearchKeyword(const vector<Book>& books, string keyword) {
    vector<int> results;
    keyword = toLowerManual(keyword);

    for (int i = 0; i < (int)books.size(); i++) {
        string combined = books[i].getTitle() + " " + books[i].getAuthor() + " " + books[i].getDescription();
        combined = toLowerManual(combined);

        // Manual substring check instead of using advanced search algorithms.
        bool found = false;
        for (int j = 0; j <= (int)combined.size() - (int)keyword.size(); j++) {
            int k = 0;
            while (k < (int)keyword.size() && combined[j + k] == keyword[k]) {
                k++;
            }
            if (k == (int)keyword.size()) {
                found = true;
                break;
            }
        }

        if (found) {
            results.push_back(i);
        }
    }
    return results;
}

int Algorithms::binarySearchISBN(const vector<Book>& books, long long isbn) {
    int left = 0;
    int right = (int)books.size() - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (books[mid].getISBN() == isbn) {
            return mid;
        } else if (books[mid].getISBN() < isbn) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

void Algorithms::insertionSortByISBN(vector<Book>& books) {
    for (int i = 1; i < (int)books.size(); i++) {
        Book key = books[i];
        int j = i - 1;

        while (j >= 0 && books[j].getISBN() > key.getISBN()) {
            books[j + 1] = books[j];
            j--;
        }
        books[j + 1] = key;
    }
}

void Algorithms::merge(vector<Book>& books, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<Book> L(n1);
    vector<Book> R(n2);

    for (int i = 0; i < n1; i++) L[i] = books[left + i];
    for (int j = 0; j < n2; j++) R[j] = books[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i].getAuthor() <= R[j].getAuthor()) {
            books[k] = L[i];
            i++;
        } else {
            books[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        books[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        books[k] = R[j];
        j++;
        k++;
    }
}

void Algorithms::mergeSortByAuthor(vector<Book>& books, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSortByAuthor(books, left, mid);
        mergeSortByAuthor(books, mid + 1, right);
        merge(books, left, mid, right);
    }
}

int Algorithms::partitionByYear(vector<Book>& books, int low, int high) {
    int pivot = books[high].getPublicationYear();
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (books[j].getPublicationYear() <= pivot) {
            i++;
            Book temp = books[i];
            books[i] = books[j];
            books[j] = temp;
        }
    }

    Book temp = books[i + 1];
    books[i + 1] = books[high];
    books[high] = temp;
    return i + 1;
}

void Algorithms::quickSortByYear(vector<Book>& books, int low, int high) {
    if (low < high) {
        int pi = partitionByYear(books, low, high);
        quickSortByYear(books, low, pi - 1);
        quickSortByYear(books, pi + 1, high);
    }
}

void Algorithms::mergeSortByISBN(vector<Book>& books, int left, int right) {
    if (left >= right) return;

    int mid = (left + right) / 2;

    mergeSortByISBN(books, left, mid);
    mergeSortByISBN(books, mid + 1, right);

    mergeISBN(books, left, mid, right);
}

void Algorithms::mergeISBN(vector<Book>& books, int left, int mid, int right) {
    vector<Book> temp;

    int i = left;
    int j = mid + 1;

    while (i <= mid && j <= right) {
        if (books[i].getISBN() <= books[j].getISBN()) {
            temp.push_back(books[i]);
            i++;
        }
        else {
            temp.push_back(books[j]);
            j++;
        }
    }

    while (i <= mid) {
        temp.push_back(books[i]);
        i++;
    }

    while (j <= right) {
        temp.push_back(books[j]);
        j++;
    }

    for (int k = 0; k < (int)temp.size(); k++) {
        books[left + k] = temp[k];
    }
}
int Algorithms::linearSearchISBN(const vector<Book>& books, long long isbn) {

    for (int i = 0; i < (int)books.size(); i++) {

        if (books[i].getISBN() == isbn) {
            return i;
        }

    }

    return -1;
}

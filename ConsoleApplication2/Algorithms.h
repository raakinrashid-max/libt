#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "Book.h"
#include <vector>
#include <string>
using namespace std;

class Algorithms {
private:
    static void mergeISBN(vector<Book>& books, int left, int mid, int right);

    static void merge(vector<Book>& books, int left, int mid, int right);
    static int partitionByYear(vector<Book>& books, int low, int high);

public:
    // Linear Search for keyword matching.
    // Time: O(n * m), where n is number of books and m is average text length checked.
    // Space: O(k), where k is number of matching results stored.
    static int linearSearchISBN(const vector<Book>& books, long long isbn);

    static void mergeSortByISBN(vector<Book>& books, int left, int right);

    static vector<int> linearSearchKeyword(const vector<Book>& books, string keyword);

    // Binary Search by ISBN. Requires books sorted by ISBN first.
    // Time: O(log n). Space: O(1).
    static int binarySearchISBN(const vector<Book>& books, long long isbn);

    // Insertion Sort by ISBN for smaller or nearly sorted new-arrival sections.
    // Best Time: O(n), Average/Worst Time: O(n^2). Space: O(1).
    static void insertionSortByISBN(vector<Book>& books);

    // Merge Sort by author. Stable sorting algorithm.
    // Time: O(n log n). Space: O(n).
    static void mergeSortByAuthor(vector<Book>& books, int left, int right);

    // Quick Sort by publication year.
    // Average Time: O(n log n), Worst Time: O(n^2). Space: O(log n) due to recursion average.
    static void quickSortByYear(vector<Book>& books, int low, int high);
};

#endif

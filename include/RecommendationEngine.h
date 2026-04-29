using namespace std;

#pragma once

#include <map>
#include <string>
#include <vector>

#include "Book.h"
#include "Student.h"
#include "Transaction.h"

class RecommendationEngine {
public:
    vector<Book> recommendForStudent(const Student& student, const vector<Book>& books,
                                          const vector<Transaction>& transactions, size_t limit = 5) const;

    vector<Book> popularBooks(const vector<Book>& books, size_t limit = 5) const;
    vector<pair<string, int>> trendingGenres(const vector<Book>& books,
                                                            const vector<Transaction>& transactions,
                                                            size_t limit = 5) const;
};

#include "RecommendationEngine.h"

#include <algorithm>
#include <map>
#include <set>
using namespace std;


vector<Book> RecommendationEngine::recommendForStudent(const Student& student, const vector<Book>& books,
                                                            const vector<Transaction>& transactions,
                                                            size_t limit) const {
    map<int, Book> bookById;
    for (const Book& book : books) {
        bookById[book.getId()] = book;
    }

    set<int> studentHistory(student.getBorrowedHistoryBookIds().begin(), student.getBorrowedHistoryBookIds().end());
    for (int id : student.getCurrentBorrowedBookIds()) {
        studentHistory.insert(id);
    }

    map<string, int> preferredGenres;
    for (int bookId : studentHistory) {
        auto it = bookById.find(bookId);
        if (it != bookById.end()) {
            preferredGenres[it->second.getGenre()]++;
        }
    }

    map<int, set<int>> booksByStudent;
    for (const Transaction& tx : transactions) {
        booksByStudent[tx.getStudentId()].insert(tx.getBookId());
    }

    map<int, int> coBorrowScore;
    for (const auto& entry : booksByStudent) {
        const set<int>& borrowed = entry.second;
        bool hasOverlap = false;
        for (int id : studentHistory) {
            if (borrowed.find(id) != borrowed.end()) {
                hasOverlap = true;
                break;
            }
        }
        if (!hasOverlap) {
            continue;
        }
        for (int candidate : borrowed) {
            if (studentHistory.find(candidate) == studentHistory.end()) {
                coBorrowScore[candidate]++;
            }
        }
    }

    vector<pair<Book, int>> scored;
    for (const Book& book : books) {
        if (studentHistory.find(book.getId()) != studentHistory.end()) {
            continue;
        }

        int score = 0;
        score += preferredGenres[book.getGenre()] * 4;
        score += coBorrowScore[book.getId()] * 5;
        score += book.getBorrowCount();
        scored.push_back({book, score});
    }

    sort(scored.begin(), scored.end(), [](const pair<Book, int>& left, const pair<Book, int>& right) {
        return left.second > right.second;
    });

    vector<Book> recommendations;
    for (size_t i = 0; i < scored.size() && i < limit; ++i) {
        recommendations.push_back(scored[i].first);
    }

    if (recommendations.empty()) {
        return popularBooks(books, limit);
    }

    return recommendations;
}

vector<Book> RecommendationEngine::popularBooks(const vector<Book>& books, size_t limit) const {
    vector<Book> result = books;
    sort(result.begin(), result.end(), [](const Book& left, const Book& right) {
        return left.getBorrowCount() > right.getBorrowCount();
    });

    if (result.size() > limit) {
        result.resize(limit);
    }
    return result;
}

vector<pair<string, int>> RecommendationEngine::trendingGenres(const vector<Book>& books,
                                                                               const vector<Transaction>& transactions,
                                                                               size_t limit) const {
    map<int, string> bookGenre;
    for (const Book& book : books) {
        bookGenre[book.getId()] = book.getGenre();
    }

    map<string, int> genreCount;
    for (const Transaction& tx : transactions) {
        auto it = bookGenre.find(tx.getBookId());
        if (it != bookGenre.end()) {
            genreCount[it->second]++;
        }
    }

    vector<pair<string, int>> trend(genreCount.begin(), genreCount.end());
    sort(trend.begin(), trend.end(), [](const auto& left, const auto& right) {
        return left.second > right.second;
    });

    if (trend.size() > limit) {
        trend.resize(limit);
    }

    return trend;
}

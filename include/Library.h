using namespace std;

#pragma once

#include <map>
#include <string>
#include <utility>
#include <vector>

#include "Book.h"
#include "Librarian.h"
#include "RecommendationEngine.h"
#include "Student.h"
#include "Transaction.h"

struct AnalyticsReport {
    vector<Book> mostBorrowedBooks;
    vector<Book> leastBorrowedBooks;
    int totalBooksIssued;
    vector<Transaction> overdueTransactions;
    vector<pair<Student, int>> mostActiveReaders;
    vector<pair<string, int>> genreTrends;
};

class Library {
private:
    string dataFolder_;
    vector<Book> books_;
    vector<Student> students_;
    vector<Librarian> librarians_;
    vector<Transaction> transactions_;
    RecommendationEngine recommendationEngine_;

    map<int, size_t> bookIndexById_;
    map<int, size_t> studentIndexById_;
    map<int, size_t> librarianIndexById_;

    int nextBookId_;
    int nextStudentId_;
    int nextLibrarianId_;
    int nextTransactionId_;

    void rebuildIndexes();
    Book* findBookById(int bookId);
    Student* findStudentById(int studentId);
    Librarian* findLibrarianById(int librarianId);

public:
    explicit Library(const string& dataFolder = "data");

    bool load();
    bool save() const;
    void ensureSeedData();

    bool librarianExists(const string& name) const;
    bool studentExists(const string& name) const;
    bool usernameExists(const string& name) const;
    Student* findStudentByName(const string& name);
    vector<string> suggestAvailableUsernames(const string& desiredName, size_t limit = 5) const;

    Librarian* authenticateLibrarian(const string& name, const string& password);
    Student* authenticateStudent(const string& name, const string& password);

    int addBook(const string& title, const string& author, const string& genre,
                const string& isbn, int copies);
    bool updateBook(int bookId, const string& title, const string& author,
                    const string& genre, const string& isbn, int totalCopies);
    bool deleteBook(int bookId);

    vector<Book> searchBooksByTitle(const string& title) const;
    vector<Book> searchBooksByAuthor(const string& author) const;
    vector<Book> searchBooksByGenre(const string& genre) const;
    vector<Book> searchBooksByIsbn(const string& isbn) const;

    int registerStudent(const string& name, const string& password, const string& department);
    bool updateStudent(int studentId, const string& name, const string& department);

    bool issueBook(int studentId, int bookId, const string& issueDate, const string& dueDate,
                   string& message);
    bool returnBook(int studentId, int bookId, const string& returnDate, double finePerDay,
                    string& message, double& chargedFine);

    vector<Transaction> studentBorrowingHistory(int studentId) const;
    vector<Book> studentCurrentBorrowedBooks(int studentId) const;

    double studentPendingFine(int studentId) const;
    bool markStudentFinePaid(int studentId, double amount);

    vector<Book> getRecommendations(int studentId, size_t limit = 5) const;
    vector<Book> getPopularBooks(size_t limit = 5) const;
    vector<pair<string, int>> getTrendingGenres(size_t limit = 5) const;

    AnalyticsReport generateAnalyticsReport(const string& today) const;

    const vector<Book>& getAllBooks() const;
    const vector<Student>& getAllStudents() const;
    const vector<Transaction>& getAllTransactions() const;
};

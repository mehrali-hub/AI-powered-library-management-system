using namespace std;

#pragma once

#include <string>

class Transaction {
private:
    int id_;
    int studentId_;
    int bookId_;
    string issueDate_;
    string dueDate_;
    string returnDate_;
    double fineAmount_;
    bool finePaid_;

public:
    Transaction();
    Transaction(int id, int studentId, int bookId, const string& issueDate, const string& dueDate,
                const string& returnDate, double fineAmount, bool finePaid);

    int getId() const;
    int getStudentId() const;
    int getBookId() const;
    const string& getIssueDate() const;
    const string& getDueDate() const;
    const string& getReturnDate() const;
    double getFineAmount() const;
    bool isFinePaid() const;

    bool isReturned() const;
    bool isOverdue(const string& today) const;
    int overdueDays(const string& today) const;

    void markReturned(const string& returnDate, double fineAmount);
    void markFinePaid();

    string serialize() const;
    static Transaction deserialize(const string& line);
};

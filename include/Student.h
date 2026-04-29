using namespace std;

#pragma once

#include <string>
#include <vector>

#include "User.h"

class Student : public User {
private:
    string department_;
    vector<int> currentBorrowedBookIds_;
    vector<int> borrowedHistoryBookIds_;
    double pendingFine_;

public:
    Student();
    Student(int id, const string& name, const string& password, const string& department,
            const vector<int>& currentBorrowedBookIds, const vector<int>& borrowedHistoryBookIds,
            double pendingFine);

    string getRole() const override;
    const string& getDepartment() const;
    const vector<int>& getCurrentBorrowedBookIds() const;
    const vector<int>& getBorrowedHistoryBookIds() const;
    double getPendingFine() const;

    void setDepartment(const string& department);
    void borrowBook(int bookId);
    void returnBook(int bookId);
    void addPendingFine(double fine);
    void payFine(double amount);

    string serialize() const;
    static Student deserialize(const string& line);
};

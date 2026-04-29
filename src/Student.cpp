#include "Student.h"

#include <algorithm>
#include <sstream>
#include <stdexcept>
#include <vector>
using namespace std;


namespace {
vector<string> split(const string& input, char delimiter) {
    vector<string> parts;
    stringstream ss(input);
    string item;
    while (getline(ss, item, delimiter)) {
        parts.push_back(item);
    }
    return parts;
}

vector<int> parseIntList(const string& input) {
    vector<int> values;
    if (input.empty() || input == "-") {
        return values;
    }
    stringstream ss(input);
    string item;
    while (getline(ss, item, ',')) {
        values.push_back(stoi(item));
    }
    return values;
}

string joinIntList(const vector<int>& values) {
    if (values.empty()) {
        return "-";
    }
    ostringstream out;
    for (size_t i = 0; i < values.size(); ++i) {
        out << values[i];
        if (i + 1 < values.size()) {
            out << ',';
        }
    }
    return out.str();
}
}

Student::Student() : User(), pendingFine_(0.0) {
}

Student::Student(int id, const string& name, const string& password, const string& department,
                 const vector<int>& currentBorrowedBookIds, const vector<int>& borrowedHistoryBookIds,
                 double pendingFine)
    : User(id, name, password),
      department_(department),
      currentBorrowedBookIds_(currentBorrowedBookIds),
      borrowedHistoryBookIds_(borrowedHistoryBookIds),
      pendingFine_(pendingFine) {
}

string Student::getRole() const { return "Student"; }
const string& Student::getDepartment() const { return department_; }
const vector<int>& Student::getCurrentBorrowedBookIds() const { return currentBorrowedBookIds_; }
const vector<int>& Student::getBorrowedHistoryBookIds() const { return borrowedHistoryBookIds_; }
double Student::getPendingFine() const { return pendingFine_; }

void Student::setDepartment(const string& department) { department_ = department; }

void Student::borrowBook(int bookId) {
    currentBorrowedBookIds_.push_back(bookId);
    if (find(borrowedHistoryBookIds_.begin(), borrowedHistoryBookIds_.end(), bookId) == borrowedHistoryBookIds_.end()) {
        borrowedHistoryBookIds_.push_back(bookId);
    }
}

void Student::returnBook(int bookId) {
    currentBorrowedBookIds_.erase(
        remove(currentBorrowedBookIds_.begin(), currentBorrowedBookIds_.end(), bookId),
        currentBorrowedBookIds_.end()
    );
}

void Student::addPendingFine(double fine) {
    if (fine > 0) {
        pendingFine_ += fine;
    }
}

void Student::payFine(double amount) {
    if (amount <= 0) {
        return;
    }
    pendingFine_ -= amount;
    if (pendingFine_ < 0) {
        pendingFine_ = 0;
    }
}

string Student::serialize() const {
    ostringstream out;
    out << id_ << '|'
        << name_ << '|'
        << password_ << '|'
        << department_ << '|'
        << joinIntList(currentBorrowedBookIds_) << '|'
        << joinIntList(borrowedHistoryBookIds_) << '|'
        << pendingFine_;
    return out.str();
}

Student Student::deserialize(const string& line) {
    const vector<string> parts = split(line, '|');
    if (parts.size() != 7) {
        throw runtime_error("Invalid student record");
    }

    return Student(
        stoi(parts[0]),
        parts[1],
        parts[2],
        parts[3],
        parseIntList(parts[4]),
        parseIntList(parts[5]),
        stod(parts[6])
    );
}

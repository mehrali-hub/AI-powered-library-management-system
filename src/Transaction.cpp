#include "Transaction.h"

#include <sstream>
#include <stdexcept>
#include <vector>

#include "DateUtils.h"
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
}

Transaction::Transaction()
    : id_(0), studentId_(0), bookId_(0), fineAmount_(0.0), finePaid_(true) {
}

Transaction::Transaction(int id, int studentId, int bookId, const string& issueDate, const string& dueDate,
                         const string& returnDate, double fineAmount, bool finePaid)
    : id_(id),
      studentId_(studentId),
      bookId_(bookId),
      issueDate_(issueDate),
      dueDate_(dueDate),
      returnDate_(returnDate),
      fineAmount_(fineAmount),
      finePaid_(finePaid) {
}

int Transaction::getId() const { return id_; }
int Transaction::getStudentId() const { return studentId_; }
int Transaction::getBookId() const { return bookId_; }
const string& Transaction::getIssueDate() const { return issueDate_; }
const string& Transaction::getDueDate() const { return dueDate_; }
const string& Transaction::getReturnDate() const { return returnDate_; }
double Transaction::getFineAmount() const { return fineAmount_; }
bool Transaction::isFinePaid() const { return finePaid_; }

bool Transaction::isReturned() const {
    return returnDate_ != "-";
}

bool Transaction::isOverdue(const string& today) const {
    if (isReturned()) {
        return DateUtils::daysBetween(dueDate_, returnDate_) > 0;
    }
    return DateUtils::daysBetween(dueDate_, today) > 0;
}

int Transaction::overdueDays(const string& today) const {
    if (isReturned()) {
        const int days = DateUtils::daysBetween(dueDate_, returnDate_);
        return days > 0 ? days : 0;
    }
    const int days = DateUtils::daysBetween(dueDate_, today);
    return days > 0 ? days : 0;
}

void Transaction::markReturned(const string& returnDate, double fineAmount) {
    returnDate_ = returnDate;
    fineAmount_ = fineAmount;
    finePaid_ = (fineAmount_ <= 0.0);
}

void Transaction::markFinePaid() {
    finePaid_ = true;
}

string Transaction::serialize() const {
    ostringstream out;
    out << id_ << '|'
        << studentId_ << '|'
        << bookId_ << '|'
        << issueDate_ << '|'
        << dueDate_ << '|'
        << returnDate_ << '|'
        << fineAmount_ << '|'
        << finePaid_;
    return out.str();
}

Transaction Transaction::deserialize(const string& line) {
    const vector<string> parts = split(line, '|');
    if (parts.size() != 8) {
        throw runtime_error("Invalid transaction record");
    }

    return Transaction(
        stoi(parts[0]),
        stoi(parts[1]),
        stoi(parts[2]),
        parts[3],
        parts[4],
        parts[5],
        stod(parts[6]),
        parts[7] == "1"
    );
}

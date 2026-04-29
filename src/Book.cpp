#include "Book.h"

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
}

Book::Book()
    : id_(0), totalCopies_(0), availableCopies_(0), borrowCount_(0) {
}

Book::Book(int id, const string& title, const string& author, const string& genre,
           const string& isbn, int totalCopies, int availableCopies, int borrowCount)
    : id_(id),
      title_(title),
      author_(author),
      genre_(genre),
      isbn_(isbn),
      totalCopies_(totalCopies),
      availableCopies_(availableCopies),
      borrowCount_(borrowCount) {
}

int Book::getId() const { return id_; }
const string& Book::getTitle() const { return title_; }
const string& Book::getAuthor() const { return author_; }
const string& Book::getGenre() const { return genre_; }
const string& Book::getIsbn() const { return isbn_; }
int Book::getTotalCopies() const { return totalCopies_; }
int Book::getAvailableCopies() const { return availableCopies_; }
int Book::getBorrowCount() const { return borrowCount_; }

void Book::setTitle(const string& title) { title_ = title; }
void Book::setAuthor(const string& author) { author_ = author; }
void Book::setGenre(const string& genre) { genre_ = genre; }
void Book::setIsbn(const string& isbn) { isbn_ = isbn; }

void Book::setTotalCopies(int totalCopies) {
    if (totalCopies < 0) {
        return;
    }
    const int borrowedNow = totalCopies_ - availableCopies_;
    totalCopies_ = totalCopies;
    if (totalCopies_ < borrowedNow) {
        availableCopies_ = 0;
    } else {
        availableCopies_ = totalCopies_ - borrowedNow;
    }
}

bool Book::isAvailable() const {
    return availableCopies_ > 0;
}

bool Book::borrowCopy() {
    if (!isAvailable()) {
        return false;
    }
    --availableCopies_;
    ++borrowCount_;
    return true;
}

void Book::returnCopy() {
    if (availableCopies_ < totalCopies_) {
        ++availableCopies_;
    }
}

string Book::serialize() const {
    ostringstream out;
    out << id_ << '|'
        << title_ << '|'
        << author_ << '|'
        << genre_ << '|'
        << isbn_ << '|'
        << totalCopies_ << '|'
        << availableCopies_ << '|'
        << borrowCount_;
    return out.str();
}

Book Book::deserialize(const string& line) {
    const vector<string> parts = split(line, '|');
    if (parts.size() != 8) {
        throw runtime_error("Invalid book record");
    }

    return Book(
        stoi(parts[0]),
        parts[1],
        parts[2],
        parts[3],
        parts[4],
        stoi(parts[5]),
        stoi(parts[6]),
        stoi(parts[7])
    );
}

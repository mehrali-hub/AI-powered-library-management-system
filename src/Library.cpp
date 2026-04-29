#include "Library.h"

#include <algorithm>
#include <cctype>
#include <set>

#include "DataStore.h"
#include "DateUtils.h"
using namespace std;


namespace {
string lowerCase(const string& value) {
    string result = value;
    transform(result.begin(), result.end(), result.begin(), [](unsigned char ch) {
        return static_cast<char>(tolower(ch));
    });
    return result;
}

bool containsIgnoreCase(const string& text, const string& query) {
    return lowerCase(text).find(lowerCase(query)) != string::npos;
}
}

Library::Library(const string& dataFolder)
    : dataFolder_(dataFolder), nextBookId_(1), nextStudentId_(1), nextLibrarianId_(1), nextTransactionId_(1) {
}

void Library::rebuildIndexes() {
    bookIndexById_.clear();
    studentIndexById_.clear();
    librarianIndexById_.clear();

    int maxBookId = 0;
    int maxStudentId = 0;
    int maxLibrarianId = 0;
    int maxTransactionId = 0;

    for (size_t i = 0; i < books_.size(); ++i) {
        bookIndexById_[books_[i].getId()] = i;
        maxBookId = max(maxBookId, books_[i].getId());
    }

    for (size_t i = 0; i < students_.size(); ++i) {
        studentIndexById_[students_[i].getId()] = i;
        maxStudentId = max(maxStudentId, students_[i].getId());
    }

    for (size_t i = 0; i < librarians_.size(); ++i) {
        librarianIndexById_[librarians_[i].getId()] = i;
        maxLibrarianId = max(maxLibrarianId, librarians_[i].getId());
    }

    for (const Transaction& tx : transactions_) {
        maxTransactionId = max(maxTransactionId, tx.getId());
    }

    nextBookId_ = maxBookId + 1;
    nextStudentId_ = maxStudentId + 1;
    nextLibrarianId_ = maxLibrarianId + 1;
    nextTransactionId_ = maxTransactionId + 1;
}

Book* Library::findBookById(int bookId) {
    auto it = bookIndexById_.find(bookId);
    if (it == bookIndexById_.end()) {
        return nullptr;
    }
    return &books_[it->second];
}

Student* Library::findStudentById(int studentId) {
    auto it = studentIndexById_.find(studentId);
    if (it == studentIndexById_.end()) {
        return nullptr;
    }
    return &students_[it->second];
}

Librarian* Library::findLibrarianById(int librarianId) {
    auto it = librarianIndexById_.find(librarianId);
    if (it == librarianIndexById_.end()) {
        return nullptr;
    }
    return &librarians_[it->second];
}

namespace {
template <typename UserType>
UserType* findByName(const vector<UserType>& users, const string& name) {
    const string targetName = lowerCase(name);
    for (const UserType& user : users) {
        if (lowerCase(user.getName()) == targetName) {
            return const_cast<UserType*>(&user);
        }
    }
    return nullptr;
}

template <typename UserType>
bool existsByName(const vector<UserType>& users, const string& name) {
    return findByName(users, name) != nullptr;
}
}

bool Library::librarianExists(const string& name) const {
    return existsByName(librarians_, name);
}

bool Library::studentExists(const string& name) const {
    return existsByName(students_, name);
}

Student* Library::findStudentByName(const string& name) {
    return findByName(students_, name);
}

bool Library::usernameExists(const string& name) const {
    return librarianExists(name) || studentExists(name);
}

vector<string> Library::suggestAvailableUsernames(const string& desiredName, size_t limit) const {
    vector<string> suggestions;
    const vector<string> suffixes = {"_12", "_123", "_2026", "_lib", "_user"};

    if (limit == 0) {
        return suggestions;
    }

    auto tryAddSuggestion = [this, &suggestions](const string& candidate, size_t maxSuggestions) {
        if (suggestions.size() >= maxSuggestions) {
            return;
        }

        if (candidate.size() < 3 || candidate.size() > 20) {
            return;
        }

        if (!isalpha(static_cast<unsigned char>(candidate[0]))) {
            return;
        }

        if (!usernameExists(candidate) && find(suggestions.begin(), suggestions.end(), candidate) == suggestions.end()) {
            suggestions.push_back(candidate);
        }
    };

    for (const string& suffix : suffixes) {
        if (suggestions.size() >= limit) {
            break;
        }

        string base = desiredName;
        if (base.size() + suffix.size() > 20) {
            if (suffix.size() >= 20) {
                continue;
            }
            base = base.substr(0, 20 - suffix.size());
        }

        if (base.empty() || !isalpha(static_cast<unsigned char>(base[0]))) {
            continue;
        }

        const string candidate = base + suffix;
        tryAddSuggestion(candidate, limit);
    }

    for (int counter = 1; suggestions.size() < limit && counter <= 9999; ++counter) {
        const string numericSuffix = "_" + to_string(counter);
        if (numericSuffix.size() >= 20) {
            continue;
        }

        string base = desiredName;
        if (base.size() + numericSuffix.size() > 20) {
            base = base.substr(0, 20 - numericSuffix.size());
        }

        if (base.empty()) {
            continue;
        }

        tryAddSuggestion(base + numericSuffix, limit);
    }

    return suggestions;
}

bool Library::load() {
    DataStore::ensureDataFolder(dataFolder_);

    DataStore::loadBooks(dataFolder_ + "/books.txt", books_);
    DataStore::loadStudents(dataFolder_ + "/students.txt", students_);
    DataStore::loadLibrarians(dataFolder_ + "/librarians.txt", librarians_);
    DataStore::loadTransactions(dataFolder_ + "/transactions.txt", transactions_);

    rebuildIndexes();
    return true;
}

bool Library::save() const {
    if (!DataStore::ensureDataFolder(dataFolder_)) {
        return false;
    }

    const bool booksSaved = DataStore::saveBooks(dataFolder_ + "/books.txt", books_);
    const bool studentsSaved = DataStore::saveStudents(dataFolder_ + "/students.txt", students_);
    const bool librariansSaved = DataStore::saveLibrarians(dataFolder_ + "/librarians.txt", librarians_);
    const bool transactionsSaved = DataStore::saveTransactions(dataFolder_ + "/transactions.txt", transactions_);

    return booksSaved && studentsSaved && librariansSaved && transactionsSaved;
}

void Library::ensureSeedData() {
    if (librarians_.empty()) {
        librarians_.push_back(Librarian(nextLibrarianId_++, "Admin_01", "Ad123", "LIB-001"));
    }

    if (books_.empty()) {
        books_.push_back(Book(nextBookId_++, "Clean Code", "Robert C. Martin", "Software", "9780132350884", 4, 4, 0));
        books_.push_back(Book(nextBookId_++, "The Pragmatic Programmer", "Andrew Hunt", "Software", "9780201616224", 3, 3, 0));
        books_.push_back(Book(nextBookId_++, "Introduction to Algorithms", "Cormen", "Algorithms", "9780262046305", 5, 5, 0));
        books_.push_back(Book(nextBookId_++, "1984", "George Orwell", "Fiction", "9780451524935", 2, 2, 0));
        books_.push_back(Book(nextBookId_++, "Dune", "Frank Herbert", "Sci-Fi", "9780441172719", 3, 3, 0));
    }

    if (students_.empty()) {
        students_.push_back(Student(nextStudentId_++, "Ali_01", "12345", "Computer Science", {}, {}, 0.0));
        students_.push_back(Student(nextStudentId_++, "Sara_02", "67890", "Software Engineering", {}, {}, 0.0));
    }

    rebuildIndexes();
}

Librarian* Library::authenticateLibrarian(const string& name, const string& password) {
    Librarian* librarian = findByName(librarians_, name);
    if (librarian == nullptr || !librarian->checkPassword(password)) {
        return nullptr;
    }
    return librarian;
}

Student* Library::authenticateStudent(const string& name, const string& password) {
    Student* student = findByName(students_, name);
    if (student == nullptr || !student->checkPassword(password)) {
        return nullptr;
    }
    return student;
}

int Library::addBook(const string& title, const string& author, const string& genre,
                     const string& isbn, int copies) {
    books_.push_back(Book(nextBookId_, title, author, genre, isbn, copies, copies, 0));
    rebuildIndexes();
    return nextBookId_ - 1;
}

bool Library::updateBook(int bookId, const string& title, const string& author,
                         const string& genre, const string& isbn, int totalCopies) {
    Book* book = findBookById(bookId);
    if (book == nullptr) {
        return false;
    }

    book->setTitle(title);
    book->setAuthor(author);
    book->setGenre(genre);
    book->setIsbn(isbn);
    book->setTotalCopies(totalCopies);
    return true;
}

bool Library::deleteBook(int bookId) {
    Book* book = findBookById(bookId);
    if (book == nullptr) {
        return false;
    }

    if (book->getAvailableCopies() != book->getTotalCopies()) {
        return false;
    }

    books_.erase(remove_if(books_.begin(), books_.end(), [bookId](const Book& b) {
        return b.getId() == bookId;
    }), books_.end());

    rebuildIndexes();
    return true;
}

vector<Book> Library::searchBooksByTitle(const string& title) const {
    vector<Book> result;
    for (const Book& book : books_) {
        if (containsIgnoreCase(book.getTitle(), title)) {
            result.push_back(book);
        }
    }
    return result;
}

vector<Book> Library::searchBooksByAuthor(const string& author) const {
    vector<Book> result;
    for (const Book& book : books_) {
        if (containsIgnoreCase(book.getAuthor(), author)) {
            result.push_back(book);
        }
    }
    return result;
}

vector<Book> Library::searchBooksByGenre(const string& genre) const {
    vector<Book> result;
    for (const Book& book : books_) {
        if (containsIgnoreCase(book.getGenre(), genre)) {
            result.push_back(book);
        }
    }
    return result;
}

vector<Book> Library::searchBooksByIsbn(const string& isbn) const {
    vector<Book> result;
    for (const Book& book : books_) {
        if (containsIgnoreCase(book.getIsbn(), isbn)) {
            result.push_back(book);
        }
    }
    return result;
}

int Library::registerStudent(const string& name, const string& password, const string& department) {
    if (usernameExists(name)) {
        return -1;
    }

    students_.push_back(Student(nextStudentId_, name, password, department, {}, {}, 0.0));
    rebuildIndexes();
    return nextStudentId_ - 1;
}

bool Library::updateStudent(int studentId, const string& name, const string& department) {
    Student* student = findStudentById(studentId);
    if (student == nullptr) {
        return false;
    }

    if (lowerCase(student->getName()) != lowerCase(name) && usernameExists(name)) {
        return false;
    }

    student->setName(name);
    student->setDepartment(department);
    return true;
}

bool Library::issueBook(int studentId, int bookId, const string& issueDate, const string& dueDate,
                        string& message) {
    Student* student = findStudentById(studentId);
    if (student == nullptr) {
        message = "Student not found.";
        return false;
    }

    Book* book = findBookById(bookId);
    if (book == nullptr) {
        message = "Book not found.";
        return false;
    }

    if (!book->isAvailable()) {
        message = "Book is currently unavailable.";
        return false;
    }

    if (!book->borrowCopy()) {
        message = "Unable to issue book.";
        return false;
    }

    student->borrowBook(bookId);
    transactions_.push_back(Transaction(nextTransactionId_++, studentId, bookId, issueDate, dueDate, "-", 0.0, true));
    message = "Book issued successfully.";
    return true;
}

bool Library::returnBook(int studentId, int bookId, const string& returnDate, double finePerDay,
                         string& message, double& chargedFine) {
    Student* student = findStudentById(studentId);
    if (student == nullptr) {
        message = "Student not found.";
        return false;
    }

    Book* book = findBookById(bookId);
    if (book == nullptr) {
        message = "Book not found.";
        return false;
    }

    Transaction* targetTransaction = nullptr;
    for (auto it = transactions_.rbegin(); it != transactions_.rend(); ++it) {
        if (it->getStudentId() == studentId && it->getBookId() == bookId && !it->isReturned()) {
            targetTransaction = &(*it);
            break;
        }
    }

    if (targetTransaction == nullptr) {
        message = "No active transaction found for this student and book.";
        return false;
    }

    const int overdue = max(0, DateUtils::daysBetween(targetTransaction->getDueDate(), returnDate));
    chargedFine = overdue * finePerDay;

    targetTransaction->markReturned(returnDate, chargedFine);
    student->returnBook(bookId);
    student->addPendingFine(chargedFine);
    book->returnCopy();

    message = "Book returned successfully.";
    return true;
}

vector<Transaction> Library::studentBorrowingHistory(int studentId) const {
    vector<Transaction> history;
    for (const Transaction& tx : transactions_) {
        if (tx.getStudentId() == studentId) {
            history.push_back(tx);
        }
    }
    return history;
}

vector<Book> Library::studentCurrentBorrowedBooks(int studentId) const {
    vector<Book> result;
    auto sit = studentIndexById_.find(studentId);
    if (sit == studentIndexById_.end()) {
        return result;
    }

    const Student& student = students_[sit->second];
    set<int> current(student.getCurrentBorrowedBookIds().begin(), student.getCurrentBorrowedBookIds().end());
    for (const Book& book : books_) {
        if (current.find(book.getId()) != current.end()) {
            result.push_back(book);
        }
    }
    return result;
}

double Library::studentPendingFine(int studentId) const {
    auto it = studentIndexById_.find(studentId);
    if (it == studentIndexById_.end()) {
        return 0.0;
    }
    return students_[it->second].getPendingFine();
}

bool Library::markStudentFinePaid(int studentId, double amount) {
    Student* student = findStudentById(studentId);
    if (student == nullptr) {
        return false;
    }

    if (amount <= 0 || amount > student->getPendingFine()) {
        return false;
    }

    double remaining = amount;
    for (Transaction& tx : transactions_) {
        if (tx.getStudentId() != studentId || !tx.isReturned() || tx.isFinePaid() || tx.getFineAmount() <= 0) {
            continue;
        }

        if (remaining >= tx.getFineAmount()) {
            tx.markFinePaid();
            remaining -= tx.getFineAmount();
        }

        if (remaining <= 0.0001) {
            break;
        }
    }

    student->payFine(amount);
    return true;
}

vector<Book> Library::getRecommendations(int studentId, size_t limit) const {
    auto it = studentIndexById_.find(studentId);
    if (it == studentIndexById_.end()) {
        return {};
    }
    return recommendationEngine_.recommendForStudent(students_[it->second], books_, transactions_, limit);
}

vector<Book> Library::getPopularBooks(size_t limit) const {
    return recommendationEngine_.popularBooks(books_, limit);
}

vector<pair<string, int>> Library::getTrendingGenres(size_t limit) const {
    return recommendationEngine_.trendingGenres(books_, transactions_, limit);
}

AnalyticsReport Library::generateAnalyticsReport(const string& today) const {
    AnalyticsReport report;

    report.totalBooksIssued = static_cast<int>(transactions_.size());
    report.overdueTransactions.clear();
    for (const Transaction& tx : transactions_) {
        if (!tx.isReturned() && tx.isOverdue(today)) {
            report.overdueTransactions.push_back(tx);
        }
    }

    report.mostBorrowedBooks = books_;
    sort(report.mostBorrowedBooks.begin(), report.mostBorrowedBooks.end(), [](const Book& left, const Book& right) {
        return left.getBorrowCount() > right.getBorrowCount();
    });
    if (report.mostBorrowedBooks.size() > 5) {
        report.mostBorrowedBooks.resize(5);
    }

    report.leastBorrowedBooks = books_;
    sort(report.leastBorrowedBooks.begin(), report.leastBorrowedBooks.end(), [](const Book& left, const Book& right) {
        return left.getBorrowCount() < right.getBorrowCount();
    });
    if (report.leastBorrowedBooks.size() > 5) {
        report.leastBorrowedBooks.resize(5);
    }

    map<int, int> activity;
    for (const Transaction& tx : transactions_) {
        activity[tx.getStudentId()]++;
    }

    report.mostActiveReaders.clear();
    for (const auto& entry : activity) {
        auto it = studentIndexById_.find(entry.first);
        if (it != studentIndexById_.end()) {
            report.mostActiveReaders.push_back({students_[it->second], entry.second});
        }
    }

    sort(report.mostActiveReaders.begin(), report.mostActiveReaders.end(), [](const auto& left, const auto& right) {
        return left.second > right.second;
    });
    if (report.mostActiveReaders.size() > 5) {
        report.mostActiveReaders.resize(5);
    }

    report.genreTrends = recommendationEngine_.trendingGenres(books_, transactions_, 5);
    return report;
}

const vector<Book>& Library::getAllBooks() const { return books_; }
const vector<Student>& Library::getAllStudents() const { return students_; }
const vector<Transaction>& Library::getAllTransactions() const { return transactions_; }

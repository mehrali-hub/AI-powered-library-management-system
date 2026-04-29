


#include <cctype>
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "AuthManager.h"
#include "DateUtils.h"
#include "InputUtils.h"
#include "Library.h"

using namespace std;

namespace {
bool readYesNoChoice(const string& prompt) {
    while (true) {
        string answer = InputUtils::readNonEmptyLine(prompt);
        for (char& ch : answer) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }

        if (answer == "y" || answer == "yes") {
            return true;
        }

        if (answer == "n" || answer == "no") {
            return false;
        }

        cout << "Invalid choice. Press y for yes or n for no.\n";
    }
}

void printHeader(const string& title) {
    cout << "\n===============================================\n";
    cout << title << "\n";
    cout << "===============================================\n";
}

void printBooks(const vector<Book>& books) {
    if (books.empty()) {
        cout << "No books found.\n";
        return;
    }

    cout << left
         << setw(5) << "ID"
         << setw(30) << "Title"
         << setw(22) << "Author"
         << setw(14) << "Genre"
         << setw(16) << "ISBN"
         << setw(10) << "Avail"
         << setw(10) << "Borrowed"
         << '\n';
    cout << string(107, '-') << '\n';

    for (const Book& book : books) {
        cout << left
             << setw(5) << book.getId()
             << setw(30) << book.getTitle().substr(0, 29)
             << setw(22) << book.getAuthor().substr(0, 21)
             << setw(14) << book.getGenre().substr(0, 13)
             << setw(16) << book.getIsbn().substr(0, 15)
             << setw(10) << (to_string(book.getAvailableCopies()) + "/" + to_string(book.getTotalCopies()))
             << setw(10) << book.getBorrowCount()
             << '\n';
    }
}

void displayAllBooks(const Library& library) {
    printHeader("All Books");
    printBooks(library.getAllBooks());
}

void searchBooks(Library& library) {
    printHeader("Search Books");
    cout << "1. By Title\n2. By Author\n3. By Genre\n4. By ISBN\n";
    const int choice = InputUtils::readInt("Choose option: ", 1, 4);
    const string query = InputUtils::readNonEmptyLine("Enter search text: ");

    vector<Book> results;
    switch (choice) {
        case 1: results = library.searchBooksByTitle(query); break;
        case 2: results = library.searchBooksByAuthor(query); break;
        case 3: results = library.searchBooksByGenre(query); break;
        case 4: results = library.searchBooksByIsbn(query); break;
        default: break;
    }

    printBooks(results);
}

void addBookFlow(Library& library) {
    printHeader("Add Book");
    const string title = InputUtils::readNonEmptyLine("Title: ");
    const string author = InputUtils::readNonEmptyLine("Author: ");
    const string genre = InputUtils::readNonEmptyLine("Genre: ");
    const string isbn = InputUtils::readNonEmptyLine("ISBN: ");
    const int copies = InputUtils::readInt("Total copies: ", 1, 1000);

    const int id = library.addBook(title, author, genre, isbn, copies);
    cout << "Book added successfully with ID: " << id << "\n";
}

void updateBookFlow(Library& library) {
    printHeader("Update Book");
    const int id = InputUtils::readInt("Book ID: ", 1, 1000000);
    const string title = InputUtils::readNonEmptyLine("New title: ");
    const string author = InputUtils::readNonEmptyLine("New author: ");
    const string genre = InputUtils::readNonEmptyLine("New genre: ");
    const string isbn = InputUtils::readNonEmptyLine("New ISBN: ");
    const int copies = InputUtils::readInt("Total copies: ", 1, 1000);

    if (library.updateBook(id, title, author, genre, isbn, copies)) {
        cout << "Book updated successfully.\n";
    } else {
        cout << "Book not found.\n";
    }
}

void deleteBookFlow(Library& library) {
    printHeader("Delete Book");
    const int id = InputUtils::readInt("Book ID: ", 1, 1000000);
    if (library.deleteBook(id)) {
        cout << "Book deleted successfully.\n";
    } else {
        cout << "Delete failed. Either book does not exist or it is currently issued.\n";
    }
}

void registerStudentFlow(Library& library, AuthManager& authManager) {
    printHeader("Register Student");
    const string email = InputUtils::readNonEmptyLine("Student Email: ");
    const string username = InputUtils::readNonEmptyLine("Desired username: ");

    string password;
    while (true) {
        password = InputUtils::readNonEmptyLine("Create Password (exactly 5 digits): ");
        if (authManager.isValidPassword(password)) {
            break;
        }

        if (!password.empty() && !all_of(password.begin(), password.end(), [](unsigned char ch) {
                return isdigit(ch);
            })) {
            cout << "Invalid password. Please enter only numbers.\n";
        } else {
            cout << "Weak password. Student password must be exactly 5 digits.\n";
        }
    }

    const string department = InputUtils::readNonEmptyLine("Department: ");

    string registrationMessage;
    const int id = authManager.registerUser(email, username, password, department, registrationMessage);
    if (id < 0) {
        cout << registrationMessage << "\n";
        return;
    }

    cout << "Student registered successfully. Student ID: " << id << "\n";
}

void updateStudentFlow(Library& library, AuthManager& authManager) {
    printHeader("Update Student Profile");
    const int id = InputUtils::readInt("Student ID: ", 1, 1000000);
    string name;
    while (true) {
        name = InputUtils::readNonEmptyLine("New username: ");
        if (authManager.isValidUsername(name)) {
            break;
        }
        cout << "Invalid username. Student username must start with a letter and contain only letters, digits, or underscores (3-20 characters).\n";
    }
    const string department = InputUtils::readNonEmptyLine("New department: ");

    if (library.updateStudent(id, name, department)) {
        cout << "Student profile updated.\n";
    } else {
        cout << "Student not found or username already exists.\n";
    }
}

void issueBookFlow(Library& library) {
    printHeader("Issue Book");
    const int studentId = InputUtils::readInt("Student ID: ", 1, 1000000);
    const int bookId = InputUtils::readInt("Book ID: ", 1, 1000000);
    const string issueDateInput = InputUtils::readLine("Issue date (YYYY-MM-DD) or press Enter for today: ");

    string actualIssueDate = issueDateInput;
    if (actualIssueDate.empty() || !DateUtils::isValidDate(actualIssueDate)) {
        actualIssueDate = DateUtils::currentDate();
    }

    const string dueDate = DateUtils::addDays(actualIssueDate, 14);
    string message;

    if (library.issueBook(studentId, bookId, actualIssueDate, dueDate, message)) {
        cout << message << " Due date: " << dueDate << "\n";
    } else {
        cout << message << "\n";
    }
}

void returnBookFlow(Library& library) {
    printHeader("Return Book");
    const int studentId = InputUtils::readInt("Student ID: ", 1, 1000000);
    const int bookId = InputUtils::readInt("Book ID: ", 1, 1000000);
    const string returnDateInput = InputUtils::readLine("Return date (YYYY-MM-DD) or press Enter for today: ");

    string returnDate = returnDateInput;
    if (returnDate.empty() || !DateUtils::isValidDate(returnDate)) {
        returnDate = DateUtils::currentDate();
    }

    constexpr double finePerDay = 10.0;
    string message;
    double chargedFine = 0.0;

    if (library.returnBook(studentId, bookId, returnDate, finePerDay, message, chargedFine)) {
        cout << message << " Fine charged: " << chargedFine << "\n";
    } else {
        cout << message << "\n";
    }
}

void viewStudentHistoryFlow(Library& library) {
    printHeader("View Student Borrowing History");
    const int studentId = InputUtils::readInt("Student ID: ", 1, 1000000);
    const vector<Transaction> history = library.studentBorrowingHistory(studentId);

    if (history.empty()) {
        cout << "No transaction history found.\n";
        return;
    }

    cout << left
         << setw(6) << "TxID"
         << setw(8) << "BookID"
         << setw(14) << "Issue"
         << setw(14) << "Due"
         << setw(14) << "Return"
         << setw(10) << "Fine"
         << setw(10) << "Paid"
         << '\n';
    cout << string(76, '-') << '\n';

    for (const Transaction& tx : history) {
        cout << left
             << setw(6) << tx.getId()
             << setw(8) << tx.getBookId()
             << setw(14) << tx.getIssueDate()
             << setw(14) << tx.getDueDate()
             << setw(14) << tx.getReturnDate()
             << setw(10) << tx.getFineAmount()
             << setw(10) << (tx.isFinePaid() ? "Yes" : "No")
             << '\n';
    }
}

void viewCurrentBorrowedBooksFlow(Library& library, int studentId) {
    printHeader("Current Borrowed Books");
    printBooks(library.studentCurrentBorrowedBooks(studentId));
}

void pendingFineFlow(Library& library) {
    printHeader("Pending Fines");
    const vector<Student>& students = library.getAllStudents();
    bool foundAny = false;

    cout << left << setw(8) << "ID" << setw(24) << "Username" << setw(14) << "Pending Fine" << '\n';
    cout << string(46, '-') << '\n';
    for (const Student& student : students) {
        const double fine = library.studentPendingFine(student.getId());
        if (fine > 0.0) {
            foundAny = true;
            cout << left << setw(8) << student.getId() << setw(24) << student.getName().substr(0, 23)
                 << setw(14) << fine << '\n';
        }
    }

    if (!foundAny) {
        cout << "No pending fines.\n";
    }
}

void markFinePaidFlow(Library& library) {
    printHeader("Mark Fine As Paid");
    const int studentId = InputUtils::readInt("Student ID: ", 1, 1000000);
    const double pending = library.studentPendingFine(studentId);
    cout << "Current pending fine: " << pending << "\n";
    if (pending <= 0.0) {
        cout << "No pending fine to pay.\n";
        return;
    }

    const double amount = InputUtils::readDouble("Amount to pay: ", 0.01);
    if (library.markStudentFinePaid(studentId, amount)) {
        cout << "Fine payment recorded. Remaining: " << library.studentPendingFine(studentId) << "\n";
    } else {
        cout << "Unable to process fine payment.\n";
    }
}

void analyticsFlow(const Library& library) {
    printHeader("Analytics Dashboard");
    const AnalyticsReport report = library.generateAnalyticsReport(DateUtils::currentDate());

    cout << "Total books issued: " << report.totalBooksIssued << "\n";
    cout << "Current overdue books: " << report.overdueTransactions.size() << "\n\n";

    cout << "Most borrowed books:\n";
    for (const Book& book : report.mostBorrowedBooks) {
        cout << "- " << book.getTitle() << " (" << book.getBorrowCount() << " issues)\n";
    }

    cout << "\nLeast borrowed books:\n";
    for (const Book& book : report.leastBorrowedBooks) {
        cout << "- " << book.getTitle() << " (" << book.getBorrowCount() << " issues)\n";
    }

    cout << "\nMost active readers:\n";
    for (const auto& entry : report.mostActiveReaders) {
        cout << "- " << entry.first.getName() << " (" << entry.second << " transactions)\n";
    }

    cout << "\nGenre popularity trends:\n";
    for (const auto& trend : report.genreTrends) {
        cout << "- " << trend.first << ": " << trend.second << " borrows\n";
    }
}

void studentRecommendationFlow(const Library& library, int studentId) {
    printHeader("AI Recommendations");
    vector<Book> recs = library.getRecommendations(studentId, 5);
    if (recs.empty()) {
        cout << "No recommendations available yet.\n";
        return;
    }

    cout << "Recommended for you based on borrowing history:\n";
    for (const Book& b : recs) {
        cout << "- " << b.getTitle() << " by " << b.getAuthor() << " [" << b.getGenre() << "]\n";
    }

    cout << "\nPopular books students also borrow:\n";
    for (const Book& b : library.getPopularBooks(3)) {
        cout << "- " << b.getTitle() << " (borrowed " << b.getBorrowCount() << " times)\n";
    }

    cout << "\nTrending categories:\n";
    for (const auto& trend : library.getTrendingGenres(3)) {
        cout << "- " << trend.first << " (" << trend.second << " borrows)\n";
    }
}

void librarianMenu(Library& library, AuthManager& authManager, Librarian& librarian) {
    (void)librarian;
    try {
        while (true) {
            printHeader("Librarian Dashboard");
            cout << "1. Add Book\n"
                 << "2. Update Book\n"
                 << "3. Delete Book\n"
                 << "4. Search Books\n"
                 << "5. Display All Books\n"
                 << "6. Register Student\n"
                 << "7. Update Student Profile\n"
                 << "8. View Student Borrowing History\n"
                 << "9. Issue Book\n"
                 << "10. Return Book\n"
                 << "11. View Pending Fines\n"
                 << "12. Mark Fine As Paid\n"
                 << "13. Analytics Dashboard\n"
                 << "14. Save Data\n"
                 << "0. Logout\n";

            const int choice = InputUtils::readInt("Select option: ", 0, 14);
            switch (choice) {
                case 1: addBookFlow(library); break;
                case 2: updateBookFlow(library); break;
                case 3: deleteBookFlow(library); break;
                case 4: searchBooks(library); break;
                case 5: displayAllBooks(library); break;
                case 6: registerStudentFlow(library, authManager); break;
                case 7: updateStudentFlow(library, authManager); break;
                case 8: viewStudentHistoryFlow(library); break;
                case 9: issueBookFlow(library); break;
                case 10: returnBookFlow(library); break;
                case 11: pendingFineFlow(library); break;
                case 12: markFinePaidFlow(library); break;
                case 13: analyticsFlow(library); break;
                case 14:
                    if (library.save()) {
                        cout << "Data saved successfully.\n";
                    } else {
                        cout << "Unable to save data.\n";
                    }
                    break;
                case 0:
                    library.save();
                    return;
                default:
                    break;
            }
        }
    } catch (const InputUtils::MaxRetryExceeded& ex) {
        cout << ex.what() << "\n";
        library.save();
        return;
    }
}

void studentMenu(Library& library, Student& student) {
    try {
        while (true) {
            printHeader("Student Dashboard - " + student.getName());
            cout << "1. Search Books\n"
                 << "2. Display All Books\n"
                 << "3. View Current Borrowed Books\n"
                 << "4. View Borrowing History\n"
                 << "5. AI Recommendations\n"
                 << "6. View Pending Fine\n"
                 << "0. Logout\n";

            const int choice = InputUtils::readInt("Select option: ", 0, 6);
            switch (choice) {
                case 1: searchBooks(library); break;
                case 2: displayAllBooks(library); break;
                case 3: viewCurrentBorrowedBooksFlow(library, student.getId()); break;
                case 4: {
                    printHeader("My Borrowing History");
                    const vector<Transaction> history = library.studentBorrowingHistory(student.getId());
                    if (history.empty()) {
                        cout << "No history found.\n";
                    } else {
                        for (const Transaction& tx : history) {
                            cout << "Book ID: " << tx.getBookId()
                                 << " | Issued: " << tx.getIssueDate()
                                 << " | Due: " << tx.getDueDate()
                                 << " | Returned: " << tx.getReturnDate()
                                 << " | Fine: " << tx.getFineAmount()
                                 << '\n';
                        }
                    }
                    break;
                }
                case 5: studentRecommendationFlow(library, student.getId()); break;
                case 6:
                    printHeader("Pending Fine");
                    cout << "Your pending fine: " << library.studentPendingFine(student.getId()) << "\n";
                    break;
                case 0:
                    library.save();
                    return;
                default:
                    break;
            }
        }
    } catch (const InputUtils::MaxRetryExceeded& ex) {
        cout << ex.what() << "\n";
        library.save();
        return;
    }
}

void handleLibrarianLogin(Library& library, AuthManager& authManager) {
    printHeader("Librarian Login");
    try {
        const string username = InputUtils::readNonEmptyLine("Enter Username: ");
        const string password = InputUtils::readNonEmptyLine("Enter Password: ");

        const LoginResult result = authManager.loginUser(AuthUserType::Librarian, "", username, password);
        if (result.status == LoginStatus::Success) {
            cout << "Login successful. Welcome " << username << "\n";
            Librarian sessionLibrarian(0, username, "", "ADMIN");
            librarianMenu(library, authManager, sessionLibrarian);

            const bool saveAdmin = readYesNoChoice("Do you want to save this admin username and password? (y/n): ");
            if (saveAdmin) {
                string saveMessage;
                if (authManager.saveAdminCredentials(username, password, saveMessage)) {
                    cout << "Info saved successfully.\n";
                } else {
                    cout << saveMessage << "\n";
                }
            } else {
                cout << "Info not saved.\n";
            }
            return;
        }

        cout << result.message << "\n";
        if (!result.suggestions.empty()) {
            cout << "Suggested usernames:\n";
            for (size_t index = 0; index < result.suggestions.size(); ++index) {
                cout << index + 1 << ". " << result.suggestions[index] << '\n';
            }
        }
    } catch (const InputUtils::MaxRetryExceeded& ex) {
        cout << ex.what() << "\n";
        return;
    }
}

void handleStudentLogin(Library& library, AuthManager& authManager) {
    printHeader("Student Login");
    try {
        const string email = InputUtils::readNonEmptyLine("Enter Email: ");
        const string username = InputUtils::readNonEmptyLine("Enter Username: ");
        const string password = InputUtils::readNonEmptyLine("Enter Password: ");

        const LoginResult result = authManager.loginUser(AuthUserType::Student, email, username, password);
        if (result.status == LoginStatus::Success && result.student != nullptr) {
            cout << "Login successful. Welcome " << result.student->getName() << "\n";
            studentMenu(library, *result.student);
            return;
        }

        cout << result.message << "\n";
        if (!result.suggestions.empty()) {
            cout << "Suggested usernames:\n";
            for (size_t index = 0; index < result.suggestions.size(); ++index) {
                cout << index + 1 << ". " << result.suggestions[index] << '\n';
            }
        }
    } catch (const InputUtils::MaxRetryExceeded& ex) {
        cout << ex.what() << "\n";
        return;
    }
}
}  // namespace

int main() {
    Library library("data");
    AuthManager authManager(library);
    library.load();
    library.ensureSeedData();
    library.save();

    while (true) {
        printHeader("Smart AI-Powered Library Management System");
        cout << "1. Librarian Login\n"
             << "2. Student Login\n"
             << "3. Exit\n";

        int choice = 3;
        try {
            choice = InputUtils::readInt("Choose option: ", 1, 3);
        } catch (const InputUtils::MaxRetryExceeded& ex) {
            cout << ex.what() << "\n";
            library.save();
            cout << "Goodbye.\n";
            break;
        }

        if (choice == 1) {
            handleLibrarianLogin(library, authManager);
        } else if (choice == 2) {
            handleStudentLogin(library, authManager);
        } else {
            library.save();
            cout << "Goodbye.\n";
            break;
        }
    }

    return 0;
}
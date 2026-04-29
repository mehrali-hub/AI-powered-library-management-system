using namespace std;

#pragma once

#include <string>
#include <vector>

#include "Book.h"
#include "Librarian.h"
#include "Student.h"
#include "Transaction.h"

class DataStore {
public:
    static bool ensureDataFolder(const string& folderPath);

    static bool loadBooks(const string& filePath, vector<Book>& books);
    static bool saveBooks(const string& filePath, const vector<Book>& books);

    static bool loadStudents(const string& filePath, vector<Student>& students);
    static bool saveStudents(const string& filePath, const vector<Student>& students);

    static bool loadLibrarians(const string& filePath, vector<Librarian>& librarians);
    static bool saveLibrarians(const string& filePath, const vector<Librarian>& librarians);

    static bool loadTransactions(const string& filePath, vector<Transaction>& transactions);
    static bool saveTransactions(const string& filePath, const vector<Transaction>& transactions);
};

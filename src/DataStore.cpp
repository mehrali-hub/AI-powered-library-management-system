#include "DataStore.h"

#include <filesystem>
#include <fstream>
#include <string>
using namespace std;


bool DataStore::ensureDataFolder(const string& folderPath) {
    error_code ec;
    if (filesystem::exists(folderPath, ec)) {
        return true;
    }
    return filesystem::create_directories(folderPath, ec);
}

namespace {
template <typename T>
bool loadItems(const string& filePath, vector<T>& items) {
    items.clear();
    ifstream in(filePath);
    if (!in.is_open()) {
        return false;
    }

    string line;
    while (getline(in, line)) {
        if (line.empty()) {
            continue;
        }
        items.push_back(T::deserialize(line));
    }
    return true;
}

template <typename T>
bool saveItems(const string& filePath, const vector<T>& items) {
    ofstream out(filePath, ios::trunc);
    if (!out.is_open()) {
        return false;
    }

    for (const T& item : items) {
        out << item.serialize() << '\n';
    }
    return true;
}
}

bool DataStore::loadBooks(const string& filePath, vector<Book>& books) {
    return loadItems(filePath, books);
}

bool DataStore::saveBooks(const string& filePath, const vector<Book>& books) {
    return saveItems(filePath, books);
}

bool DataStore::loadStudents(const string& filePath, vector<Student>& students) {
    return loadItems(filePath, students);
}

bool DataStore::saveStudents(const string& filePath, const vector<Student>& students) {
    return saveItems(filePath, students);
}

bool DataStore::loadLibrarians(const string& filePath, vector<Librarian>& librarians) {
    return loadItems(filePath, librarians);
}

bool DataStore::saveLibrarians(const string& filePath, const vector<Librarian>& librarians) {
    return saveItems(filePath, librarians);
}

bool DataStore::loadTransactions(const string& filePath, vector<Transaction>& transactions) {
    return loadItems(filePath, transactions);
}

bool DataStore::saveTransactions(const string& filePath, const vector<Transaction>& transactions) {
    return saveItems(filePath, transactions);
}

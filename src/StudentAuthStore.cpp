#include "StudentAuthStore.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <sstream>

using namespace std;

namespace {
vector<string> split(const string& input, char delimiter) {
    vector<string> parts;
    string token;
    stringstream ss(input);
    while (getline(ss, token, delimiter)) {
        parts.push_back(token);
    }
    return parts;
}

string toLower(const string& value) {
    string out = value;
    transform(out.begin(), out.end(), out.begin(), [](unsigned char ch) {
        return static_cast<char>(tolower(ch));
    });
    return out;
}
}

StudentAuthStore::StudentAuthStore(const string& filePath) : filePath_(filePath) {
}

bool StudentAuthStore::ensureInitialized() const {
    error_code ec;
    const filesystem::path file(filePath_);
    const filesystem::path folder = file.parent_path();

    if (!folder.empty() && !filesystem::exists(folder, ec)) {
        if (!filesystem::create_directories(folder, ec)) {
            return false;
        }
    }

    if (!filesystem::exists(file, ec)) {
        ofstream out(filePath_);
        return out.is_open();
    }

    return true;
}

vector<StudentEmailRecord> StudentAuthStore::load() const {
    vector<StudentEmailRecord> records;
    ifstream in(filePath_);
    if (!in.is_open()) {
        return records;
    }

    string line;
    while (getline(in, line)) {
        if (line.empty()) {
            continue;
        }

        const vector<string> parts = split(line, '|');
        if (parts.size() != 2) {
            continue;
        }

        records.push_back({parts[0], parts[1]});
    }

    return records;
}

bool StudentAuthStore::save(const vector<StudentEmailRecord>& records) const {
    ofstream out(filePath_, ios::trunc);
    if (!out.is_open()) {
        return false;
    }

    for (const StudentEmailRecord& record : records) {
        out << record.username << '|' << record.email << '\n';
    }

    return true;
}

bool StudentAuthStore::upsertEmail(const string& username, const string& email) const {
    vector<StudentEmailRecord> records = load();
    const string lowered = toLower(username);

    for (StudentEmailRecord& record : records) {
        if (toLower(record.username) == lowered) {
            record.username = username;
            record.email = email;
            return save(records);
        }
    }

    records.push_back({username, email});
    return save(records);
}

string StudentAuthStore::findEmailByUsername(const string& username) const {
    const vector<StudentEmailRecord> records = load();
    const string lowered = toLower(username);
    for (const StudentEmailRecord& record : records) {
        if (toLower(record.username) == lowered) {
            return record.email;
        }
    }

    return "";
}
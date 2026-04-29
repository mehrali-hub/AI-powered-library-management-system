#include "Librarian.h"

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

Librarian::Librarian() : User() {
}

Librarian::Librarian(int id, const string& name, const string& password, const string& employeeCode)
    : User(id, name, password), employeeCode_(employeeCode) {
}

string Librarian::getRole() const { return "Librarian"; }
const string& Librarian::getEmployeeCode() const { return employeeCode_; }

string Librarian::serialize() const {
    ostringstream out;
    out << id_ << '|'
        << name_ << '|'
        << password_ << '|'
        << employeeCode_;
    return out.str();
}

Librarian Librarian::deserialize(const string& line) {
    const vector<string> parts = split(line, '|');
    if (parts.size() != 4) {
        throw runtime_error("Invalid librarian record");
    }

    return Librarian(
        stoi(parts[0]),
        parts[1],
        parts[2],
        parts[3]
    );
}

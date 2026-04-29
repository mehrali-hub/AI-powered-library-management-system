using namespace std;

#pragma once

#include <string>

#include "User.h"

class Librarian : public User {
private:
    string employeeCode_;

public:
    Librarian();
    Librarian(int id, const string& name, const string& password, const string& employeeCode);

    string getRole() const override;
    const string& getEmployeeCode() const;

    string serialize() const;
    static Librarian deserialize(const string& line);
};

using namespace std;

#pragma once

#include <string>

class User {
protected:
    int id_;
    string name_;
    string password_;

public:
    User();
    User(int id, const string& name, const string& password);
    virtual ~User() = default;

    int getId() const;
    const string& getName() const;
    bool checkPassword(const string& password) const;
    void setName(const string& name);
    void setPassword(const string& password);

    virtual string getRole() const = 0;
};

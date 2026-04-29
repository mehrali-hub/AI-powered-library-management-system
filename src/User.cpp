#include "User.h"
using namespace std;


User::User() : id_(0) {
}

User::User(int id, const string& name, const string& password)
    : id_(id), name_(name), password_(password) {
}

int User::getId() const { return id_; }
const string& User::getName() const { return name_; }

bool User::checkPassword(const string& password) const {
    return password_ == password;
}

void User::setName(const string& name) { name_ = name; }
void User::setPassword(const string& password) { password_ = password; }

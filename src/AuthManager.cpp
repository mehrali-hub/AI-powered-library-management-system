#include "AuthManager.h"

#include <algorithm>
#include <cctype>

#include "InputUtils.h"

using namespace std;

namespace {
string toLower(const string& value) {
    string output = value;
    transform(output.begin(), output.end(), output.begin(), [](unsigned char ch) {
        return static_cast<char>(tolower(ch));
    });
    return output;
}

bool isDigitsOnly(const string& value) {
    return !value.empty() && all_of(value.begin(), value.end(), [](unsigned char ch) {
        return isdigit(ch);
    });
}

bool startsWithIgnoreCase(const string& value, const string& prefix) {
    if (value.size() < prefix.size()) {
        return false;
    }

    return toLower(value.substr(0, prefix.size())) == toLower(prefix);
}

bool usernameMatchesEmail(const string& username, const string& email) {
    const size_t atPos = email.find('@');
    if (atPos == string::npos || atPos == 0) {
        return false;
    }

    const string localPart = toLower(email.substr(0, atPos));
    const string loweredUsername = toLower(username);
        return localPart.find(loweredUsername) != string::npos ||
            loweredUsername.find(localPart) != string::npos;
}
}

AuthManager::AuthManager(Library& library)
    : library_(library), adminStore_("data/admins.txt"), studentAuthStore_("data/student_auth.txt") {
    studentAuthStore_.ensureInitialized();
}

bool AuthManager::isValidUsername(const string& username) const {
    return isValidStudentUsername(username);
}

bool AuthManager::isValidPassword(const string& password) const {
    return isValidStudentPassword(password);
}

bool AuthManager::isUsernameAvailable(const string& username) const {
    return !library_.usernameExists(username);
}

vector<string> AuthManager::generateUsernameSuggestions(const string& desiredUsername, size_t limit) const {
    return library_.suggestAvailableUsernames(desiredUsername, limit);
}

int AuthManager::registerUser(const string& email, const string& username, const string& password,
                              const string& department, string& message) {
    if (!isValidEmail(email)) {
        message = "Invalid email. Please enter a valid email address (e.g., student@example.com).";
        return -1;
    }

    if (!usernameMatchesEmail(username, email)) {
        message = "Username must match your email.";
        return -1;
    }

    if (!isValidStudentPassword(password)) {
        message = "Invalid password. Student password must be exactly 5 digits.";
        return -1;
    }

    if (department.empty()) {
        message = "Department cannot be empty.";
        return -1;
    }

    const int id = library_.registerStudent(username, password, department);
    if (id < 0) {
        message = "Username already exists.";
        return -1;
    }

    if (!studentAuthStore_.upsertEmail(username, email)) {
        message = "Student created but email mapping could not be saved.";
        return id;
    }

    message = "Student registered successfully.";
    return id;
}

bool AuthManager::saveAdminCredentials(const string& username, const string& password,
                                       string& message) {
    if (!isValidAdminUsername(username)) {
        message = "Admin username format is invalid. Use admin1, admin2, ...";
        return false;
    }

    if (password != "admin123@") {
        message = "Admin password is invalid.";
        return false;
    }

    if (!adminStore_.ensureInitialized()) {
        message = "Admin authentication store is unavailable.";
        return false;
    }

    if (!adminStore_.addIfMissing(username, password)) {
        message = "Could not save admin credentials.";
        return false;
    }

    message = "Admin credentials saved successfully.";
    return true;
}

bool AuthManager::ensureAdminStoreReady(string& message) {
    if (!adminStore_.ensureInitialized()) {
        message = "Failed to initialize admin authentication store.";
        return false;
    }

    message.clear();
    return true;
}

LoginResult AuthManager::loginUser(AuthUserType userType, const string& email, const string& username,
                                   const string& password) {
    if (username.empty() || password.empty()) {
        return {LoginStatus::EmptyInput, nullptr, nullptr, "Username and password cannot be empty.", {}};
    }

    if (userType == AuthUserType::Librarian) {
        if (!isValidAdminUsername(username)) {
            return {LoginStatus::UsernameNotFound, nullptr, nullptr,
                    "Username not found. Librarian username must be in the form admin1, admin2, ...",
                    generateLoginSuggestions(userType, username, 5)};
        }

        if (password != "admin123@") {
            return {LoginStatus::IncorrectPassword, nullptr, nullptr,
                    "Incorrect password. Hint: ad......@", {}};
        }

        return {LoginStatus::Success, nullptr, nullptr, "Login successful.", {}};
    }

    if (email.empty()) {
        return {LoginStatus::EmptyInput, nullptr, nullptr,
                "Email is required for student login.", {}};
    }

    if (!isValidEmail(email)) {
        return {LoginStatus::EmptyInput, nullptr, nullptr,
                "Invalid email. Please enter a valid email address.", {}};
    }

    if (!usernameMatchesEmail(username, email)) {
        return {LoginStatus::IncorrectPassword, nullptr, nullptr,
                "Username must match your email.", {}};
    }

    if (!isDigitsOnly(password)) {
        return {LoginStatus::IncorrectPassword, nullptr, nullptr,
                "Please enter only numbers for the student password.", {}};
    }

    if (password.size() != 5) {
        return {LoginStatus::IncorrectPassword, nullptr, nullptr,
                "Weak password. Student password must be exactly 5 digits.", {}};
    }

    studentAuthStore_.upsertEmail(username, email);

    static Student sessionStudent;
    sessionStudent = Student(0, username, password, "", {}, {}, 0.0);

    return {LoginStatus::Success, nullptr, &sessionStudent, "Login successful.", {}};
}

bool AuthManager::isValidStudentUsername(const string& username) const {
    return !username.empty();
}

bool AuthManager::isValidStudentPassword(const string& password) const {
    return password.size() == 5 && isDigitsOnly(password);
}

bool AuthManager::isValidAdminUsername(const string& username) const {
    if (!startsWithIgnoreCase(username, "admin")) {
        return false;
    }

    if (username.size() <= 5) {
        return false;
    }

    for (size_t index = 5; index < username.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(username[index]))) {
            return false;
        }
    }

    return true;
}

vector<string> AuthManager::generateLoginSuggestions(AuthUserType userType,
                                                     const string& attemptedUsername,
                                                     size_t limit) const {
    vector<string> suggestions;
    const string loweredAttempt = toLower(attemptedUsername);

    if (userType == AuthUserType::Librarian) {
        for (int i = 1; i <= static_cast<int>(limit); ++i) {
            suggestions.push_back("admin" + to_string(i));
        }
        return suggestions;
    }

    const vector<Student>& students = library_.getAllStudents();
    for (const Student& student : students) {
        if (suggestions.size() >= limit) {
            break;
        }

        const string candidate = student.getName();
        const string loweredCandidate = toLower(candidate);
        if (loweredAttempt.empty() ||
            loweredCandidate.find(loweredAttempt) != string::npos ||
            loweredAttempt.find(loweredCandidate) != string::npos) {
            suggestions.push_back(candidate);
        }
    }

    if (suggestions.size() < limit) {
        for (const Student& student : students) {
            if (suggestions.size() >= limit) {
                break;
            }
            const string candidate = student.getName();
            if (find(suggestions.begin(), suggestions.end(), candidate) == suggestions.end()) {
                suggestions.push_back(candidate);
            }
        }
    }

    return suggestions;
}

bool AuthManager::isValidEmail(const string& email) const {
    if (email.empty() || email.size() > 100) {
        return false;
    }

    const size_t atPos = email.find('@');
    if (atPos == string::npos || atPos == 0 || atPos + 1 >= email.size()) {
        return false;
    }

    const size_t dotPos = email.find('.', atPos + 1);
    if (dotPos == string::npos || dotPos + 1 >= email.size()) {
        return false;
    }

    return true;
}
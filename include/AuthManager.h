#pragma once

#include <string>
#include <vector>

#include "AdminAuthStore.h"
#include "Library.h"
#include "StudentAuthStore.h"

enum class AuthUserType {
    Librarian,
    Student
};

enum class LoginStatus {
    Success,
    UsernameNotFound,
    IncorrectPassword,
    EmptyInput
};

struct LoginResult {
    LoginStatus status;
    Librarian* librarian;
    Student* student;
    std::string message;
    std::vector<std::string> suggestions;
};

class AuthManager {
private:
    Library& library_;
    AdminAuthStore adminStore_;
    StudentAuthStore studentAuthStore_;

    bool isValidStudentUsername(const std::string& username) const;
    bool isValidStudentPassword(const std::string& password) const;
    bool isValidAdminUsername(const std::string& username) const;
    bool isValidEmail(const std::string& email) const;
    std::vector<std::string> generateLoginSuggestions(AuthUserType userType,
                                                      const std::string& attemptedUsername,
                                                      size_t limit = 5) const;

public:
    explicit AuthManager(Library& library);

    bool isValidUsername(const std::string& username) const;
    bool isValidPassword(const std::string& password) const;
    bool isUsernameAvailable(const std::string& username) const;
    std::vector<std::string> generateUsernameSuggestions(const std::string& desiredUsername,
                                                         size_t limit = 5) const;

    int registerUser(const std::string& email, const std::string& username, const std::string& password,
                     const std::string& department, std::string& message);
    bool saveAdminCredentials(const std::string& username, const std::string& password,
                              std::string& message);

    bool ensureAdminStoreReady(std::string& message);

    LoginResult loginUser(AuthUserType userType, const std::string& email, const std::string& username,
                          const std::string& password);
};
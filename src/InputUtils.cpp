#include "InputUtils.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <limits>
using namespace std;


namespace InputUtils {
namespace {
constexpr int kMaxInvalidAttempts = 3;

bool isUsernameCharacter(unsigned char ch) {
    return isalnum(ch) || ch == '_';
}

void incrementAttemptsOrThrow(int& invalidAttempts) {
    ++invalidAttempts;
    if (invalidAttempts >= kMaxInvalidAttempts) {
        throw MaxRetryExceeded();
    }
}
}

MaxRetryExceeded::MaxRetryExceeded()
    : runtime_error("Too many invalid attempts. You have been logged out.") {
}

int readInt(const string& prompt, int minValue, int maxValue) {
    int value;
    int invalidAttempts = 0;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minValue && value <= maxValue) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid input. Please try again.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        incrementAttemptsOrThrow(invalidAttempts);
    }
}

double readDouble(const string& prompt, double minValue) {
    double value;
    int invalidAttempts = 0;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minValue) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid input. Please try again.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        incrementAttemptsOrThrow(invalidAttempts);
    }
}

string readLine(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

string readOptionalLine(const string& prompt) {
    return readLine(prompt);
}

string readNonEmptyLine(const string& prompt) {
    int invalidAttempts = 0;
    while (true) {
        const string value = readLine(prompt);
        if (!value.empty()) {
            return value;
        }
        cout << "Input cannot be empty. Please try again.\n";
        incrementAttemptsOrThrow(invalidAttempts);
    }
}

bool isValidUsername(const string& value) {
    if (value.size() < 3 || value.size() > 20) {
        return false;
    }

    if (!isalpha(static_cast<unsigned char>(value[0]))) {
        return false;
    }

    for (unsigned char ch : value) {
        if (!isUsernameCharacter(ch)) {
            return false;
        }
    }

    return true;
}

bool isValidPassword(const string& value) {
    return value.size() == 5 && all_of(value.begin(), value.end(), [](unsigned char ch) {
        return isdigit(ch);
    });
}

string readValidatedUsername(const string& prompt) {
    int invalidAttempts = 0;
    while (true) {
        const string value = readNonEmptyLine(prompt);
        if (isValidUsername(value)) {
            return value;
        }

        cout << "Invalid username format. Use 3-20 characters, start with a letter, and use only letters, digits, or underscores.\n";
        incrementAttemptsOrThrow(invalidAttempts);
    }
}

string readValidatedName(const string& prompt) {
    return readValidatedUsername(prompt);
}

string readPasswordWithLength(const string& prompt, size_t requiredLength) {
    int invalidAttempts = 0;
    while (true) {
        const string value = readLine(prompt);
        if (requiredLength == 5) {
            if (isValidPassword(value)) {
                return value;
            }

            if (!value.empty() && !all_of(value.begin(), value.end(), [](unsigned char ch) {
                    return isdigit(ch);
                })) {
                cout << "Invalid password format. Please enter only numbers.\n";
            } else {
                cout << "Weak password. Please enter exactly 5 digits.\n";
            }
            incrementAttemptsOrThrow(invalidAttempts);
            continue;
        }

        if (value.size() == requiredLength) {
            return value;
        }

        cout << "Invalid password. Please enter exactly " << requiredLength << " characters.\n";
        incrementAttemptsOrThrow(invalidAttempts);
    }
}

string readValidatedPassword(const string& prompt) {
    return readPasswordWithLength(prompt, 5);
}
}

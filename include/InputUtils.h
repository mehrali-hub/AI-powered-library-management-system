using namespace std;

#pragma once

#include <stdexcept>
#include <string>

namespace InputUtils {
class MaxRetryExceeded : public std::runtime_error {
public:
	MaxRetryExceeded();
};

int readInt(const string& prompt, int minValue, int maxValue);
double readDouble(const string& prompt, double minValue);
string readLine(const string& prompt);
string readOptionalLine(const string& prompt);
string readNonEmptyLine(const string& prompt);
bool isValidUsername(const string& value);
bool isValidPassword(const string& value);
string readValidatedUsername(const string& prompt);
string readValidatedName(const string& prompt);
string readPasswordWithLength(const string& prompt, size_t requiredLength);
string readValidatedPassword(const string& prompt);
}

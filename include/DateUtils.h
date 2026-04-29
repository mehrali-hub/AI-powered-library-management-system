using namespace std;

#pragma once

#include <string>

namespace DateUtils {
string currentDate();
bool isValidDate(const string& date);
int daysBetween(const string& startDate, const string& endDate);
string addDays(const string& date, int days);
}

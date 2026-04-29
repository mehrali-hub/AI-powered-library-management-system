#include "DateUtils.h"

#include <ctime>
#include <iomanip>
#include <sstream>
using namespace std;


namespace {
bool parseDate(const string& date, tm& tmValue) {
    istringstream in(date);
    in >> get_time(&tmValue, "%Y-%m-%d");
    return !in.fail();
}
}

namespace DateUtils {
string currentDate() {
    time_t now = time(nullptr);
    tm localTime = *localtime(&now);
    ostringstream out;
    out << put_time(&localTime, "%Y-%m-%d");
    return out.str();
}

bool isValidDate(const string& date) {
    tm tmValue = {};
    return parseDate(date, tmValue);
}

int daysBetween(const string& startDate, const string& endDate) {
    tm startTm = {};
    tm endTm = {};
    if (!parseDate(startDate, startTm) || !parseDate(endDate, endTm)) {
        return 0;
    }

    const time_t startTime = mktime(&startTm);
    const time_t endTime = mktime(&endTm);
    const double seconds = difftime(endTime, startTime);
    return static_cast<int>(seconds / (60 * 60 * 24));
}

string addDays(const string& date, int days) {
    tm dateTm = {};
    if (!parseDate(date, dateTm)) {
        return date;
    }

    time_t value = mktime(&dateTm);
    value += static_cast<long long>(days) * 24LL * 60LL * 60LL;
    tm result = *localtime(&value);

    ostringstream out;
    out << put_time(&result, "%Y-%m-%d");
    return out.str();
}
}

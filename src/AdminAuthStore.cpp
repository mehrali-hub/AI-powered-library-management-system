#include "AdminAuthStore.h"

#include <filesystem>
#include <fstream>
#include <sstream>

using namespace std;

namespace {
vector<string> split(const string& input, char delimiter) {
    vector<string> parts;
    string token;
    stringstream ss(input);
    while (getline(ss, token, delimiter)) {
        parts.push_back(token);
    }
    return parts;
}
}

AdminAuthStore::AdminAuthStore(const string& filePath) : filePath_(filePath) {
}

bool AdminAuthStore::ensureInitialized() const {
    error_code ec;
    const filesystem::path path(filePath_);
    const filesystem::path folder = path.parent_path();

    if (!folder.empty() && !filesystem::exists(folder, ec)) {
        if (!filesystem::create_directories(folder, ec)) {
            return false;
        }
    }

    if (!filesystem::exists(path, ec)) {
        ofstream out(filePath_);
        if (!out.is_open()) {
            return false;
        }
        out << "admin1|admin123@\n";
    }

    return true;
}

vector<AdminCredential> AdminAuthStore::load() const {
    vector<AdminCredential> admins;
    ifstream in(filePath_);
    if (!in.is_open()) {
        return admins;
    }

    string line;
    while (getline(in, line)) {
        if (line.empty()) {
            continue;
        }

        const vector<string> parts = split(line, '|');
        if (parts.size() != 2) {
            continue;
        }

        admins.push_back({parts[0], parts[1]});
    }

    return admins;
}

bool AdminAuthStore::save(const vector<AdminCredential>& admins) const {
    ofstream out(filePath_, ios::trunc);
    if (!out.is_open()) {
        return false;
    }

    for (const AdminCredential& admin : admins) {
        out << admin.username << '|' << admin.password << '\n';
    }

    return true;
}

bool AdminAuthStore::addIfMissing(const string& username, const string& password) const {
    vector<AdminCredential> admins = load();
    for (const AdminCredential& admin : admins) {
        if (admin.username == username) {
            return true;
        }
    }

    admins.push_back({username, password});
    return save(admins);
}
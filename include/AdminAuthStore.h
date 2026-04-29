#pragma once

#include <string>
#include <vector>

struct AdminCredential {
    std::string username;
    std::string password;
};

class AdminAuthStore {
private:
    std::string filePath_;

public:
    explicit AdminAuthStore(const std::string& filePath = "data/admins.txt");

    bool ensureInitialized() const;
    std::vector<AdminCredential> load() const;
    bool save(const std::vector<AdminCredential>& admins) const;
    bool addIfMissing(const std::string& username, const std::string& password) const;
};
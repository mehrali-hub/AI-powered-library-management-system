#pragma once

#include <string>
#include <vector>

struct StudentEmailRecord {
    std::string username;
    std::string email;
};

class StudentAuthStore {
private:
    std::string filePath_;

public:
    explicit StudentAuthStore(const std::string& filePath = "data/student_auth.txt");

    bool ensureInitialized() const;
    std::vector<StudentEmailRecord> load() const;
    bool save(const std::vector<StudentEmailRecord>& records) const;
    bool upsertEmail(const std::string& username, const std::string& email) const;
    std::string findEmailByUsername(const std::string& username) const;
};
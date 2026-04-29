using namespace std;

#pragma once

#include <string>

class Book {
private:
    int id_;
    string title_;
    string author_;
    string genre_;
    string isbn_;
    int totalCopies_;
    int availableCopies_;
    int borrowCount_;

public:
    Book();
    Book(int id, const string& title, const string& author, const string& genre,
         const string& isbn, int totalCopies, int availableCopies, int borrowCount);

    int getId() const;
    const string& getTitle() const;
    const string& getAuthor() const;
    const string& getGenre() const;
    const string& getIsbn() const;
    int getTotalCopies() const;
    int getAvailableCopies() const;
    int getBorrowCount() const;

    void setTitle(const string& title);
    void setAuthor(const string& author);
    void setGenre(const string& genre);
    void setIsbn(const string& isbn);
    void setTotalCopies(int totalCopies);

    bool isAvailable() const;
    bool borrowCopy();
    void returnCopy();

    string serialize() const;
    static Book deserialize(const string& line);
};

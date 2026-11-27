#ifndef BOOK_H
#define BOOK_H

#include <string>
using namespace std;

class Book
{
private:
    string id;
    string title;
    string author;
    string category;
    int year;
    bool available;

public:
    Book();
    Book(string id, string title, string author,
         string category, int year, bool available);

    string getId() const;
    string getTitle() const;
    string getAuthor() const;
    string getCategory() const;
    int getYear() const;
    bool isAvailable() const;

    void setAvailable(bool status);
    void display() const;
};

#endif
#include "book.h"
#include <iostream>
#include <iomanip>
using namespace std;

Book::Book()
{
    year = 0;
    available = true;
}

Book::Book(string id, string title, string author,
           string category, int year, bool available)
{
    this->id = id;
    this->title = title;
    this->author = author;
    this->category = category;
    this->year = year;
    this->available = available;
}

string Book::getId() const { return id; }
string Book::getTitle() const { return title; }
string Book::getAuthor() const { return author; }
string Book::getCategory() const { return category; }
int Book::getYear() const { return year; }

bool Book::isAvailable() const
{
    return available;
}

void Book::setAvailable(bool status)
{
    available = status;
}

void Book::display() const
{
    cout << left << setw(8) << id
         << setw(32) << title
         << setw(24) << author
         << setw(15) << category
         << setw(8) << year
         << (available ? "Available" : "Borrowed")
         << endl;
}
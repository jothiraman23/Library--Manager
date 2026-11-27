#ifndef LIBRARYMANAGER_H
#define LIBRARYMANAGER_H

#include "book.h"
#include "member.h"
#include "loan.h"

#include <vector>
#include <string>
using namespace std;

class LibraryManager
{
private:
    vector<Book> books;
    vector<Member> members;
    vector<Loan> loans;

    int findBookIndex(string id) const;
    int findMemberIndex(string id) const;

public:
LibraryManager();

void loadData();
void saveData() const;
    void addBook();
    void addMember();

    void displayBooks() const;
    void searchBook() const;
    void checkAvailability() const;

    void issueBook();
    void returnBook();
    void displayLoans() const;
};

#endif
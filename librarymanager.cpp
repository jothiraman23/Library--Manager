
#include "librarymanager.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <cctype>

using namespace std;

// ==========================================
// CONSTRUCTOR
// ==========================================

LibraryManager::LibraryManager()
{
    loadData();
}

// ==========================================
// FIND BOOK BY ID
// ==========================================

int LibraryManager::findBookIndex(string id) const
{
    for (size_t i = 0; i < books.size(); i++)
    {
        if (books[i].getId() == id)
            return static_cast<int>(i);
    }

    return -1;
}

// ==========================================
// FIND MEMBER BY ID
// ==========================================

int LibraryManager::findMemberIndex(string id) const
{
    for (size_t i = 0; i < members.size(); i++)
    {
        if (members[i].getId() == id)
            return static_cast<int>(i);
    }

    return -1;
}

// ==========================================
// LOAD DATA FROM CSV FILES
// ==========================================

void LibraryManager::loadData()
{
    string line;

    // LOAD BOOKS
    ifstream bookFile("data/books.csv");

    if (bookFile.is_open())
    {
        getline(bookFile, line); // Skip header

        while (getline(bookFile, line))
        {
            stringstream ss(line);

            string id, title, author, category;
            string yearText, availableText;

            if (!getline(ss, id, ',') ||
                !getline(ss, title, ',') ||
                !getline(ss, author, ',') ||
                !getline(ss, category, ',') ||
                !getline(ss, yearText, ',') ||
                !getline(ss, availableText))
            {
                continue;
            }

            try
            {
                int year = stoi(yearText);

                if (id.empty() || year <= 0 || year > 2100)
                    continue;

                bool available = (availableText == "1");

                if (findBookIndex(id) == -1)
                {
                    books.emplace_back(
                        id, title, author, category,
                        year, available
                    );
                }
            }
            catch (...)
            {
                cout << "Invalid book record skipped.\n";
            }
        }

        bookFile.close();
    }
    else
    {
        cout << "Warning: books.csv could not be opened.\n";
    }

    // LOAD MEMBERS
    ifstream memberFile("data/members.csv");

    if (memberFile.is_open())
    {
        getline(memberFile, line); // Skip header

        while (getline(memberFile, line))
        {
            stringstream ss(line);

            string id, name, email;

            if (!getline(ss, id, ',') ||
                !getline(ss, name, ',') ||
                !getline(ss, email))
            {
                continue;
            }

            if (!id.empty() &&
                !name.empty() &&
                !email.empty() &&
                findMemberIndex(id) == -1)
            {
                members.emplace_back(id, name, email);
            }
        }

        memberFile.close();
    }
    else
    {
        cout << "Warning: members.csv could not be opened.\n";
    }

    // LOAD LOANS
    ifstream loanFile("data/loans.csv");

    if (loanFile.is_open())
    {
        getline(loanFile, line); // Skip header

        while (getline(loanFile, line))
        {
            stringstream ss(line);

            string bookId, memberId;
            string issueDate, dueDate, returnedText;

            if (!getline(ss, bookId, ',') ||
                !getline(ss, memberId, ',') ||
                !getline(ss, issueDate, ',') ||
                !getline(ss, dueDate, ',') ||
                !getline(ss, returnedText))
            {
                continue;
            }

            if (findBookIndex(bookId) == -1 ||
                findMemberIndex(memberId) == -1)
            {
                cout << "Invalid loan record skipped.\n";
                continue;
            }

            bool returned = (returnedText == "1");

            loans.emplace_back(
                bookId, memberId,
                issueDate, dueDate, returned
            );

            // Ensure active loans mark books as borrowed
            if (!returned)
            {
                int index = findBookIndex(bookId);

                if (index != -1)
                    books[index].setAvailable(false);
            }
        }

        loanFile.close();
    }
    else
    {
        cout << "Warning: loans.csv could not be opened.\n";
    }

    cout << "Library records loaded successfully!\n";
}

// ==========================================
// SAVE DATA TO CSV FILES
// ==========================================

void LibraryManager::saveData() const
{
    // SAVE BOOKS
    ofstream bookFile("data/books.csv");

    if (!bookFile)
    {
        cout << "Error: Could not save books.csv!\n";
        return;
    }

    bookFile << "id,title,author,category,year,available\n";

    for (const Book& book : books)
    {
        bookFile << book.getId() << ","
                 << book.getTitle() << ","
                 << book.getAuthor() << ","
                 << book.getCategory() << ","
                 << book.getYear() << ","
                 << (book.isAvailable() ? 1 : 0)
                 << "\n";
    }

    bookFile.close();

    // SAVE MEMBERS
    ofstream memberFile("data/members.csv");

    if (!memberFile)
    {
        cout << "Error: Could not save members.csv!\n";
        return;
    }

    memberFile << "id,name,email\n";

    for (const Member& member : members)
    {
        memberFile << member.getId() << ","
                   << member.getName() << ","
                   << member.getEmail() << "\n";
    }

    memberFile.close();

    // SAVE LOANS
    ofstream loanFile("data/loans.csv");

    if (!loanFile)
    {
        cout << "Error: Could not save loans.csv!\n";
        return;
    }

    loanFile << "book_id,member_id,issue_date,due_date,returned\n";

    for (const Loan& loan : loans)
    {
        loanFile << loan.getBookId() << ","
                 << loan.getMemberId() << ","
                 << loan.getIssueDate() << ","
                 << loan.getDueDate() << ","
                 << (loan.isReturned() ? 1 : 0)
                 << "\n";
    }

    loanFile.close();

    cout << "Library records saved successfully!\n";
}

// ==========================================
// ADD NEW BOOK
// ==========================================

void LibraryManager::addBook()
{
    string id, title, author, category;
    int year;

    cout << "\n--- ADD NEW BOOK ---\n";

    cout << "Book ID: ";
    getline(cin, id);

    if (id.empty() || findBookIndex(id) != -1)
    {
        cout << "Invalid or duplicate book ID!\n";
        return;
    }

    cout << "Title: ";
    getline(cin, title);

    cout << "Author: ";
    getline(cin, author);

    cout << "Category: ";
    getline(cin, category);

    cout << "Publication year: ";

    if (!(cin >> year) || year <= 0 || year > 2100)
    {
        cout << "Invalid publication year!\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (title.empty() || author.empty() || category.empty())
    {
        cout << "Book details cannot be empty!\n";
        return;
    }

    books.emplace_back(id, title, author, category, year, true);

    saveData();

    cout << "Book added successfully!\n";
}

// ==========================================
// REGISTER NEW MEMBER
// ==========================================

void LibraryManager::addMember()
{
    string id, name, email;

    cout << "\n--- REGISTER MEMBER ---\n";

    cout << "Member ID: ";
    getline(cin, id);

    if (id.empty() || findMemberIndex(id) != -1)
    {
        cout << "Invalid or duplicate member ID!\n";
        return;
    }

    cout << "Member name: ";
    getline(cin, name);

    cout << "Email: ";
    getline(cin, email);

    if (name.empty() || email.empty())
    {
        cout << "Member details cannot be empty!\n";
        return;
    }

    members.emplace_back(id, name, email);

    saveData();

    cout << "Member registered successfully!\n";
}

// ==========================================
// DISPLAY ALL BOOKS
// ==========================================

void LibraryManager::displayBooks() const
{
    cout << "\n--- ALL BOOKS ---\n";

    if (books.empty())
    {
        cout << "No books available.\n";
        return;
    }

    cout << left
         << setw(8) << "ID"
         << setw(32) << "TITLE"
         << setw(24) << "AUTHOR"
         << setw(18) << "CATEGORY"
         << setw(8) << "YEAR"
         << "STATUS\n";

    cout << string(100, '-') << "\n";

    for (const Book& book : books)
    {
        book.display();
    }
}

// ==========================================
// SEARCH BOOK BY ID OR TITLE
// ==========================================

void LibraryManager::searchBook() const
{
    string query;
    bool found = false;

    cout << "\nEnter book ID or title: ";
    getline(cin, query);

    if (query.find_first_not_of(" \t") == string::npos)
    {
        cout << "Search term cannot be empty.\n";
        return;
    }

    string search = query;

    transform(
        search.begin(), search.end(), search.begin(),
        [](unsigned char c)
        {
            return static_cast<char>(tolower(c));
        }
    );

    for (const Book& book : books)
    {
        string title = book.getTitle();

        transform(
            title.begin(), title.end(), title.begin(),
            [](unsigned char c)
            {
                return static_cast<char>(tolower(c));
            }
        );

        if (book.getId() == query ||
            title.find(search) != string::npos)
        {
            book.display();
            found = true;
        }
    }

    if (!found)
        cout << "Book not found.\n";
}

// ==========================================
// CHECK BOOK AVAILABILITY
// ==========================================

void LibraryManager::checkAvailability() const
{
    string id;

    cout << "\nEnter book ID: ";
    getline(cin, id);

    int index = findBookIndex(id);

    if (index == -1)
    {
        cout << "Book not found.\n";
        return;
    }

    cout << "Book: " << books[index].getTitle() << "\n";

    if (books[index].isAvailable())
        cout << "Status: Available\n";
    else
        cout << "Status: Currently borrowed\n";
}

// ==========================================
// ISSUE BOOK
// ==========================================

void LibraryManager::issueBook()
{
    string bookId, memberId, issueDate, dueDate;

    cout << "\n--- ISSUE BOOK ---\n";

    cout << "Book ID: ";
    getline(cin, bookId);

    cout << "Member ID: ";
    getline(cin, memberId);

    int b = findBookIndex(bookId);
    int m = findMemberIndex(memberId);

    if (b == -1 || m == -1)
    {
        cout << "Book or member not found!\n";
        return;
    }

    if (!books[b].isAvailable())
    {
        cout << "This book is already borrowed!\n";
        return;
    }

    cout << "Issue date (YYYY-MM-DD): ";
    getline(cin, issueDate);

    cout << "Due date (YYYY-MM-DD): ";
    getline(cin, dueDate);

    if (issueDate.empty() || dueDate.empty() ||
        dueDate < issueDate)
    {
        cout << "Invalid dates!\n";
        return;
    }

    loans.emplace_back(
        bookId, memberId,
        issueDate, dueDate, false
    );

    books[b].setAvailable(false);

    saveData();

    cout << "Book issued successfully!\n";
}

// ==========================================
// RETURN BOOK
// ==========================================

void LibraryManager::returnBook()
{
    string bookId;

    cout << "\n--- RETURN BOOK ---\n";

    cout << "Book ID: ";
    getline(cin, bookId);

    int b = findBookIndex(bookId);

    if (b == -1)
    {
        cout << "Book not found!\n";
        return;
    }

    if (books[b].isAvailable())
    {
        cout << "This book is not currently borrowed.\n";
        return;
    }

    for (Loan& loan : loans)
    {
        if (loan.getBookId() == bookId &&
            !loan.isReturned())
        {
            loan.setReturned(true);
            books[b].setAvailable(true);

            saveData();

            cout << "Book returned successfully!\n";
            return;
        }
    }

    cout << "Active loan record not found!\n";
}

// ==========================================
// DISPLAY BORROWING RECORDS
// ==========================================

void LibraryManager::displayLoans() const
{
    cout << "\n--- BORROWING RECORDS ---\n";

    if (loans.empty())
    {
        cout << "No borrowing records available.\n";
        return;
    }

    for (const Loan& loan : loans)
    {
        loan.display();
    }
}

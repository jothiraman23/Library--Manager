#include "loan.h"
#include <iostream>
using namespace std;

Loan::Loan() { returned = false; }

Loan::Loan(string bookId, string memberId,
           string issueDate, string dueDate, bool returned)
{
    this->bookId = bookId;
    this->memberId = memberId;
    this->issueDate = issueDate;
    this->dueDate = dueDate;
    this->returned = returned;
}

string Loan::getBookId() const { return bookId; }
string Loan::getMemberId() const { return memberId; }
string Loan::getIssueDate() const { return issueDate; }
string Loan::getDueDate() const { return dueDate; }

bool Loan::isReturned() const { return returned; }

void Loan::setReturned(bool status)
{
    returned = status;
}

void Loan::display() const
{
    cout << bookId << " | " << memberId
         << " | " << issueDate << " | " << dueDate
         << " | " << (returned ? "Returned" : "Active")
         << endl;
}
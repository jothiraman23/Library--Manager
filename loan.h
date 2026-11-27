#ifndef LOAN_H
#define LOAN_H

#include <string>
using namespace std;

class Loan
{
private:
    string bookId;
    string memberId;
    string issueDate;
    string dueDate;
    bool returned;

public:
    Loan();
    Loan(string bookId, string memberId,
         string issueDate, string dueDate, bool returned);

    string getBookId() const;
    string getMemberId() const;
    string getIssueDate() const;
    string getDueDate() const;
    bool isReturned() const;

    void setReturned(bool status);
    void display() const;
};

#endif
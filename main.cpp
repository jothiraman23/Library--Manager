#include <iostream>
#include <limits>
#include "librarymanager.h"

using namespace std;

int main()
{
    LibraryManager library;
    int choice;

    do
    {
        cout << "\n====================================\n";
        cout << "       LIBRARY MANAGEMENT SYSTEM    \n";
        cout << "====================================\n";

        cout << "1. Add New Book\n";
        cout << "2. Register New Member\n";
        cout << "3. View All Books\n";
        cout << "4. Search Book\n";
        cout << "5. Check Book Availability\n";
        cout << "6. Issue Book\n";
        cout << "7. Return Book\n";
        cout << "8. View Borrowing Records\n";
        cout << "9. Exit\n";

        cout << "====================================\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice))
        {
            cout << "Invalid input! Enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice)
        {
            case 1: library.addBook(); break;
            case 2: library.addMember(); break;
            case 3: library.displayBooks(); break;
            case 4: library.searchBook(); break;
            case 5: library.checkAvailability(); break;
            case 6: library.issueBook(); break;
            case 7: library.returnBook(); break;
            case 8: library.displayLoans(); break;
            case 9: cout << "Thank you for using Library Manager!\n"; break;
            default: cout << "Invalid choice! Select 1 to 9.\n";
        }

    } while (choice != 9);

    return 0;
}
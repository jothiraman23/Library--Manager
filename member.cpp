#include "member.h"
#include <iostream>
using namespace std;

Member::Member() {}

Member::Member(string id, string name, string email)
{
    this->id = id;
    this->name = name;
    this->email = email;
}

string Member::getId() const { return id; }
string Member::getName() const { return name; }
string Member::getEmail() const { return email; }

void Member::display() const
{
    cout << id << " | " << name << " | " << email << endl;
}
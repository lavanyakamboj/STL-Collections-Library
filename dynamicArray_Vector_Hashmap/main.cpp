#include <iostream>
#include <string>
#include "include/HashMap/HashMap.h"

using namespace std;

class StudentWithHash
{
public:
    int roll;
    string name;

    StudentWithHash(int r, string n)
    {
        roll = r;
        name = n;
    }

    size_t hash() const
    {
        cout << "Student::hash() called\n";
        return roll;
    }

    bool operator==(const StudentWithHash &other) const
    {
        return roll == other.roll;
    }
};

ostream& operator<<(ostream& os, const StudentWithHash& s)
{
    os << s.roll << " " << s.name;
    return os;
}

class StudentWithoutHash
{
public:
    int roll;
    char section;

    StudentWithoutHash(int r, char s)
    {
        roll = r;
        section = s;
    }

    bool operator==(const StudentWithoutHash &other) const
    {
        return roll == other.roll;
    }
};

ostream& operator<<(ostream& os, const StudentWithoutHash& s)
{
    os << s.roll << " " << s.section;
    return os;
}
int main()
{
    cout << "=========== WITH hash() ===========\n";

    HashMap<StudentWithHash,string> map1;

    StudentWithHash s1(101,"Lavanya");

    map1.insert(s1,"CSE");

    map1.display();

    cout << "\n=========== WITHOUT hash() ===========\n";

    HashMap<StudentWithoutHash,string> map2;

    StudentWithoutHash s2(201,'A');

    map2.insert(s2,"IT");

    map2.display();

    return 0;
}
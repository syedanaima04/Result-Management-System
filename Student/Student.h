#ifndef STUDENT_H
#define STUDENT_H

#include <string>
using namespace std;

// Stores the basic information of one student.
class Student
{
private:
    int registrationID;
    string name;
    string department;
    int semester;

public:
    Student();
    Student(int id, string studentName, string studentDepartment, int studentSemester);

    int getRegistrationID() const;
    string getName() const;
    string getDepartment() const;
    int getSemester() const;

    void setName(string studentName);
    void setDepartment(string studentDepartment);
    void setSemester(int studentSemester);

    void displayDetails() const;
};

#endif

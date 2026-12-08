
#include "Student.h"
#include <iostream>
using namespace std;

// Default constructor.
Student::Student()
{
    registrationID = 0;
    name = "";
    department = "";
    semester = 1;
}

// Constructor with student information.
Student::Student(int id, string studentName,
    string studentDepartment, int studentSemester)
{
    registrationID = id;
    name = studentName;
    department = studentDepartment;
    semester = studentSemester;
}

// Get registration ID.
int Student::getRegistrationID() const
{
    return registrationID;
}

// Get student name.
string Student::getName() const
{
    return name;
}

// Get department.
string Student::getDepartment() const
{
    return department;
}

// Get semester.
int Student::getSemester() const
{
    return semester;
}

// Change student name.
void Student::setName(string studentName)
{
    name = studentName;
}

// Change student department.
void Student::setDepartment(string studentDepartment)
{
    department = studentDepartment;
}

// Change student semester.
void Student::setSemester(int studentSemester)
{
    semester = studentSemester;
}

// Display student information.
void Student::displayDetails() const
{
    cout << "Registration ID: " << registrationID << endl;
    cout << "Name: " << name << endl;
    cout << "Department: " << department << endl;
    cout << "Semester: " << semester << endl;
}
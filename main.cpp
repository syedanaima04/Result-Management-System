
#include <iostream>
#include <string>
#include "ResultManagementSystem.h"

using namespace std;


// Read an integer from the user.

int readInt(const string& prompt)
{
    int value;

    while (true)
    {
        cout << prompt;

        if (cin >> value)
        {
            cin.ignore(10000, '\n');
            return value;
        }

        cout << "Invalid input. Enter a whole number.\n";

        cin.clear();
        cin.ignore(10000, '\n');
    }
}


// Read a decimal number from the user.

float readFloat(const string& prompt)
{
    float value;

    while (true)
    {
        cout << prompt;

        if (cin >> value)
        {
            cin.ignore(10000, '\n');
            return value;
        }

        cout << "Invalid input. Enter a numeric value.\n";

        cin.clear();
        cin.ignore(10000, '\n');
    }
}


// Read text from the user.

string readText(const string& prompt)
{
    string value;

    while (true)
    {
        cout << prompt;
        getline(cin, value);

        if (!value.empty() && value.find('|') == string::npos)
            return value;

        cout << "Value cannot be empty or contain the | character. Try again.\n";
    }
}


// Display the main menu.

void menu()
{
    cout << "\n===== STUDENT RESULT MANAGEMENT SYSTEM =====\n";

    cout << "1. Add Student\n";
    cout << "2. Search Student\n";
    cout << "3. Delete Student\n";
    cout << "4. Display All Students\n";
    cout << "5. Add Course\n";
    cout << "6. Search Course\n";
    cout << "7. Delete Course\n";
    cout << "8. Display All Courses\n";
    cout << "9. Enroll Student in Course\n";
    cout << "10. Enter / Update Marks\n";
    cout << "11. Student Transcript and GPA\n";
    cout << "12. Class Ranking (Merge Sort)\n";
    cout << "13. Top N Students (Max Heap)\n";
    cout << "14. Student Percentile\n";
    cout << "15. Course Grade Distribution\n";
    cout << "16. Save Data Now\n";
    cout << "0. Save and Exit\n";
}


int main()
{
    // Create the result management system.

    ResultManagementSystem system;


    // Load previously saved records.

    if (!system.loadData())
    {
        cout << "Application stopped to protect your existing data.\n";

        cout << "Check that the data folder contains students.txt, courses.txt and enrollments.txt.\n";

        return 1;
    }


    int choice;

    // Keep showing the menu until the user chooses 0.

    do
    {
        menu();

        choice = readInt("Enter choice: ");


        // 1. Add Student.

        if (choice == 1)
        {
            int id = readInt("Registration ID (positive): ");
            string name = readText("Student name: ");
            string dept = readText("Department: ");
            int sem = readInt("Semester (positive): ");

            Student student(id, name, dept, sem);

            if (system.addStudent(student))
            {
                cout << "Student added.\n";

                if (!system.saveData())
                    cout << "Warning: save failed.\n";
            }
            else
            {
                cout << "Could not add student. Check positive ID/semester and duplicate ID.\n";
            }
        }


        // 2. Search Student.

        else if (choice == 2)
        {
            int id = readInt("Registration ID: ");

            Student* student = system.findStudent(id);

            if (student != NULL)
                student->displayDetails();
            else
                cout << "Student not found.\n";
        }


        // 3. Delete Student.

        else if (choice == 3)
        {
            int id = readInt("Registration ID to delete: ");

            if (system.removeStudent(id))
            {
                cout << "Student and their enrollments deleted.\n";
                system.saveData();
            }
            else
            {
                cout << "Student not found.\n";
            }
        }


        // 4. Display All Students.

        else if (choice == 4)
        {
            system.showAllStudents();
        }


        // 5. Add Course.

        else if (choice == 5)
        {
            int id = readInt("Course ID (positive): ");
            string name = readText("Course name: ");
            int credits = readInt("Credit hours (positive): ");

            Course course(id, name, credits);

            if (system.addCourse(course))
            {
                cout << "Course added.\n";
                system.saveData();
            }
            else
            {
                cout << "Could not add course. Check ID, credits and duplicate ID.\n";
            }
        }


        // 6. Search Course.

        else if (choice == 6)
        {
            int id = readInt("Course ID: ");

            Course* course = system.findCourse(id);

            if (course != NULL)
                course->displayDetails();
            else
                cout << "Course not found.\n";
        }


        // 7. Delete Course.

        else if (choice == 7)
        {
            int id = readInt("Course ID to delete: ");

            if (system.removeCourse(id))
            {
                cout << "Course and its enrollments deleted.\n";
                system.saveData();
            }
            else
            {
                cout << "Course not found.\n";
            }
        }


        // 8. Display All Courses.

        else if (choice == 8)
        {
            system.showAllCourses();
        }


        // 9. Enroll Student in Course.

        else if (choice == 9)
        {
            int studentID = readInt("Student ID: ");
            int courseID = readInt("Course ID: ");

            if (system.enrollStudent(studentID, courseID))
            {
                cout << "Enrollment successful.\n";
                system.saveData();
            }
            else
            {
                cout << "Enrollment failed: check IDs or duplicate enrollment.\n";
            }
        }


        // 10. Enter or Update Marks.

        else if (choice == 10)
        {
            int studentID = readInt("Student ID: ");
            int courseID = readInt("Course ID: ");
            float marks = readFloat("Marks (0-100): ");

            if (system.enterMarks(studentID, courseID, marks))
            {
                cout << "Marks saved.\n";
                system.saveData();
            }
            else
            {
                cout << "Could not enter marks. Check enrollment and marks range.\n";
            }
        }


        // 11. Display Student Transcript and GPA.

        else if (choice == 11)
        {
            int id = readInt("Student ID: ");
            system.showTranscript(id);
        }


        // 12. Display Class Ranking using Merge Sort.

        else if (choice == 12)
        {
            system.showClassRanking();
        }


        // 13. Display Top N Students using Max Heap.

        else if (choice == 13)
        {
            int courseID = readInt("Course ID: ");
            int n = readInt("Top N: ");

            system.showTopStudents(courseID, n);
        }


        // 14. Display Student Percentile.

        else if (choice == 14)
        {
            int id = readInt("Student ID: ");
            system.showPercentile(id);
        }


        // 15. Display Course Grade Distribution.

        else if (choice == 15)
        {
            int courseID = readInt("Course ID: ");
            system.showGradeDistribution(courseID);
        }


        // 16. Save Data.

        else if (choice == 16)
        {
            if (system.saveData())
                cout << "All data saved.\n";
            else
                cout << "Save failed. Ensure the data folder exists.\n";
        }


        // 0. Save Data and Exit.

        else if (choice == 0)
        {
            if (system.saveData())
                cout << "All data saved. Goodbye.\n";
            else
                cout << "Save failed. Ensure the data folder exists.\n";
        }


        // Handle incorrect menu choices.

        else
        {
            cout << "Invalid menu choice.\n";
        }

    } while (choice != 0);

    return 0;
}

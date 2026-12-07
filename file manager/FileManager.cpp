#include "FileManager.h"

#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

using namespace std;

// ----------------------------------------------------
// DATA FOLDER LOCATION
// ----------------------------------------------------

// This is the actual location of your data folder.
// Using an absolute path avoids Visual Studio's
// working-directory confusion.

const string DATA_FOLDER =
"C:/Users/lenovo/Desktop/StudentResultManagement_P25_Corrected on 12 dec_Source/P25_Corrected_Project/data/";

// ----------------------------------------------------
// SAVE ALL DATA
// ----------------------------------------------------

bool FileManager::saveAll(
    AVLTree& students,
    CourseHashTable& courses,
    SparseMatrix& matrix)
{
    // Open all three files for saving.
    // Existing contents will be replaced with the
    // complete current data stored in memory.

    ofstream studentFile(DATA_FOLDER + "students.txt");
    ofstream courseFile(DATA_FOLDER + "courses.txt");
    ofstream enrollmentFile(DATA_FOLDER + "enrollments.txt");

    // Check whether all files opened successfully.

    if (!studentFile.is_open())
    {
        cout << "Error: Cannot open students.txt" << endl;
        return false;
    }

    if (!courseFile.is_open())
    {
        cout << "Error: Cannot open courses.txt" << endl;
        return false;
    }

    if (!enrollmentFile.is_open())
    {
        cout << "Error: Cannot open enrollments.txt" << endl;
        return false;
    }

    // ------------------------------------------------
    // 1. record STUDENTS
    // ------------------------------------------------

    int totalStudents = students.countStudents();

    Student* studentArray = new Student[totalStudents];

    int studentIndex = 0;

    // Copy all students from AVL Tree into an array.

    students.getAllStudents(
        studentArray,
        studentIndex,
        totalStudents
    );

    // Write student information into students.txt.

    for (int i = 0; i < studentIndex; i++)
    {
        studentFile
            << studentArray[i].getRegistrationID() << "|"
            << studentArray[i].getName() << "|"
            << studentArray[i].getDepartment() << "|"
            << studentArray[i].getSemester()
            << endl;
    }

    delete[] studentArray;


    // ------------------------------------------------
    // 2. record COURSES
    // ------------------------------------------------

    int totalCourses = courses.countCourses();

    Course* courseArray = new Course[totalCourses];

    int courseIndex = 0;

    // Copy all courses from Hash Table into an array.

    courses.getAllCourses(
        courseArray,
        courseIndex,
        totalCourses
    );

    // Write course information into courses.txt.

    for (int i = 0; i < courseIndex; i++)
    {
        courseFile
            << courseArray[i].getCourseID() << "|"
            << courseArray[i].getCourseName() << "|"
            << courseArray[i].getCreditHours()
            << endl;
    }

    delete[] courseArray;


    // ------------------------------------------------
    // 3. record ENROLLMENTS AND MARKS
    // ------------------------------------------------

    // Get all students again to access their enrollments.

    Student* studentRows = new Student[totalStudents];

    int rowIndex = 0;

    students.getAllStudents(
        studentRows,
        rowIndex,
        totalStudents
    );

    // Visit every student and get their enrolled courses.

    for (int i = 0; i < rowIndex; i++)
    {
        int studentID = studentRows[i].getRegistrationID();

        EnrollmentNode* current =
            matrix.getStudentEnrollments(studentID);

        // Traverse the student's enrollment list.

        while (current != NULL)
        {
            enrollmentFile
                << current->registrationID << "|"
                << current->courseID << "|"
                << (current->marksEntered ? 1 : 0) << "|"
                << current->marks
                << endl;

            current = current->right;
        }
    }

    delete[] studentRows;


    // ------------------------------------------------
    // 4. CLOSE ALL FILES
    // ------------------------------------------------

    studentFile.close();
    courseFile.close();
    enrollmentFile.close();

    // Check whether any writing operation failed.

    if (studentFile.fail() ||
        courseFile.fail() ||
        enrollmentFile.fail())
    {
        cout << "Error: Some data could not be recorded." << endl;
        return false;
    }

    return true;
}


// ----------------------------------------------------
// LOAD ALL DATA
// ----------------------------------------------------

bool FileManager::loadAll(
    AVLTree& students,
    CourseHashTable& courses,
    SparseMatrix& matrix)
{
    // Open the three existing data files.

    ifstream studentFile(DATA_FOLDER + "students.txt");
    ifstream courseFile(DATA_FOLDER + "courses.txt");
    ifstream enrollmentFile(DATA_FOLDER + "enrollments.txt");

    string line;

    // ------------------------------------------------
    // 1. LOAD STUDENTS
    // ------------------------------------------------

    if (studentFile.is_open())
    {
        while (getline(studentFile, line))
        {
            // Find the positions of separators.

            size_t first = line.find('|');
            size_t second = line.find('|', first + 1);
            size_t third = line.find('|', second + 1);

            // Skip invalid records.

            if (first == string::npos ||
                second == string::npos ||
                third == string::npos)
            {
                continue;
            }

            // Extract student information.

            int id = atoi(line.substr(0, first).c_str());

            string name =
                line.substr(first + 1, second - first - 1);

            string department =
                line.substr(second + 1, third - second - 1);

            int semester =
                atoi(line.substr(third + 1).c_str());

            // Insert valid students into AVL Tree.

            if (id > 0 &&
                semester > 0 &&
                !name.empty() &&
                !department.empty())
            {
                students.insert(
                    Student(id, name, department, semester)
                );
            }
        }
    }

    // ------------------------------------------------
    // 2. LOAD COURSES
    // ------------------------------------------------

    if (courseFile.is_open())
    {
        while (getline(courseFile, line))
        {
            size_t first = line.find('|');
            size_t second = line.find('|', first + 1);

            if (first == string::npos ||
                second == string::npos)
            {
                continue;
            }

            int id = atoi(line.substr(0, first).c_str());

            string name =
                line.substr(first + 1, second - first - 1);

            int credits =
                atoi(line.substr(second + 1).c_str());

            // Insert valid courses into Hash Table.

            if (id > 0 && credits > 0 && !name.empty())
            {
                courses.insert(
                    Course(id, name, credits)
                );
            }
        }
    }

    // ------------------------------------------------
    // 3. LOAD ENROLLMENTS AND MARKS
    // ------------------------------------------------

    if (enrollmentFile.is_open())
    {
        while (getline(enrollmentFile, line))
        {
            size_t first = line.find('|');
            size_t second = line.find('|', first + 1);
            size_t third = line.find('|', second + 1);

            if (first == string::npos ||
                second == string::npos ||
                third == string::npos)
            {
                continue;
            }

            int studentID =
                atoi(line.substr(0, first).c_str());

            int courseID =
                atoi(line.substr(first + 1, second - first - 1).c_str());

            int marksEntered =
                atoi(line.substr(second + 1, third - second - 1).c_str());

            float marks =
                (float)atof(line.substr(third + 1).c_str());

            // Check whether student and course exist.

            if (students.search(studentID) != NULL &&
                courses.search(courseID) != NULL)
            {
                // Create enrollment.

                bool added = matrix.addEnrollment(
                    studentID,
                    courseID
                );

                // Restore marks if they were previously entered.

                if (added && marksEntered == 1)
                {
                    matrix.updateMarks(
                        studentID,
                        courseID,
                        marks
                    );
                }
            }
        }
    }

    // Close all input files.

    studentFile.close();
    courseFile.close();
    enrollmentFile.close();

    // Missing files are allowed on the first run.

    return true;
}
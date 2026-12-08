
#include "FileManager.h"

#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

using namespace std;

// Keep the data folder inside the main project folder.
// Run the application with the project folder as working directory.

const string DATA_FOLDER =
"C:/Users/2501284/Downloads/StudentResultManagement_P25_Corrected on 12 dec_Source/StudentResultManagement_P25_Corrected on 12 dec_Source/P25_Corrected_Project/data/";

// ----------------------------------------------------
// SAVE ALL DATA
// ----------------------------------------------------

bool FileManager::saveAll(
    AVLTree& students,
    CourseHashTable& courses,
    SparseMatrix& matrix)
{
    ofstream studentFile(DATA_FOLDER + "students.txt");
    ofstream courseFile(DATA_FOLDER + "courses.txt");
    ofstream enrollmentFile(DATA_FOLDER + "enrollments.txt");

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

    // 1. SAVE STUDENTS

    int totalStudents = students.countStudents();

    Student* studentArray = new Student[totalStudents];

    int studentIndex = 0;

    students.getAllStudents(
        studentArray,
        studentIndex,
        totalStudents
    );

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


    // 2. SAVE COURSES

    int totalCourses = courses.countCourses();

    Course* courseArray = new Course[totalCourses];

    int courseIndex = 0;

    courses.getAllCourses(
        courseArray,
        courseIndex,
        totalCourses
    );

    for (int i = 0; i < courseIndex; i++)
    {
        courseFile
            << courseArray[i].getCourseID() << "|"
            << courseArray[i].getCourseName() << "|"
            << courseArray[i].getCreditHours()
            << endl;
    }

    delete[] courseArray;


    // 3. SAVE ENROLLMENTS AND MARKS

    Student* studentRows = new Student[totalStudents];

    int rowIndex = 0;

    students.getAllStudents(
        studentRows,
        rowIndex,
        totalStudents
    );

    for (int i = 0; i < rowIndex; i++)
    {
        int studentID = studentRows[i].getRegistrationID();

        EnrollmentNode* current =
            matrix.getStudentEnrollments(studentID);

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


    // 4. CLOSE FILES

    studentFile.close();
    courseFile.close();
    enrollmentFile.close();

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
    // Open all three files before loading any records.

    ifstream studentFile(DATA_FOLDER + "students.txt");
    ifstream courseFile(DATA_FOLDER + "courses.txt");
    ifstream enrollmentFile(DATA_FOLDER + "enrollments.txt");

    // Stop if any data file is missing or cannot be opened.

    if (!studentFile.is_open() ||
        !courseFile.is_open() ||
        !enrollmentFile.is_open())
    {
        cout << "ERROR: Could not open all data files in the 'data' folder." << endl;
        cout << "Run the application with the project folder as its working directory." << endl;

        return false;
    }

    int loadedStudents = 0;
    int loadedCourses = 0;
    int loadedEnrollments = 0;

    string line;

    // 1. LOAD STUDENTS

    while (getline(studentFile, line))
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

        int id = atoi(line.substr(0, first).c_str());

        string name =
            line.substr(first + 1, second - first - 1);

        string department =
            line.substr(second + 1, third - second - 1);

        int semester =
            atoi(line.substr(third + 1).c_str());

        if (id > 0 &&
            semester > 0 &&
            !name.empty() &&
            !department.empty())
        {
            if (students.insert(
                Student(id, name, department, semester)))
            {
                loadedStudents++;
            }
        }
    }


    // 2. LOAD COURSES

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

        if (id > 0 && credits > 0 && !name.empty())
        {
            if (courses.insert(
                Course(id, name, credits)))
            {
                loadedCourses++;
            }
        }
    }


    // 3. LOAD ENROLLMENTS AND MARKS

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

        if (students.search(studentID) != NULL &&
            courses.search(courseID) != NULL)
        {
            bool added = matrix.addEnrollment(
                studentID,
                courseID
            );

            if (added)
            {
                loadedEnrollments++;

                if (marksEntered == 1)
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


    // 4. CLOSE INPUT FILES

    studentFile.close();
    courseFile.close();
    enrollmentFile.close();


    // Check for file reading errors.

    if (studentFile.bad() ||
        courseFile.bad() ||
        enrollmentFile.bad())
    {
        cout << "ERROR: A problem occurred while reading the data files." << endl;
        return false;
    }


    // Display loaded record counts.

    cout << "Loaded students: " << loadedStudents << endl;
    cout << "Loaded courses: " << loadedCourses << endl;
    cout << "Loaded enrollments: " << loadedEnrollments << endl;

    return true;
}

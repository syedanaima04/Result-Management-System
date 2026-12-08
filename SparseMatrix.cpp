
#include "SparseMatrix.h"
#include <iostream>
using namespace std;

// Constructor: Start with empty student and course lists.
SparseMatrix::SparseMatrix()
{
    studentHead = NULL;
    courseHead = NULL;
}

// Destructor: Delete all enrollment nodes and headers.
SparseMatrix::~SparseMatrix()
{
    StudentHeader* student = studentHead;

    // Delete enrollments through student rows.
    while (student != NULL)
    {
        EnrollmentNode* node = student->first;

        while (node != NULL)
        {
            EnrollmentNode* temp = node;
            node = node->right;
            delete temp;
        }

        StudentHeader* tempStudent = student;
        student = student->next;
        delete tempStudent;
    }

    // Delete course headers.
    CourseHeader* course = courseHead;

    while (course != NULL)
    {
        CourseHeader* tempCourse = course;
        course = course->next;
        delete tempCourse;
    }
}

// Find a student's header using registration ID.
StudentHeader* SparseMatrix::getStudentHeader(int id)
{
    StudentHeader* current = studentHead;

    while (current != NULL)
    {
        if (current->registrationID == id)
            return current;

        current = current->next;
    }

    return NULL;
}

// Find a course's header using course ID.
CourseHeader* SparseMatrix::getCourseHeader(int id)
{
    CourseHeader* current = courseHead;

    while (current != NULL)
    {
        if (current->courseID == id)
            return current;

        current = current->next;
    }

    return NULL;
}

// Create a student header if it does not already exist.
void SparseMatrix::createStudentHeader(int id)
{
    if (getStudentHeader(id) != NULL)
        return;

    StudentHeader* newHeader = new StudentHeader(id);
    newHeader->next = studentHead;
    studentHead = newHeader;
}

// Create a course header if it does not already exist.
void SparseMatrix::createCourseHeader(int id)
{
    if (getCourseHeader(id) != NULL)
        return;

    CourseHeader* newHeader = new CourseHeader(id);
    newHeader->next = courseHead;
    courseHead = newHeader;
}

// Find an enrollment using student ID and course ID.
EnrollmentNode* SparseMatrix::findEnrollment(int studentID, int courseID)
{
    StudentHeader* row = getStudentHeader(studentID);

    if (row == NULL)
        return NULL;

    EnrollmentNode* current = row->first;

    while (current != NULL)
    {
        if (current->courseID == courseID)
            return current;

        current = current->right;
    }

    return NULL;
}

// Add a student to a course.
bool SparseMatrix::addEnrollment(int studentID, int courseID)
{
    // Do not allow duplicate enrollments.
    if (findEnrollment(studentID, courseID) != NULL)
        return false;

    createStudentHeader(studentID);
    createCourseHeader(courseID);

    EnrollmentNode* newNode = new EnrollmentNode(studentID, courseID, 0);

    // Connect the node in the student's row.
    StudentHeader* row = getStudentHeader(studentID);
    newNode->right = row->first;
    row->first = newNode;

    // Connect the same node in the course's column.
    CourseHeader* column = getCourseHeader(courseID);
    newNode->down = column->first;
    column->first = newNode;

    return true;
}

// Update marks and calculate the grade.
bool SparseMatrix::updateMarks(int studentID, int courseID, float marks)
{
    if (marks < 0 || marks > 100)
        return false;

    EnrollmentNode* node = findEnrollment(studentID, courseID);

    if (node == NULL)
        return false;

    node->marks = marks;
    node->marksEntered = true;

    // Assign a grade according to the marks.
    if (marks >= 85) node->grade = "A";
    else if (marks >= 80) node->grade = "A-";
    else if (marks >= 75) node->grade = "B+";
    else if (marks >= 70) node->grade = "B";
    else if (marks >= 65) node->grade = "B-";
    else if (marks >= 60) node->grade = "C";
    else if (marks >= 50) node->grade = "D";
    else node->grade = "F";

    return true;
}

// Remove all enrollments of a student.
bool SparseMatrix::removeStudentEnrollments(int studentID)
{
    StudentHeader* row = studentHead;
    StudentHeader* previousRow = NULL;

    // Find the student's header.
    while (row != NULL && row->registrationID != studentID)
    {
        previousRow = row;
        row = row->next;
    }

    if (row == NULL)
        return false;

    EnrollmentNode* current = row->first;

    // Remove the student's enrollments.
    while (current != NULL)
    {
        EnrollmentNode* nextNode = current->right;

        CourseHeader* column = getCourseHeader(current->courseID);

        if (column != NULL)
        {
            EnrollmentNode* cell = column->first;
            EnrollmentNode* previousCell = NULL;

            // Find the same node in the course column.
            while (cell != NULL && cell != current)
            {
                previousCell = cell;
                cell = cell->down;
            }

            // Unlink the node from the column.
            if (cell != NULL)
            {
                if (previousCell == NULL)
                    column->first = cell->down;
                else
                    previousCell->down = cell->down;
            }
        }

        delete current;
        current = nextNode;
    }

    // Remove the student's header.
    if (previousRow == NULL)
        studentHead = row->next;
    else
        previousRow->next = row->next;

    delete row;

    return true;
}

// Remove all enrollments of a course.
bool SparseMatrix::removeCourseEnrollments(int courseID)
{
    CourseHeader* column = courseHead;
    CourseHeader* previousColumn = NULL;

    // Find the course's header.
    while (column != NULL && column->courseID != courseID)
    {
        previousColumn = column;
        column = column->next;
    }

    if (column == NULL)
        return false;

    EnrollmentNode* current = column->first;

    // Remove the course's enrollments.
    while (current != NULL)
    {
        EnrollmentNode* nextNode = current->down;

        StudentHeader* row = getStudentHeader(current->registrationID);

        if (row != NULL)
        {
            EnrollmentNode* cell = row->first;
            EnrollmentNode* previousCell = NULL;

            // Find the same node in the student's row.
            while (cell != NULL && cell != current)
            {
                previousCell = cell;
                cell = cell->right;
            }

            // Unlink the node from the row.
            if (cell != NULL)
            {
                if (previousCell == NULL)
                    row->first = cell->right;
                else
                    previousCell->right = cell->right;
            }
        }

        delete current;
        current = nextNode;
    }

    // Remove the course's header.
    if (previousColumn == NULL)
        courseHead = column->next;
    else
        previousColumn->next = column->next;

    delete column;

    return true;
}

// Get the first enrollment of a student.
EnrollmentNode* SparseMatrix::getStudentEnrollments(int studentID)
{
    StudentHeader* row = getStudentHeader(studentID);

    if (row == NULL)
        return NULL;

    return row->first;
}

// Get the first enrollment of a course.
EnrollmentNode* SparseMatrix::getCourseEnrollments(int courseID)
{
    CourseHeader* column = getCourseHeader(courseID);

    if (column == NULL)
        return NULL;

    return column->first;
}

// Display all courses of a student.
void SparseMatrix::displayStudentEnrollments(int studentID)
{
    EnrollmentNode* current = getStudentEnrollments(studentID);

    if (current == NULL)
    {
        cout << "This student has no course enrollments.\n";
        return;
    }

    cout << "Course ID\tMarks\tGrade\n";

    while (current != NULL)
    {
        cout << current->courseID << "\t\t"
            << current->marks << "\t"
            << current->grade << endl;

        current = current->right;
    }
}

// Display all students enrolled in a course.
void SparseMatrix::displayCourseEnrollments(int courseID)
{
    EnrollmentNode* current = getCourseEnrollments(courseID);

    if (current == NULL)
    {
        cout << "No students are enrolled in this course.\n";
        return;
    }

    cout << "Registration ID\tMarks\tGrade\n";

    while (current != NULL)
    {
        cout << current->registrationID << "\t\t"
            << current->marks << "\t"
            << current->grade << endl;

        current = current->down;
    }
}

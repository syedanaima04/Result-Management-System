
#ifndef SPARSEMATRIX_H
#define SPARSEMATRIX_H

#include "StudentHeader.h"
#include "CourseHeader.h"

class SparseMatrix
{
private:

    // Starting points of student rows and course columns.
    StudentHeader* studentHead;
    CourseHeader* courseHead;

    // Find student and course headers.
    StudentHeader* getStudentHeader(int studentID);
    CourseHeader* getCourseHeader(int courseID);

    // Create new headers.
    void createStudentHeader(int studentID);
    void createCourseHeader(int courseID);

public:

    // Constructor and destructor.
    SparseMatrix();
    ~SparseMatrix();

    // Add a student to a course and update marks.
    bool addEnrollment(int studentID, int courseID);
    bool updateMarks(int studentID, int courseID, float marks);

    // Remove all enrollments of a student or course.
    bool removeStudentEnrollments(int studentID);
    bool removeCourseEnrollments(int courseID);

    // Find and get enrollment records.
    EnrollmentNode* findEnrollment(int studentID, int courseID);
    EnrollmentNode* getStudentEnrollments(int studentID);
    EnrollmentNode* getCourseEnrollments(int courseID);

    // Display enrollment information.
    void displayStudentEnrollments(int studentID);
    void displayCourseEnrollments(int courseID);
};

#endif

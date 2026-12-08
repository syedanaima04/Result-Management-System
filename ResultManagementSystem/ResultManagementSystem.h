#ifndef RESULTMANAGEMENTSYSTEM_H
#define RESULTMANAGEMENTSYSTEM_H
#include "AVL/AVLTree.h"
#include "Course/CourseHashTable.h"
#include "SparseMatrix/SparseMatrix.h"
#include "Heap/MaxHeap.h"
#include "Sorting/MergeSorter.h"
class ResultManagementSystem {
private:
    AVLTree studentTree;
    CourseHashTable courseTable;
    SparseMatrix enrollmentMatrix;
    float marksToGradePoint(float marks);
    float calculateStudentGPA(int registrationID, float& totalMarks, int& courseCount, int& totalCredits);
    int countCourseStudents(int courseID);
public:
    bool loadData(); bool saveData();
    bool addStudent(Student student); bool removeStudent(int registrationID); Student* findStudent(int registrationID); void showAllStudents();
    bool addCourse(Course course); bool removeCourse(int courseID); Course* findCourse(int courseID); void showAllCourses();
    bool enrollStudent(int registrationID, int courseID); bool enterMarks(int registrationID, int courseID, float marks);
    void showTranscript(int registrationID); void showClassRanking(); void showTopStudents(int courseID, int topN);
    void showPercentile(int registrationID); void showGradeDistribution(int courseID);
};
#endif

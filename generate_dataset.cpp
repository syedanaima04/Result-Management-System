#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include "AVL/AVLTree.h"
#include "Course/CourseHashTable.h"
#include "SparseMatrix/SparseMatrix.h"
#include "FileManager.h"
using namespace std;
int main() {
    srand((unsigned int)time(NULL));
    AVLTree students; CourseHashTable courses; SparseMatrix enrollments;
    const int STUDENT_COUNT=1000, COURSE_COUNT=10, COURSES_PER_STUDENT=5;
    for(int c=1;c<=COURSE_COUNT;c++) {
        string name="Course_"; name+=char('0'+(c/10)); name+=char('0'+(c%10));
        courses.insert(Course(1000+c,name,3+(c%2)));
    }
    for(int i=1;i<=STUDENT_COUNT;i++) {
        string name = "Student_" + to_string(i);
        if(!students.insert(Student(250000+i,name,"BSCS",1+(i%8)))) continue;
        for(int k=0;k<COURSES_PER_STUDENT;k++) { int cid=1001+((i+k-1)%COURSE_COUNT); enrollments.addEnrollment(250000+i,cid); float marks=50.0f+(float)(rand()%501)/10.0f; enrollments.updateMarks(250000+i,cid,marks); }
    }
    if(FileManager::saveAll(students,courses,enrollments)) cout<<"Generated and saved 1000 students, 10 courses and 5000 marked enrollments.\n";
    else { cout<<"Could not save dataset. Ensure data/ folder exists.\n"; return 1; }
    return 0;
}


#include "ResultManagementSystem.h"
#include "FileManager.h"
#include <iostream>

using namespace std;

// Load all saved data from files.
bool ResultManagementSystem::loadData()
{
    return FileManager::loadAll(studentTree, courseTable, enrollmentMatrix);
}

// Save all current data into files.
bool ResultManagementSystem::saveData()
{
    return FileManager::saveAll(studentTree, courseTable, enrollmentMatrix);
}

// Add a new student.
bool ResultManagementSystem::addStudent(Student s)
{
    if (s.getRegistrationID() <= 0 ||
        s.getSemester() <= 0 ||
        s.getName().empty() ||
        s.getDepartment().empty())
    {
        return false;
    }

    return studentTree.insert(s);
}

// Delete a student and their enrollments.
bool ResultManagementSystem::removeStudent(int id)
{
    if (!findStudent(id))
        return false;

    enrollmentMatrix.removeStudentEnrollments(id);

    return studentTree.remove(id);
}

// Search for a student.
Student* ResultManagementSystem::findStudent(int id)
{
    return studentTree.search(id);
}

// Display all students.
void ResultManagementSystem::showAllStudents()
{
    studentTree.displayAll();
}

// Add a new course.
bool ResultManagementSystem::addCourse(Course c)
{
    if (c.getCourseID() <= 0 ||
        c.getCreditHours() <= 0 ||
        c.getCourseName().empty())
    {
        return false;
    }

    return courseTable.insert(c);
}

// Delete a course and its enrollments.
bool ResultManagementSystem::removeCourse(int id)
{
    if (!findCourse(id))
        return false;

    enrollmentMatrix.removeCourseEnrollments(id);

    return courseTable.remove(id);
}

// Search for a course.
Course* ResultManagementSystem::findCourse(int id)
{
    return courseTable.search(id);
}

// Display all courses.
void ResultManagementSystem::showAllCourses()
{
    courseTable.displayAll();
}

// Enroll a student in a course.
bool ResultManagementSystem::enrollStudent(int sid, int cid)
{
    // Check whether both student and course exist.
    if (!findStudent(sid) || !findCourse(cid))
        return false;

    return enrollmentMatrix.addEnrollment(sid, cid);
}

// Enter or update student marks.
bool ResultManagementSystem::enterMarks(int sid, int cid, float marks)
{
    // Check student, course, and marks.
    if (!findStudent(sid) || !findCourse(cid) ||
        marks != marks || marks < 0 || marks > 100)
    {
        return false;
    }

    return enrollmentMatrix.updateMarks(sid, cid, marks);
}

// Convert marks into grade points.
float ResultManagementSystem::marksToGradePoint(float m)
{
    if (m >= 85) return 4.0f;
    if (m >= 80) return 3.7f;
    if (m >= 75) return 3.3f;
    if (m >= 70) return 3.0f;
    if (m >= 65) return 2.7f;
    if (m >= 60) return 2.3f;
    if (m >= 55) return 2.0f;
    if (m >= 50) return 1.0f;

    return 0.0f;
}

// Calculate a student's GPA.
float ResultManagementSystem::calculateStudentGPA(
    int id, float& total, int& count, int& creditsTotal)
{
    total = 0;
    count = 0;
    creditsTotal = 0;

    float weighted = 0;

    // Go through all courses of this student.
    EnrollmentNode* e = enrollmentMatrix.getStudentEnrollments(id);

    while (e != NULL)
    {
        Course* c = findCourse(e->courseID);

        // Include only courses with entered marks.
        if (c != NULL && e->marksEntered)
        {
            total += e->marks;
            count++;

            int credits = c->getCreditHours();

            creditsTotal += credits;

            // Multiply grade points by credit hours.
            weighted += marksToGradePoint(e->marks) * credits;
        }

        e = e->right;
    }

    // Calculate weighted GPA.
    if (creditsTotal > 0)
        return weighted / creditsTotal;

    return 0;
}

// Display a student's complete transcript.
void ResultManagementSystem::showTranscript(int id)
{
    Student* s = findStudent(id);

    if (s == NULL)
    {
        cout << "Student not found.\n";
        return;
    }

    s->displayDetails();

    cout << "\nCourse ID | Course | Credits | Marks | Grade\n";

    // Display all courses of the student.
    EnrollmentNode* e = enrollmentMatrix.getStudentEnrollments(id);

    while (e != NULL)
    {
        Course* c = findCourse(e->courseID);

        if (c != NULL)
        {
            cout << e->courseID << " | "
                << c->getCourseName() << " | "
                << c->getCreditHours() << " | ";

            if (e->marksEntered)
            {
                cout << e->marks << " | " << e->grade;
            }
            else
            {
                cout << "Pending | Pending";
            }

            cout << "\n";
        }

        e = e->right;
    }

    // Calculate and display GPA information.
    float total;
    int count, credits;

    float gpa = calculateStudentGPA(id, total, count, credits);

    cout << "Total marks: " << total << "\n";
    cout << "Courses with results: " << count << "\n";
    cout << "Total credit hours: " << credits << "\n";
    cout << "Cumulative GPA (all recorded courses): "
        << gpa << " / 4.00\n";
}

// Display class ranking using Merge Sort.
void ResultManagementSystem::showClassRanking()
{
    int n = studentTree.countStudents();

    if (n == 0)
    {
        cout << "No students available.\n";
        return;
    }

    // Get all students from the BST.
    Student* students = new Student[n];

    int index = 0;

    studentTree.getAllStudents(students, index, n);

    // Create an array for ranking records.
    RankingRecord* records = new RankingRecord[n];

    int used = 0;

    // Calculate average marks and GPA for each student.
    for (int i = 0; i < index; i++)
    {
        float total;
        int courses, credits;

        float gpa = calculateStudentGPA(
            students[i].getRegistrationID(),
            total, courses, credits
        );

        if (courses > 0 && used < n)
        {
            records[used].registrationID =
                students[i].getRegistrationID();

            records[used].studentName =
                students[i].getName();

            records[used].totalMarks = total;

            records[used].averageMarks = total / courses;

            records[used].gpa = gpa;

            used++;
        }
    }

    // Sort students according to average marks.
    MergeSorter::sort(records, used);

    cout << "\nRANK | REGISTRATION ID | NAME | AVERAGE | GPA\n";

    for (int i = 0; i < used; i++)
    {
        cout << i + 1 << " | "
            << records[i].registrationID << " | "
            << records[i].studentName << " | "
            << records[i].averageMarks << " | "
            << records[i].gpa << "\n";
    }

    if (used == 0)
        cout << "No marks have been entered yet.\n";

    // Free dynamically allocated memory.
    delete[] students;
    delete[] records;
}

// Count students with recorded marks in a course.
int ResultManagementSystem::countCourseStudents(int id)
{
    int count = 0;

    EnrollmentNode* e = enrollmentMatrix.getCourseEnrollments(id);

    while (e != NULL)
    {
        if (e->marksEntered && findStudent(e->registrationID))
            count++;

        e = e->down;
    }

    return count;
}

// Display top N students using Max Heap.
void ResultManagementSystem::showTopStudents(int id, int topN)
{
    Course* c = findCourse(id);

    if (c == NULL)
    {
        cout << "Course not found.\n";
        return;
    }

    int n = countCourseStudents(id);

    if (n == 0)
    {
        cout << "No recorded marks for this course.\n";
        return;
    }

    if (topN <= 0)
    {
        cout << "N must be positive.\n";
        return;
    }

    // Do not request more students than available.
    if (topN > n)
        topN = n;

    MaxHeap heap(n);

    // Insert students with recorded marks into the heap.
    EnrollmentNode* e = enrollmentMatrix.getCourseEnrollments(id);

    while (e != NULL)
    {
        Student* s = findStudent(e->registrationID);

        if (s != NULL && e->marksEntered)
        {
            heap.insert(
                HeapEntry(
                    s->getRegistrationID(),
                    s->getName(),
                    e->marks
                )
            );
        }

        e = e->down;
    }

    cout << "Top " << topN << " in "
        << c->getCourseName() << ":\n";

    // Remove the highest marks from the heap.
    for (int i = 0; i < topN; i++)
    {
        HeapEntry entry;

        if (heap.removeMaximum(entry))
        {
            cout << i + 1 << ". "
                << entry.studentName << " ("
                << entry.registrationID << ") - "
                << entry.marks << "\n";
        }
    }
}

// Calculate and display a student's percentile.
void ResultManagementSystem::showPercentile(int id)
{
    if (!findStudent(id))
    {
        cout << "Student not found.\n";
        return;
    }

    float total;
    int courses, credits;

    calculateStudentGPA(id, total, courses, credits);

    if (courses == 0)
    {
        cout << "No recorded marks for this student.\n";
        return;
    }

    float average = total / courses;

    // Get all students from the BST.
    int n = studentTree.countStudents();

    Student* students = new Student[n];

    int index = 0;

    studentTree.getAllStudents(students, index, n);

    int valid = 0;
    int below = 0;

    // Compare the student's average with other students.
    for (int i = 0; i < index; i++)
    {
        float studentTotal;
        int studentCourses, studentCredits;

        calculateStudentGPA(
            students[i].getRegistrationID(),
            studentTotal,
            studentCourses,
            studentCredits
        );

        if (studentCourses > 0)
        {
            valid++;

            if (studentTotal / studentCourses <= average)
                below++;
        }
    }

    // Calculate percentile.
    float percentile = 0;

    if (valid > 0)
        percentile = 100.0f * below / valid;

    cout << "Average marks: " << average << "\n";

    cout << "Percentile (students at or below this average): "
        << percentile << "%\n";

    delete[] students;
}

// Display grade distribution of a course.
void ResultManagementSystem::showGradeDistribution(int id)
{
    if (!findCourse(id))
    {
        cout << "Course not found.\n";
        return;
    }

    // Store the count of each grade.
    int counts[8] = { 0 };

    const char* labels[8] =
    {
        "A", "A-", "B+", "B", "B-", "C", "D", "F"
    };

    // Go through all students enrolled in this course.
    EnrollmentNode* e = enrollmentMatrix.getCourseEnrollments(id);

    while (e != NULL)
    {
        if (e->marksEntered && findStudent(e->registrationID))
        {
            // Find the student's grade and increase its count.
            for (int i = 0; i < 8; i++)
            {
                if (e->grade == labels[i])
                    counts[i]++;
            }
        }

        e = e->down;
    }

    // Display the final grade distribution.
    cout << "Grade distribution for course " << id << ":\n";

    for (int i = 0; i < 8; i++)
    {
        cout << labels[i] << ": " << counts[i] << "\n";
    }
}

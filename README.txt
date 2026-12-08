STUDENT RESULT MANAGEMENT SYSTEM (C++17)
========================================

PROJECT STRUCTURE
-----------------
ResultManagementSystem.h / .cpp   Main application logic
main.cpp                         Menu-driven application
FileManager.h / .cpp             Permanent text-file storage
AVL/                             AVL tree for student records
Course/                          Separate-chaining hash table for courses
SparseMatrix/                    Orthogonal linked sparse matrix for enrollments
Heap/                            Max heap for Top-N course results
Sorting/                         Merge sort for class ranking
generate_dataset.cpp             Creates the required 1,000-student sample dataset
data/                            Persistent data files

REQUIREMENTS
------------
- C++17 compiler (g++ recommended)
- Run commands from the StudentResultManagement_Final project root.
- Keep the data/ folder beside the executable. The program does not create folders.

BUILD THE MAIN APPLICATION (Linux / macOS / MinGW g++)
------------------------------------------------------
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp ResultManagementSystem.cpp FileManager.cpp Student/Student.cpp Course/Course.cpp Course/CourseHashTable.cpp AVL/AVLTree.cpp SparseMatrix/SparseMatrix.cpp Heap/MaxHeap.cpp Sorting/MergeSorter.cpp -o result_system

Run:
./result_system

On Windows PowerShell:
.\result_system.exe

GENERATE A FRESH 1,000-STUDENT DATASET
-------------------------------------
Build the generator separately (do not include main.cpp):
g++ -std=c++17 -Wall -Wextra -pedantic generate_dataset.cpp FileManager.cpp Student/Student.cpp Course/Course.cpp Course/CourseHashTable.cpp AVL/AVLTree.cpp SparseMatrix/SparseMatrix.cpp -o generate_dataset

Run:
./generate_dataset

The generator creates 1,000 students, 10 courses and 5,000 marked enrollments, then writes:
- data/students.txt
- data/courses.txt
- data/enrollments.txt

WARNING: Running the generator overwrites the existing three data files with a fresh sample dataset.

FILE FORMAT
-----------
students.txt: registrationID|name|department|semester
courses.txt: courseID|courseName|creditHours
enrollments.txt: registrationID|courseID|marksEntered(0/1)|marks

Names and departments containing the pipe character (|) are not accepted by the menu.
The application loads these files on startup and saves after every successful change and on exit.

FEATURES
--------
1. Student add/search/delete/display (AVL tree)
2. Course add/search/delete/display (hash table with separate chaining)
3. Student-course enrollment and marks (orthogonal sparse matrix)
4. Transcript and credit-hour weighted cumulative GPA across all recorded courses
5. Class ranking (merge sort)
6. Top-N students in a course (max heap)
7. Student percentile
8. Course grade distribution
9. Persistent file handling and sample dataset generator

GPA NOTE
--------
The current data model stores one semester value on each student and does not store a
separate semester/year for every enrollment. Therefore the displayed figure is the
credit-hour weighted cumulative GPA across all recorded course results, not a historical
semester-by-semester CGPA transcript. True semester-wise CGPA history would require adding
term/semester information to each enrollment record.

DATA STRUCTURES / COMPLEXITIES (EXPECTED)
-----------------------------------------
AVL student search/insert/delete: O(log n) average and worst-case due to balancing.
Course hash operations: O(1) average, O(n) worst case under collisions.
Sparse matrix enrollment lookup: O(number of that student's enrolled courses) in this implementation.
Max heap insert/remove maximum: O(log n); build by repeated insertion: O(n log n).
Merge sort ranking: O(n log n) time and O(n) auxiliary memory.
File load/save: O(number of students + courses + enrollments), excluding lookup costs.

NOTES
-----
- The project uses raw dynamic arrays and linked nodes; no STL containers or STL sorting
  algorithms are used.
- Keep all .cpp/.h files in their original relative folders.
- The executable should be launched with the project root as its current working directory,
  because data file paths are relative (data/...).

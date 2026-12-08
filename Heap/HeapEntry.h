#ifndef HEAPENTRY_H
#define HEAPENTRY_H

#include <string>
using namespace std;

// One student's result stored in the max heap.
class HeapEntry
{
public:
    int registrationID;
    string studentName;
    float marks;

    HeapEntry()
    {
        registrationID = 0;
        studentName = "";
        marks = 0;
    }

    HeapEntry(int id, string name, float studentMarks)
    {
        registrationID = id;
        studentName = name;
        marks = studentMarks;
    }
};

#endif

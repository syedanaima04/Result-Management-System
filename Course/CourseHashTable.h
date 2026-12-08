#pragma once
#ifndef COURSEHASHTABLE_H
#define COURSEHASHTABLE_H
#include "HashNode.h"
class CourseHashTable
{
private:
    static const int TABLE_SIZE = 101;
    HashNode* table[TABLE_SIZE];
    int hashFunction(int courseID) const;
public:
    CourseHashTable();
    ~CourseHashTable();
    bool insert(Course course);
    bool remove(int courseID);
    Course* search(int courseID);
    void displayAll();
    int countCourses() const;
    void getAllCourses(Course courses[], int& index, int capacity) const;
};
#endif

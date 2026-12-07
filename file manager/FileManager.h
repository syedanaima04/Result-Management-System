#ifndef FILEMANAGER_H
#define FILEMANAGER_H
#include "AVL/AVLTree.h"
#include "Course/CourseHashTable.h"
#include "SparseMatrix/SparseMatrix.h"
class FileManager {
public:
    static bool saveAll(AVLTree& students, CourseHashTable& courses, SparseMatrix& enrollments);
    static bool loadAll(AVLTree& students, CourseHashTable& courses, SparseMatrix& enrollments);
};
#endif
#pragma once

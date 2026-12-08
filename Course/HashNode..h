#pragma once
#ifndef HASHNODE_H
#define HASHNODE_H

#include "Course.h"

// A node in a hash table's linked-list chain.
class HashNode
{
public:
    Course data;
    HashNode* next;

    HashNode(Course course)
    {
        data = course;
        next = NULL;
    }
};

#endif

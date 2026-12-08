#ifndef MAXHEAP_H
#define MAXHEAP_H

#include "HeapEntry.h"

class MaxHeap
{
private:
    HeapEntry* heapArray;
    int capacity;
    int heapSize;

    void heapifyUp(int index);
    void heapifyDown(int index);
    void swapEntries(int first, int second);

public:
    MaxHeap(int maxSize);
    ~MaxHeap();

    bool insert(HeapEntry entry);
    bool removeMaximum(HeapEntry& result);
    bool isEmpty() const;
    int size() const;
};

#endif

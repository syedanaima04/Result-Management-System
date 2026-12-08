#include "MaxHeap.h"

MaxHeap::MaxHeap(int maxSize)
{
    capacity = (maxSize > 0) ? maxSize : 1;
    heapSize = 0;
    heapArray = new HeapEntry[capacity];
}

MaxHeap::~MaxHeap()
{
    delete[] heapArray;
}

void MaxHeap::swapEntries(int first, int second)
{
    HeapEntry temp = heapArray[first];
    heapArray[first] = heapArray[second];
    heapArray[second] = temp;
}

void MaxHeap::heapifyUp(int index)
{
    while (index > 0)
    {
        int parent = (index - 1) / 2;

        if (heapArray[parent].marks >= heapArray[index].marks)
            break;

        swapEntries(parent, index);
        index = parent;
    }
}

void MaxHeap::heapifyDown(int index)
{
    while (true)
    {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int largest = index;

        if (left < heapSize && heapArray[left].marks > heapArray[largest].marks)
            largest = left;

        if (right < heapSize && heapArray[right].marks > heapArray[largest].marks)
            largest = right;

        if (largest == index)
            break;

        swapEntries(index, largest);
        index = largest;
    }
}

bool MaxHeap::insert(HeapEntry entry)
{
    if (heapSize == capacity)
        return false;

    heapArray[heapSize] = entry;
    heapifyUp(heapSize);
    heapSize++;
    return true;
}

bool MaxHeap::removeMaximum(HeapEntry& result)
{
    if (heapSize == 0)
        return false;

    result = heapArray[0];
    heapArray[0] = heapArray[heapSize - 1];
    heapSize--;

    if (heapSize > 0)
        heapifyDown(0);

    return true;
}

bool MaxHeap::isEmpty() const { return heapSize == 0; }
int MaxHeap::size() const { return heapSize; }

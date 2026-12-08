
#include "MergeSorter.h"

// Merge two sorted parts into one sorted part.
void MergeSorter::merge(RankingRecord records[], int left, int middle, int right)
{
    int leftSize = middle - left + 1;
    int rightSize = right - middle;

    // Create temporary arrays.
    RankingRecord* leftArray = new RankingRecord[leftSize];
    RankingRecord* rightArray = new RankingRecord[rightSize];

    // Copy data into temporary arrays.
    for (int i = 0; i < leftSize; i++)
        leftArray[i] = records[left + i];

    for (int j = 0; j < rightSize; j++)
        rightArray[j] = records[middle + 1 + j];

    int i = 0;
    int j = 0;
    int k = left;

    // Compare records and place them in sorted order.
    // Higher marks come first.
    // If marks are equal, smaller registration ID comes first.
    while (i < leftSize && j < rightSize)
    {
        if (leftArray[i].averageMarks > rightArray[j].averageMarks)
        {
            records[k] = leftArray[i];
            i++;
        }
        else if (leftArray[i].averageMarks == rightArray[j].averageMarks &&
            leftArray[i].registrationID < rightArray[j].registrationID)
        {
            records[k] = leftArray[i];
            i++;
        }
        else
        {
            records[k] = rightArray[j];
            j++;
        }

        k++;
    }

    // Copy remaining records from the left array.
    while (i < leftSize)
    {
        records[k] = leftArray[i];
        i++;
        k++;
    }

    // Copy remaining records from the right array.
    while (j < rightSize)
    {
        records[k] = rightArray[j];
        j++;
        k++;
    }

    // Free temporary memory.
    delete[] leftArray;
    delete[] rightArray;
}

// Divide the array into smaller parts and sort them.
void MergeSorter::mergeSort(RankingRecord records[], int left, int right)
{
    // Stop when only one element is left.
    if (left >= right)
        return;

    // Find the middle position.
    int middle = left + (right - left) / 2;

    // Sort the left and right parts.
    mergeSort(records, left, middle);
    mergeSort(records, middle + 1, right);

    // Merge both sorted parts.
    merge(records, left, middle, right);
}

// Main sorting function.
void MergeSorter::sort(RankingRecord records[], int count)
{
    if (count > 1)
        mergeSort(records, 0, count - 1);
}

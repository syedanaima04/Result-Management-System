#ifndef MERGESORTER_H
#define MERGESORTER_H

#include "RankingRecord.h"

class MergeSorter
{
private:
    static void merge(RankingRecord records[], int left, int middle, int right);
    static void mergeSort(RankingRecord records[], int left, int right);

public:
    static void sort(RankingRecord records[], int count);
};

#endif

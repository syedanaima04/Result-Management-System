#ifndef RANKINGRECORD_H
#define RANKINGRECORD_H

#include <string>
using namespace std;

// Temporary record used while creating the class ranking.
class RankingRecord
{
public:
    int registrationID;
    string studentName;
    float totalMarks;
    float averageMarks;
    float gpa;

    RankingRecord()
    {
        registrationID = 0;
        studentName = "";
        totalMarks = 0;
        averageMarks = 0;
        gpa = 0;
    }
};

#endif
#pragma once

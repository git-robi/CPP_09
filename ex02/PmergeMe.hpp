#pragma once

#define BEFORE 1
#define AFTER 2

#include <vector>
#include <deque>
#include <iostream>
#include <sys/time.h>

class PmergeMe
{
    public:

        PmergeMe();
        PmergeMe(PmergeMe const &other);
        PmergeMe& operator=(PmergeMe const &other);
        ~PmergeMe();

        void parseInput(int argc, char **argv);
        void printSequence(std::vector<int> sequenceVec, int stage);
        void sortVec();

        std::vector<int> getSequenceVec();
        struct timeval getStartTime();
        void setTime(struct timeval *type);
        

    private:

        std::vector<int> sequenceVec;
        std::deque<int> sequenceDeq;
        struct timeval startTime;
        struct timeval endTimeVec;
        struct timeval endTimeDeq;

};
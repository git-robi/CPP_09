#include "PmergeMe.hpp"
#include <cstdlib>
#include <climits>
#include <vector>

// Constructor
PmergeMe::PmergeMe()
{
}

// Destructor
PmergeMe::~PmergeMe()
{
}

// Copy constructor
PmergeMe::PmergeMe(PmergeMe const &other)
{
    *this = other;
}

// Assignment operator
PmergeMe& PmergeMe::operator=(PmergeMe const &other)
{
    if (this != &other)
    {
        this->sequenceVec = other.sequenceVec;
        this->sequenceDeq = other.sequenceDeq;
    }
    return *this;
}

std::vector<int> PmergeMe::getSequenceVec()
{
    return sequenceVec;
}


void PmergeMe::setTime(struct timeval *type)
{
    gettimeofday(type, NULL);
}


void PmergeMe::printTime(std::string container)
{
        double timeDiff;
        
        if (container == "std::vector")
        timeDiff = (endTimeVec.tv_sec - startTimeVec.tv_sec) * 1000000.0 + (endTimeVec.tv_usec - startTimeVec.tv_usec);
        else
        timeDiff = (endTimeDeq.tv_sec - startTimeDeq.tv_sec) * 1000000.0 + (endTimeDeq.tv_usec - startTimeDeq.tv_usec);
        std::cout << "Time to process a range of " << sequenceVec.size() 
                  << " elements with " << container << " : " 
                  << std::fixed << std::setprecision(5) << timeDiff / 1000000.0 << " us" << std::endl;
}


void PmergeMe::parseInput(int argc, char **argv, bool isVec)
{

    for (int i = 1; i < argc; i++)
    {
        for (int j = 0; argv[i][j]; j++)
        {
            if (argv[i][j] < '0' || argv[i][j] > '9')
            {
                std::cerr << "Error: invalid argument: not a valid digit => " << argv[i][j] << std::endl;
                exit (EXIT_FAILURE);
            }
        }
        if (std::strtol(argv[i], NULL, 10) > INT_MAX)
        {
            std::cerr << "Error: invalid argument: number bigger than INT_MAX => " << argv[i] << std::endl;
            exit (EXIT_FAILURE);
        }   

        if (isVec)
            sequenceVec.push_back(atoi(argv[i]));
        else
            sequenceDeq.push_back(atoi(argv[i]));
    }
}

void PmergeMe::printSequence(std::vector<int> sequenceVec, int stage)
{
    if (stage == BEFORE)
        std::cout << "Before: ";
    else if (stage == AFTER)
        std::cout << "After: ";
    std::vector<int>::iterator it = sequenceVec.begin();
    for (; it != sequenceVec.end(); ++it)
    {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
}

void PmergeMe::sortVec()
{
    std::vector<std::pair<int, int> > pairs;
    int leftover;
    bool hasLeftover = false;
    std::vector<int> sortedVec;

    for (size_t i = 0; i < sequenceVec.size() -1; i += 2)
        pairs.push_back(std::make_pair(sequenceVec[i], sequenceVec[i+1]));
    if (sequenceVec.size() % 2 != 0)
    {
        leftover = sequenceVec[sequenceVec.size() - 1];
        hasLeftover = true;
    }
//sort the pairs and sort by bigs

    for (std::vector<std::pair<int, int> >::iterator it = pairs.begin(); it != pairs.end(); ++it)
    {
        if (it->first > it->second)
            std::swap(it->first, it->second);
    }

    // Simple bubble sort to sort pairs by their big values (second element)
    for (size_t i = 0; i < pairs.size() - 1; ++i) {
        for (size_t j = i + 1; j < pairs.size(); ++j) {
            if (pairs[i].second > pairs[j].second) {
                std::swap(pairs[i], pairs[j]);
            }
        }
    }

    sortedVec.push_back(pairs[0].first);
    sortedVec.push_back(pairs[0].second);

    // put all the bigs in the sorted vector
    for (size_t i = 1; i < pairs.size(); i++)
        sortedVec.push_back(pairs[i].second);

    //insert the smalls

    int small;
    int big;
    int limit = -1;
    std::vector<int>::iterator pos;

    for(size_t i = 1; i < pairs.size(); i++)
    {
        small = pairs[i].first;
        big = pairs[i].second;

        for(size_t j = 0; j < sortedVec.size(); j++)
        {
            if (sortedVec[j] == big)
            {
                limit = j;
                break;
            }
        }
        pos = std::lower_bound(sortedVec.begin(), sortedVec.begin() + limit, small);

        sortedVec.insert(pos, small);
    }
    
    if (hasLeftover)
    {
        pos = std::lower_bound(sortedVec.begin(), sortedVec.end(), leftover);
        sortedVec.insert(pos, leftover);
    }
 
    sequenceVec.clear();
    sequenceVec = sortedVec;    
    
}

void PmergeMe::sortDeq()
{
    std::vector<std::pair<int, int> > pairs;
    std::deque<int> sortedDeq;
    int leftover;
    bool hasLeftover = false;

    for (size_t i = 0; i < sequenceDeq.size() -1; i += 2)
        pairs.push_back(std::make_pair(sequenceVec[i], sequenceVec[i+1]));
    if (sequenceDeq.size() % 2 != 0)
    {
        leftover = sequenceVec[sequenceVec.size() - 1];
        hasLeftover = true;
    }

    //sort the pairs and sort by bigs

    for (std::vector<std::pair<int, int> >::iterator it = pairs.begin(); it != pairs.end(); ++it)
    {
        if (it->first > it->second)
            std::swap(it->first, it->second);
    }

    // Simple bubble sort to sort pairs by their big values (second element)
    for (size_t i = 0; i < pairs.size() - 1; ++i) {
        for (size_t j = i + 1; j < pairs.size(); ++j) {
            if (pairs[i].second > pairs[j].second) {
                std::swap(pairs[i], pairs[j]);
            }
        }
    }

    sortedDeq.push_back(pairs[0].first);
    sortedDeq.push_back(pairs[0].second);

    // put all the bigs in the sorted vector
    for (size_t i = 1; i < pairs.size(); i++)
        sortedDeq.push_back(pairs[i].second);

            //insert the smalls

    int small;
    int big;
    int limit = -1;
    std::deque<int>::iterator pos;

    for(size_t i = 1; i < pairs.size(); i++)
    {
        small = pairs[i].first;
        big = pairs[i].second;

        for(size_t j = 0; j < sortedDeq.size(); j++)
        {
            if (sortedDeq[j] == big)
            {
                limit = j;
                break;
            }
        }
        pos = std::lower_bound(sortedDeq.begin(), sortedDeq.begin() + limit, small);

        sortedDeq.insert(pos, small);
    }
    
    if (hasLeftover)
    {
        pos = std::lower_bound(sortedDeq.begin(), sortedDeq.end(), leftover);
        sortedDeq.insert(pos, leftover);
    }
 
    sequenceDeq.clear();
    sequenceDeq = sortedDeq;
}
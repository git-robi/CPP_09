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

struct timeval PmergeMe::getStartTime()
{
    return startTime;
}

void PmergeMe::setTime(struct timeval *type)
{
    gettimeofday(type, NULL);
}

void PmergeMe::parseInput(int argc, char **argv)
{
    setTime(&getStartTime());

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

        sequenceVec.push_back(atoi(argv[i]));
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


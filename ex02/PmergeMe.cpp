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

std::vector<int> PmergeMe::generateJacobsthalNumbers(int n)
{
    std::vector<int> jacobsthal;
    if (n <= 0) return jacobsthal;
    
    jacobsthal.push_back(1);
    if (n == 1) return jacobsthal;
    
    jacobsthal.push_back(1);
    if (n == 2) return jacobsthal;
    
    for (int i = 2; i < n; i++)
    {
        int next = jacobsthal[i-1] + 2 * jacobsthal[i-2];
        jacobsthal.push_back(next);
    }
    return jacobsthal;
}

void PmergeMe::sortVec()
{
    if (sequenceVec.size() <= 1) return;
    
    std::vector<std::pair<int, int> > pairs;
    int leftover = -1;
    bool hasLeftover = false;
    
    for (size_t i = 0; i < sequenceVec.size() - 1; i += 2)
        pairs.push_back(std::make_pair(sequenceVec[i], sequenceVec[i+1]));
    
    if (sequenceVec.size() % 2 != 0)
    {
        leftover = sequenceVec[sequenceVec.size() - 1];
        hasLeftover = true;
    }

    for (std::vector<std::pair<int, int> >::iterator it = pairs.begin(); it != pairs.end(); ++it)
    {
        if (it->first > it->second)
            std::swap(it->first, it->second);
    }

    for (size_t i = 0; i < pairs.size() - 1; ++i) {
        for (size_t j = i + 1; j < pairs.size(); ++j) {
            if (pairs[i].second > pairs[j].second) {
                std::swap(pairs[i], pairs[j]);
            }
        }
    }

    std::vector<int> mainChain;
    std::vector<int> pendingElements;
    
    if (!pairs.empty())
    {
        mainChain.push_back(pairs[0].first);
        mainChain.push_back(pairs[0].second);
        
        for (size_t i = 1; i < pairs.size(); i++)
        {
            mainChain.push_back(pairs[i].second);
            pendingElements.push_back(pairs[i].first);
        }
    }

    std::vector<int> jacobsthal = generateJacobsthalNumbers(pendingElements.size() + 2);
    std::vector<bool> inserted(pendingElements.size(), false);
    
    for (size_t j = 2; j < jacobsthal.size() && jacobsthal[j] <= (int)pendingElements.size(); j++)
    {
        int jacobsthalIndex = jacobsthal[j] - 1;
        int prevJacobsthal = (j > 2) ? jacobsthal[j-1] : 1;
        
        for (int k = jacobsthalIndex; k >= prevJacobsthal && k < (int)pendingElements.size(); k--)
        {
            if (!inserted[k])
            {
                int elementToInsert = pendingElements[k];
                int correspondingLarge = pairs[k + 1].second;
                
                std::vector<int>::iterator limitPos = std::find(mainChain.begin(), mainChain.end(), correspondingLarge);
                std::vector<int>::iterator pos = std::lower_bound(mainChain.begin(), limitPos, elementToInsert);
                mainChain.insert(pos, elementToInsert);
                inserted[k] = true;
            }
        }
    }
    
    for (size_t i = 0; i < pendingElements.size(); i++)
    {
        if (!inserted[i])
        {
            int elementToInsert = pendingElements[i];
            int correspondingLarge = pairs[i + 1].second;
            
            std::vector<int>::iterator limitPos = std::find(mainChain.begin(), mainChain.end(), correspondingLarge);
            std::vector<int>::iterator pos = std::lower_bound(mainChain.begin(), limitPos, elementToInsert);
            mainChain.insert(pos, elementToInsert);
        }
    }
    
    if (hasLeftover)
    {
        std::vector<int>::iterator pos = std::lower_bound(mainChain.begin(), mainChain.end(), leftover);
        mainChain.insert(pos, leftover);
    }
 
    sequenceVec = mainChain;
}

void PmergeMe::sortDeq()
{
    if (sequenceDeq.size() <= 1) return;
    
    std::vector<std::pair<int, int> > pairs;
    int leftover = -1;
    bool hasLeftover = false;
    
    for (size_t i = 0; i < sequenceDeq.size() - 1; i += 2)
        pairs.push_back(std::make_pair(sequenceDeq[i], sequenceDeq[i+1]));
    
    if (sequenceDeq.size() % 2 != 0)
    {
        leftover = sequenceDeq[sequenceDeq.size() - 1];
        hasLeftover = true;
    }

    for (std::vector<std::pair<int, int> >::iterator it = pairs.begin(); it != pairs.end(); ++it)
    {
        if (it->first > it->second)
            std::swap(it->first, it->second);
    }

    for (size_t i = 0; i < pairs.size() - 1; ++i) {
        for (size_t j = i + 1; j < pairs.size(); ++j) {
            if (pairs[i].second > pairs[j].second) {
                std::swap(pairs[i], pairs[j]);
            }
        }
    }

    std::deque<int> mainChain;
    std::vector<int> pendingElements;
    
    if (!pairs.empty())
    {
        mainChain.push_back(pairs[0].first);
        mainChain.push_back(pairs[0].second);
        
        for (size_t i = 1; i < pairs.size(); i++)
        {
            mainChain.push_back(pairs[i].second);
            pendingElements.push_back(pairs[i].first);
        }
    }

    std::vector<int> jacobsthal = generateJacobsthalNumbers(pendingElements.size() + 2);
    std::vector<bool> inserted(pendingElements.size(), false);
    
    for (size_t j = 2; j < jacobsthal.size() && jacobsthal[j] <= (int)pendingElements.size(); j++)
    {
        int jacobsthalIndex = jacobsthal[j] - 1;
        int prevJacobsthal = (j > 2) ? jacobsthal[j-1] : 1;
        
        for (int k = jacobsthalIndex; k >= prevJacobsthal && k < (int)pendingElements.size(); k--)
        {
            if (!inserted[k])
            {
                int elementToInsert = pendingElements[k];
                int correspondingLarge = pairs[k + 1].second;
                
                std::deque<int>::iterator limitPos = std::find(mainChain.begin(), mainChain.end(), correspondingLarge);
                std::deque<int>::iterator pos = std::lower_bound(mainChain.begin(), limitPos, elementToInsert);
                mainChain.insert(pos, elementToInsert);
                inserted[k] = true;
            }
        }
    }
    
    for (size_t i = 0; i < pendingElements.size(); i++)
    {
        if (!inserted[i])
        {
            int elementToInsert = pendingElements[i];
            int correspondingLarge = pairs[i + 1].second;
            
            std::deque<int>::iterator limitPos = std::find(mainChain.begin(), mainChain.end(), correspondingLarge);
            std::deque<int>::iterator pos = std::lower_bound(mainChain.begin(), limitPos, elementToInsert);
            mainChain.insert(pos, elementToInsert);
        }
    }
    
    if (hasLeftover)
    {
        std::deque<int>::iterator pos = std::lower_bound(mainChain.begin(), mainChain.end(), leftover);
        mainChain.insert(pos, leftover);
    }
 
    sequenceDeq = mainChain;
}
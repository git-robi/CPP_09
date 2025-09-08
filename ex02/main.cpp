#include "PmergeMe.hpp"

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        std::cout << "Invalid argument number" << std::endl;
        return (1);
    }

    PmergeMe merge;

    merge.parseInput(argc, argv);
    merge.printSequence(merge.getSequenceVec(), BEFORE);

    merge.sortVec();
    //sort deque
    //print time
    merge.printTime("std::vector");

    return 0;
}
    
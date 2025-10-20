#include "PmergeMe.hpp"

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        std::cout << "Invalid argument number" << std::endl;
        return (1);
    }

    PmergeMe merge;

    merge.setTime(&merge.startTimeVec);
    merge.parseInput(argc, argv, 1);
   merge.printSequence(merge.getSequenceVec(), BEFORE);
    merge.sortVec();
   merge.setTime(&merge.endTimeVec);
    
   merge.printSequence(merge.getSequenceVec(), AFTER);

    merge.setTime(&merge.startTimeDeq);
    merge.parseInput(argc, argv, 0);
    merge.sortDeq();
    merge.setTime(&merge.endTimeDeq);

    merge.printTime("std::vector");
    merge.printTime("std::deque");


    return 0;
}
    
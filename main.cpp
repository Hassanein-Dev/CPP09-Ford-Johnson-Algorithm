#include "PmergeMe.hpp"
int main(int argc, char **argv)
{
    if (argc < 2)
    {
        std::cerr << "Usage: ./PmergeMe <positive integer sequence>" << std::endl;
        return 1;
    }
    try
    {
        PmergeMe sorter;
        sorter.execute(argv);
        sorter.displayResults();
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << std::endl;
        return 1;
    }
    return 0;
}

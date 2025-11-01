#include "PmergeMe.hpp"
PmergeMe::PmergeMe() : vecComparisons(0), deqComparisons(0), vecTime(0.0), deqTime(0.0) {}
PmergeMe::PmergeMe(const PmergeMe &other)
{
    *this = other;
}
PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
    if (this != &other)  
    {
        vecData = other.vecData;
        deqData = other.deqData;
        vecComparisons = other.vecComparisons;
        deqComparisons = other.deqComparisons;
        vecTime = other.vecTime;
        deqTime = other.deqTime;
    }
    return *this;
}
PmergeMe::~PmergeMe() {}
void PmergeMe::validateInput(char **input)
{
    if (!input[1])
        throw std::invalid_argument("Error: No input provided.");
    std::set<int> uniqueCheck;  
    int totalNumbers = 0;
    for (int i = 1; input[i]; i++)
    {
        std::string argument(input[i]);
        std::stringstream stream(argument);
        std::string token;
        while (std::getline(stream, token, ' '))
        {
            if (token.empty())
                continue;
            for (size_t j = 0; j < token.size(); j++)
            {
                if (!isdigit(token[j]) && !(j == 0 && (token[j] == '+' || token[j] == '-')))
                    throw std::invalid_argument("Error: Invalid character detected.");
            }
            if (token == "+" || token == "-")
                throw std::invalid_argument("Error: Invalid number format.");
            long value = std::atol(token.c_str());
            if (value < 0)
                throw std::invalid_argument("Error");  
            if (value > INT_MAX)
                throw std::invalid_argument("Error: Number out of valid range.");
            size_t sizeBefore = uniqueCheck.size();
            uniqueCheck.insert(static_cast<int>(value));
            if (uniqueCheck.size() == sizeBefore)
                throw std::invalid_argument("Error: Duplicate number detected.");
            totalNumbers++;
        }
    }
    if (totalNumbers < 2)
        throw std::invalid_argument("Error: Minimum of two numbers required.");
}
void PmergeMe::parseArguments(char **input)
{
    for (int i = 1; input[i]; i++)
    {
        std::string argument(input[i]);
        std::stringstream stream(argument);
        std::string token;
        while (std::getline(stream, token, ' '))
        {
            if (token.empty())
                continue;
            int value = std::atoi(token.c_str());
            vecData.push_back(value);  
            deqData.push_back(value);  
        }
    }
}
int PmergeMe::computeJacobsthal(int index)
{
    if (index == 0)
        return 0;  
    if (index == 1)
        return 1;  
    int previous2 = 0, previous1 = 1, current = 0;
    for (int i = 2; i <= index; i++)
    {
        current = previous1 + 2 * previous2;  
        previous2 = previous1;
        previous1 = current;
    }
    return current;
}
std::vector<int> PmergeMe::generateJacobsthalSequence(int limit)
{
    std::vector<int> sequence;
    int index = 3;  
    while (computeJacobsthal(index) <= limit)
    {
        sequence.push_back(computeJacobsthal(index));
        index++;
    }
    return sequence;
}
std::deque<int> PmergeMe::generateJacobsthalSequenceDeq(int limit)
{
    std::deque<int> sequence;
    int index = 3;  
    while (computeJacobsthal(index) <= limit)
    {
        sequence.push_back(computeJacobsthal(index));
        index++;
    }
    return sequence;
}
int PmergeMe::binary_search(std::vector<int> &sorted, int value, int upperBound)
{
    if (sorted.empty())
        return 0;  
    int left = 0;
    int right = upperBound;
    if (right >= static_cast<int>(sorted.size()))
        right = sorted.size() - 1;  
    while (left <= right)
    {
        int middle = (left + right) / 2;
        vecComparisons++;  
        if (sorted[middle] == value)
            return middle;  
        else if (sorted[middle] > value)
            right = middle - 1;  
        else
            left = middle + 1;   
    }
    if (left < static_cast<int>(sorted.size()) && value < sorted[left])
        return left;
    return sorted.size();  
}
void PmergeMe::buildInsertionOrder(std::vector<int> &sequence, std::vector<int> pend)
{
    std::vector<int>::iterator it = sequence.begin();
    std::vector<int> processed;  
    std::vector<int> optimized;  
    while (it != sequence.end())
    {
        if (*it >= 0)
        {
            int current = *it;
            while (current > 1)
            {
                if (std::find(processed.begin(), processed.end(), current) == processed.end())
                {
                    optimized.push_back(current);
                    processed.push_back(current);
                }
                else
                    break;
                current--;
            }
        }
        it++;
    }
    if (optimized.size() == pend.size())
    {
        sequence = optimized;
        return;
    }
    int remaining = pend.size();
    while (optimized.size() < pend.size())
    {
        if (std::find(processed.begin(), processed.end(), remaining) == processed.end())
        {
            optimized.push_back(remaining);
            processed.push_back(remaining);
        }
        else
            break;
        remaining--;
    }
    sequence = optimized;
}
void PmergeMe::mergeInsert(std::vector<int> &main, std::vector<int> &pend)
{
    std::vector<int> jacobSeq = generateJacobsthalSequence(pend.size());
    buildInsertionOrder(jacobSeq, pend);
    std::vector<int>::iterator it = jacobSeq.begin();
    int searchLimit = 3;  
    main.insert(main.begin(), pend[0]);
    while (it != jacobSeq.end())
    {
        if (it != jacobSeq.begin() && *it > *(it - 1))
            searchLimit = 2 * searchLimit + 1;
        if (*it <= static_cast<int>(pend.size()) && *it != 1)
        {
            int position = binary_search(main, pend[*it - 1], searchLimit - 1);
            if (position != -1)
                main.insert(main.begin() + position, pend[*it - 1]);
        }
        it++;
    }
}
std::vector<int> PmergeMe::fordJohnsonSort(std::vector<int> &container)
{
    if (container.empty())
        return std::vector<int>();
    if (container.size() == 1)
        return container;
    if (container.size() == 2)
    {
        std::vector<int> result = container;
        vecComparisons++;  
        if (result[0] > result[1])
            std::swap(result[0], result[1]);
        return result;
    }
    std::vector<int> main;  
    std::vector<int> pend;  
    bool hasStraggler = (container.size() % 2 == 1);  
    std::vector<int>::iterator it = container.begin();
    while (it != container.end())
    {
        if ((it + 1) == container.end())
            break;  
        vecComparisons++;
        if (*it > *(it + 1))
        {
            main.push_back(*it);      
            pend.push_back(*(it + 1)); 
        }
        else
        {
            pend.push_back(*it);      
            main.push_back(*(it + 1)); 
        }
        it += 2;  
    }
    if (hasStraggler)
        pend.push_back(container.back());
    std::vector<int> sortedMain = fordJohnsonSort(main);
    std::vector<int> reorderedPend;
    reorderedPend.resize(sortedMain.size());
    for (size_t i = 0; i < sortedMain.size(); ++i)
    {
        for (size_t j = 0; j < main.size(); ++j)
        {
            if (main[j] == sortedMain[i])
            {
                reorderedPend[i] = pend[j];
                break;
            }
        }
    }
    if (hasStraggler)
        reorderedPend.push_back(pend.back());
    mergeInsert(sortedMain, reorderedPend);
    return sortedMain;
}
int PmergeMe::binary_search(std::deque<int> &sorted, int value, int upperBound)
{
    if (sorted.empty())
        return 0;  
    int left = 0;
    int right = upperBound;
    if (right >= static_cast<int>(sorted.size()))
        right = sorted.size() - 1;  
    while (left <= right)
    {
        int middle = (left + right) / 2;
        deqComparisons++;  
        if (sorted[middle] == value)
            return middle;  
        else if (sorted[middle] > value)
            right = middle - 1;  
        else
            left = middle + 1;   
    }
    if (left < static_cast<int>(sorted.size()) && value < sorted[left])
        return left;
    return sorted.size();  
}
void PmergeMe::buildInsertionOrder(std::deque<int> &sequence, std::deque<int> pend)
{
    std::deque<int>::iterator it = sequence.begin();
    std::deque<int> processed;  
    std::deque<int> optimized;  
    while (it != sequence.end())
    {
        if (*it >= 0)
        {
            int current = *it;
            while (current > 1)
            {
                if (std::find(processed.begin(), processed.end(), current) == processed.end())
                {
                    optimized.push_back(current);
                    processed.push_back(current);
                }
                else
                    break;
                current--;
            }
        }
        it++;
    }
    if (optimized.size() == pend.size())
    {
        sequence = optimized;
        return;
    }
    int remaining = pend.size();
    while (optimized.size() < pend.size())
    {
        if (std::find(processed.begin(), processed.end(), remaining) == processed.end())
        {
            optimized.push_back(remaining);
            processed.push_back(remaining);
        }
        else
            break;
        remaining--;
    }
    sequence = optimized;
}
void PmergeMe::mergeInsert(std::deque<int> &main, std::deque<int> &pend)
{
    std::deque<int> jacobSeq = generateJacobsthalSequenceDeq(pend.size());
    buildInsertionOrder(jacobSeq, pend);
    std::deque<int>::iterator it = jacobSeq.begin();
    int searchLimit = 3;  
    main.insert(main.begin(), pend[0]);
    while (it != jacobSeq.end())
    {
        if (it != jacobSeq.begin() && *it > *(it - 1))
            searchLimit = 2 * searchLimit + 1;
        if (*it <= static_cast<int>(pend.size()) && *it != 1)
        {
            int position = binary_search(main, pend[*it - 1], searchLimit - 1);
            if (position != -1)
                main.insert(main.begin() + position, pend[*it - 1]);
        }
        it++;
    }
}
std::deque<int> PmergeMe::fordJohnsonSort(std::deque<int> &container)
{
    if (container.empty())
        return std::deque<int>();
    if (container.size() == 1)
        return container;
    if (container.size() == 2)
    {
        std::deque<int> result = container;
        deqComparisons++;  
        if (result[0] > result[1])
            std::swap(result[0], result[1]);
        return result;
    }
    std::deque<int> main;  
    std::deque<int> pend;  
    bool hasStraggler = (container.size() % 2 == 1);  
    std::deque<int>::iterator it = container.begin();
    while (it != container.end())
    {
        if ((it + 1) == container.end())
            break;  
        deqComparisons++;
        if (*it > *(it + 1))
        {
            main.push_back(*it);      
            pend.push_back(*(it + 1)); 
        }
        else
        {
            pend.push_back(*it);      
            main.push_back(*(it + 1)); 
        }
        it += 2;  
    }
    if (hasStraggler)
        pend.push_back(container.back());
    std::deque<int> sortedMain = fordJohnsonSort(main);
    std::deque<int> reorderedPend;
    reorderedPend.resize(sortedMain.size());
    for (size_t i = 0; i < sortedMain.size(); ++i)
    {
        for (size_t j = 0; j < main.size(); ++j)
        {
            if (main[j] == sortedMain[i])
            {
                reorderedPend[i] = pend[j];
                break;
            }
        }
    }
    if (hasStraggler)
        reorderedPend.push_back(pend.back());
    mergeInsert(sortedMain, reorderedPend);
    return sortedMain;
}
void PmergeMe::execute(char **input)
{
    validateInput(input);
    parseArguments(input);
    std::cout << "Before: ";
    if (vecData.size() <= 5)
    {
        for (size_t i = 0; i < vecData.size(); ++i)
        {
            std::cout << vecData[i];
            if (i < vecData.size() - 1)
                std::cout << " ";
        }
    }
    else
    {
        for (size_t i = 0; i < 5; ++i)
        {
            std::cout << vecData[i] << " ";
        }
        std::cout << "[...]";
    }
    std::cout << std::endl;
    vecComparisons = 0;  
    clock_t vecStart = clock();  
    vecData = fordJohnsonSort(vecData);
    clock_t vecEnd = clock();  
    vecTime = static_cast<double>(vecEnd - vecStart) / CLOCKS_PER_SEC * 1000000;
    deqComparisons = 0;  
    clock_t deqStart = clock();  
    deqData = fordJohnsonSort(deqData);
    clock_t deqEnd = clock();  
    deqTime = static_cast<double>(deqEnd - deqStart) / CLOCKS_PER_SEC * 1000000;
}
void PmergeMe::displayResults()
{
    std::cout << "After:  ";
    if (vecData.size() <= 5)
    {
        for (size_t i = 0; i < vecData.size(); ++i)
        {
            std::cout << vecData[i];
            if (i < vecData.size() - 1)
                std::cout << " ";
        }
    }
    else
    {
        for (size_t i = 0; i < 5; ++i)
        {
            std::cout << vecData[i] << " ";
        }
        std::cout << "[...]";
    }
    std::cout << std::endl;
    std::cout << "Time to process a range of " << vecData.size()
              << " elements with std::vector : " << std::fixed
              << std::setprecision(5) << vecTime << " us" << std::endl;
    std::cout << "Time to process a range of " << deqData.size()
              << " elements with std::deque : " << std::fixed
              << std::setprecision(5) << deqTime << " us" << std::endl;
    std::cout << "Number of operations with std::vector : " << vecComparisons << std::endl;
    std::cout << "Number of operations with std::deque : " << deqComparisons << std::endl;
}

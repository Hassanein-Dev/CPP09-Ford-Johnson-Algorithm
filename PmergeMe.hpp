#ifndef PMERGEME_HPP
#define PMERGEME_HPP
#include <iostream>   
#include <vector>     
#include <deque>      
#include <string>     
#include <sstream>    
#include <algorithm>  
#include <ctime>      
#include <iomanip>    
#include <set>        
#include <climits>    
class PmergeMe
{
private:
    std::vector<int> vecData;    
    std::deque<int> deqData;     
    size_t vecComparisons;       
    size_t deqComparisons;       
    double vecTime;              
    double deqTime;              
    void validateInput(char **input);          
    void parseArguments(char **input);         
    int computeJacobsthal(int index);                           
    std::vector<int> generateJacobsthalSequence(int limit);     
    std::deque<int> generateJacobsthalSequenceDeq(int limit);   
    std::vector<int> fordJohnsonSort(std::vector<int> &container);              
    void mergeInsert(std::vector<int> &main, std::vector<int> &pend);           
    int binary_search(std::vector<int> &sorted, int value, int upperBound);     
    void buildInsertionOrder(std::vector<int> &sequence, std::vector<int> pend); 
    std::deque<int> fordJohnsonSort(std::deque<int> &container);               
    void mergeInsert(std::deque<int> &main, std::deque<int> &pend);            
    int binary_search(std::deque<int> &sorted, int value, int upperBound);     
    void buildInsertionOrder(std::deque<int> &sequence, std::deque<int> pend);  
public:
    PmergeMe();                                    
    PmergeMe(const PmergeMe &other);              
    PmergeMe &operator=(const PmergeMe &other);   
    ~PmergeMe();                                  
    void execute(char **input);    
    void displayResults();         
};
#endif

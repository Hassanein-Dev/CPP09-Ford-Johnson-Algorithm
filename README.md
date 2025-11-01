<div align="center">

#  PmergeMe

### *The Art of Sorting with Minimal Comparisons*

![42 School](https://img.shields.io/badge/42-Beirut-000000?style=for-the-badge&logo=42&logoColor=white)
![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![C++98](https://img.shields.io/badge/C++98-Standard-blue?style=for-the-badge)
![Algorithm](https://img.shields.io/badge/Algorithm-Ford--Johnson-blueviolet?style=for-the-badge)


### ⚡ Features

🎯 **Optimal Comparisons** • 🔄 **Dual Container Support** • 📊 **Performance Metrics**

🌟 **Jacobsthal Sequence** • 🚀 **Binary Search** • ⏱️ **Time Complexity Tracking**

</div>

---

# 📚 CPP09 - Exercise 02: PmergeMe

## Overview

This project implements the **Ford-Johnson algorithm** (also known as **merge-insertion sort**), a sorting algorithm that was once considered optimal in terms of the number of comparisons needed to sort a sequence. The implementation demonstrates the algorithm using two different STL containers: `std::vector` and `std::deque`, allowing performance comparison between them.

## The Ford-Johnson Algorithm

### What is Ford-Johnson?

The Ford-Johnson algorithm, published in 1959 by Lester R. Ford Jr. and Selmer M. Johnson, is a comparison-based sorting algorithm that minimizes the number of comparisons needed to sort a sequence. It held the record for the fewest comparisons required until more advanced algorithms were discovered.

### How It Works

The algorithm follows these main steps:

1. **Pairwise Comparison and Grouping**
   - Divide the input into pairs
   - Compare each pair and identify the larger element
   - Handle any odd element as a "straggler"

2. **Recursive Sorting**
   - Recursively sort the larger elements (main chain)
   - Keep track of the corresponding smaller elements (pend chain)

3. **Merge-Insertion Phase**
   - Insert the first element of the pend chain at the beginning
   - Use the Jacobsthal sequence to determine optimal insertion order
   - Use binary search with dynamically adjusted upper bounds for each insertion

### The Jacobsthal Sequence

A key optimization in Ford-Johnson is the use of the **Jacobsthal sequence** to determine the order of insertions:

```
J(0) = 0
J(1) = 1
J(n) = J(n-1) + 2 × J(n-2)
```

Sequence: 0, 1, 1, 3, 5, 11, 21, 43, 85, 171, ...

This sequence minimizes the worst-case number of comparisons during the insertion phase by ensuring that each element to be inserted has an optimal search range.

### Why Use Binary Search with Upper Bounds?

The algorithm uses binary search with dynamically calculated upper bounds for each insertion:
- The search limit starts at 3 and doubles plus one for each new Jacobsthal group
- This ensures that we search only in the portion of the array where the element could logically be inserted
- This optimization reduces unnecessary comparisons

## Implementation Details

### Class Structure

```cpp
class PmergeMe
{
private:
    std::vector<int> vecData;    // Data using vector container
    std::deque<int> deqData;     // Data using deque container
    size_t vecComparisons;       // Comparison count for vector
    size_t deqComparisons;       // Comparison count for deque
    double vecTime;              // Execution time for vector
    double deqTime;              // Execution time for deque
    
    // Core algorithm functions (overloaded for both containers)
    std::vector<int> fordJohnsonSort(std::vector<int> &container);
    void mergeInsert(std::vector<int> &main, std::vector<int> &pend);
    int binary_search(std::vector<int> &sorted, int value, int upperBound);
    void buildInsertionOrder(std::vector<int> &sequence, std::vector<int> pend);
    
    // ... (deque versions)
};
```

### Key Features

- **Input Validation**: Checks for positive integers, duplicates, and valid range
- **Dual Container Implementation**: Sorts using both `std::vector` and `std::deque`
- **Performance Metrics**: Tracks execution time and number of comparisons
- **Jacobsthal Optimization**: Uses the Jacobsthal sequence for optimal insertion order
- **Binary Search**: Implements binary search with dynamic upper bounds

## Compilation

```bash
make
```

This creates an executable named `PmergeMe`.

## Usage

```bash
./PmergeMe <positive integer sequence>
```

### Examples

```bash
# Simple example with 5 numbers
./PmergeMe 5 3 8 9 1

# Larger sequence
./PmergeMe 9 8 7 6 5 4 3 2 1

# Multiple arguments or space-separated
./PmergeMe "3 5 9 7 4"

# Large sequence to see performance difference
./PmergeMe `shuf -i 1-100000 -n 3000 | tr "\n" " "`
```

### Output Format

```
Before: 5 3 8 9 1
After:  1 3 5 8 9
Time to process a range of 5 elements with std::vector : 12.00000 us
Time to process a range of 5 elements with std::deque : 15.00000 us
Number of operations with std::vector : 7
Number of operations with std::deque : 7
```

For sequences larger than 5 elements, the output shows the first 5 elements followed by `[...]`:

```
Before: 9 8 7 6 5 [...]
After:  1 2 3 4 5 [...]
```

## Error Handling

The program validates input and throws exceptions for:
- No input provided
- Invalid characters (only positive integers allowed)
- Negative numbers
- Numbers exceeding `INT_MAX`
- Duplicate values
- Less than 2 numbers


## Comparison Count
The Ford-Johnson algorithm minimizes comparisons:
- For n elements, it uses approximately **n log₂ n - 2^(log₂ n) + 1** comparisons
- This was optimal or near-optimal for small sequences when the algorithm was published

## Container Comparison: Vector vs Deque

### std::vector
- **Pros**: Contiguous memory, better cache locality, faster access
- **Cons**: Insertions in the middle are expensive (O(n) per insertion)

### std::deque
- **Pros**: More efficient insertions at both ends and middle compared to vector's reallocation
- **Cons**: Non-contiguous memory, slightly worse cache performance

### Expected Performance
For this algorithm, `std::vector` typically performs better for smaller datasets due to cache locality, while `std::deque` may show advantages with very large datasets or when insertions dominate the workload.

## Files

- **main.cpp**: Entry point, argument handling
- **PmergeMe.hpp**: Class declaration
- **PmergeMe.cpp**: Algorithm implementation
- **Makefile**: Build configuration

## Learning Objectives

This exercise demonstrates:
1. Advanced sorting algorithms and their optimization techniques
2. STL container performance characteristics
3. Comparison-based sorting analysis
4. Time complexity measurement
5. The importance of algorithmic optimizations (Jacobsthal sequence)
6. Trade-offs between different container types

## Historical Context

The Ford-Johnson algorithm was groundbreaking in 1959 for minimizing comparisons, which were considered expensive operations. While modern computers make comparisons relatively cheap, the algorithm remains academically interesting for:
- Understanding comparison complexity
- Learning about sorting algorithm design
- Studying the evolution of algorithmic thinking

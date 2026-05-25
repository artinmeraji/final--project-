# Final Project - C++ Algorithmic Optimizations

This repository contains my solutions for the 6 algorithmic tasks required for the Final Project. Each task has been optimized to meet the specific time complexity requirements (mostly O(N) or O(N+M)).

## Project Overview
The goal of this project was to take inefficient nested-loop approaches and optimize them using better data structures (like Hash Sets) or mathematical properties.

---

### Task 1: Common Players ($O(N+M)$)
**Problem:** Find players who play both Basketball and Football.
**Optimization:** Using an `unordered_set` to store one roster allows us to check the other roster in linear time.
[View Code](src/task1.cpp)

### Task 2: Missing Integer ($O(N)$)
**Problem:** Find the missing number in an array from 0 to N.
**Optimization:** Instead of searching, I used the **Sum Formula** ($n(n+1)/2$). The difference between the expected sum and the actual sum is the missing number.
[View Code](src/task2.cpp)

### Task 3: Max Stock Profit ($O(N)$)
**Problem:** Calculate the best profit from one buy and one sell.
**Optimization:** I track the `minPrice` while iterating through the prices. This allows me to calculate the best potential profit for every day in a single pass.
[View Code](src/task3.cpp)

### Task 4: Highest Product of Two ($O(N)$)
**Problem:** Find the highest product of any two numbers.
**Optimization:** I realized the answer is either the product of the **two largest positives** or the **two smallest negatives**. I track both in one pass.
[View Code](src/task4.cpp)

### Task 5: Sort Temperatures ($O(N)$)
**Problem:** Sort body temperatures between 97.0 and 99.0.
**Optimization:** Since the range is small and fixed, I used **Counting Sort**, which beats the usual $O(N \log N)$ sorting speed.
[View Code](src/task5.cpp)

### Task 6: Longest Consecutive Sequence ($O(N)$)
**Problem:** Find the length of the longest consecutive sequence.
**Optimization:** By using a Hash Set and only starting a count from the "head" of a sequence, I ensured that every number is only visited a constant number of times.
[View Code](src/task6.cpp)

---

## How to Run
Each task is a standalone C++ file. You can compile them using `g++`:

```bash
g++ src/task1.cpp -o task1
./task1
```

# Missing Integer Finder

/*
 * Task 2: Finding a missing integer in an array from 0 to N.
 * 
 * Logic:
 * A simple nested loop would be O(N^2). To get O(N), I used the 
 * mathematical sum formula (Gauss Sum). 
 * Expected Sum = n * (n + 1) / 2.
 * I just subtract the actual sum of the array from this expected sum 
 * to find the missing number.
 */

#include <iostream>
#include <vector>
#include <numeric>

int findMissingNumber(const std::vector<int>& nums) {
    int n = nums.size();
    // The array has n elements but is missing one from the 0..n range, 
    // so the "total" range is actually 0 to n.
    long long expectedSum = (long long)n * (n + 1) / 2;
    long long actualSum = 0;

    for (int num : nums) {
        actualSum += num;
    }

    return (int)(expectedSum - actualSum);
}

int main() {
    std::vector<int> example1 = {2, 3, 0, 6, 1, 5};
    std::cout << "Missing number (expected 4): " << findMissingNumber(example1) << std::endl;

    std::vector<int> example2 = {8, 2, 3, 9, 4, 7, 5, 0, 6};
    std::cout << "Missing number (expected 1): " << findMissingNumber(example2) << std::endl;

    return 0;
}

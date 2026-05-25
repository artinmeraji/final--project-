# Longest Consecutive Sequence

/*
 * Task 6: Find the length of the longest consecutive integer sequence.
 * 
 * Logic:
 * To do this in O(N), I use an unordered_set to store all numbers. 
 * I then iterate through the set. If a number is the start of a sequence 
 * (meaning number-1 isn't in the set), I count how long the sequence 
 * goes. This ensures each number is "processed" only a few times.
 */

#include <iostream>
#include <vector>
#include <unordered_set>
#include <algorithm>

int longestConsecutive(const std::vector<int>& nums) {
    if (nums.empty()) return 0;

    std::unordered_set<int> numSet(nums.begin(), nums.end());
    int longest = 0;

    for (int n : numSet) {
        // Only start counting if 'n' is the beginning of a sequence
        if (numSet.find(n - 1) == numSet.end()) {
            int currentNum = n;
            int currentStreak = 1;

            while (numSet.find(currentNum + 1) != numSet.end()) {
                currentNum += 1;
                currentStreak += 1;
            }

            longest = std::max(longest, currentStreak);
        }
    }

    return longest;
}

int main() {
    std::vector<int> test1 = {10, 5, 12, 3, 55, 30, 4, 11, 2};
    std::cout << "Longest sequence (expected 4): " << longestConsecutive(test1) << std::endl;

    std::vector<int> test2 = {19, 13, 15, 12, 18, 14, 17, 11};
    std::cout << "Longest sequence (expected 5): " << longestConsecutive(test2) << std::endl;

    return 0;
}

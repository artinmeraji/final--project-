# Highest Product Tracker

/*
 * Task 4: Find the highest product of any two numbers in an array.
 * 
 * Logic:
 * This was tricky because of negative numbers. Two big negatives can 
 * multiply to a large positive. So, I keep track of:
 * 1. The two largest numbers.
 * 2. The two smallest (most negative) numbers.
 * At the end, I compare (large1 * large2) and (small1 * small2).
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

long long findHighestProduct(const std::vector<int>& nums) {
    if (nums.size() < 2) return 0;

    long long max1 = LLONG_MIN, max2 = LLONG_MIN;
    long long min1 = LLONG_MAX, min2 = LLONG_MAX;

    for (int n : nums) {
        // Update top 2 largest
        if (n > max1) {
            max2 = max1;
            max1 = n;
        } else if (n > max2) {
            max2 = n;
        }

        // Update top 2 smallest (for negative * negative)
        if (n < min1) {
            min2 = min1;
            min1 = n;
        } else if (n < min2) {
            min2 = n;
        }
    }

    long long option1 = max1 * max2;
    long long option2 = min1 * min2;

    return std::max(option1, option2);
}

int main() {
    std::vector<int> nums = {5, -10, -6, 9, 4};
    std::cout << "Highest product (expected 60): " << findHighestProduct(nums) << std::endl;

    return 0;
}

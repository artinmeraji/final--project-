# Final Project - C++ Algorithmic Optimizations

This repository contains my solutions for the 6 algorithmic tasks required for the Final Project. Each task has been optimized to meet the specific time complexity requirements (mostly O(N) or O(N+M)).

---

### Task 1: Common Players ($O(N+M)$)
**Problem:** Finding players who play both Basketball and Football.

**My Approach:**
Instead of using two nested loops (which would be slow $O(N \times M)$), I used a Hash Set (`std::unordered_set`). I first store all basketball players in the set, then check the football players against it. This keeps the runtime at $O(N+M)$.

```cpp
#include <iostream>
#include <vector>
#include <string>
#include <unordered_set>

struct Player {
    std::string first_name;
    std::string last_name;
    std::string team;
};

std::vector<std::string> findCommonPlayers(const std::vector<Player>& basketball, 
                                            const std::vector<Player>& football) {
    std::unordered_set<std::string> basketballSet;
    std::vector<std::string> overlappingPlayers;

    for (const auto& p : basketball) {
        basketballSet.insert(p.first_name + " " + p.last_name);
    }

    for (const auto& p : football) {
        std::string fullName = p.first_name + " " + p.last_name;
        if (basketballSet.count(fullName)) {
            overlappingPlayers.push_back(fullName);
        }
    }
    return overlappingPlayers;
}

int main() {
    std::vector<Player> basketball_players = {
        {"Jill", "Huang", "Gators"}, {"Janko", "Barton", "Sharks"},
        {"Wanda", "Vakulskas", "Sharks"}, {"Jill", "Moloney", "Gators"},
        {"Luuk", "Watkins", "Gators"}
    };
    std::vector<Player> football_players = {
        {"Hanzla", "Radosti", "32ers"}, {"Tina", "Watkins", "Barleycorns"},
        {"Alex", "Patel", "32ers"}, {"Jill", "Huang", "Barleycorns"},
        {"Wanda", "Vakulskas", "Barleycorns"}
    };

    std::vector<std::string> common = findCommonPlayers(basketball_players, football_players);
    for (const std::string& name : common) std::cout << "- " << name << std::endl;
    return 0;
}
```

---

### Task 2: Missing Integer ($O(N)$)
**Problem:** Finding a missing integer in an array from 0 to N.

**My Approach:**
A simple nested loop would be $O(N^2)$. To get $O(N)$, I used the mathematical sum formula (Gauss Sum). The expected sum of numbers from 0 to N is $n(n+1)/2$. I just subtract the actual sum of the array from this expected sum to find the missing number.

```cpp
#include <iostream>
#include <vector>

int findMissingNumber(const std::vector<int>& nums) {
    int n = nums.size();
    long long expectedSum = (long long)n * (n + 1) / 2;
    long long actualSum = 0;
    for (int num : nums) actualSum += num;
    return (int)(expectedSum - actualSum);
}

int main() {
    std::vector<int> ex = {2, 3, 0, 6, 1, 5};
    std::cout << "Missing number: " << findMissingNumber(ex) << std::endl;
    return 0;
}
```

---

### Task 3: Max Stock Profit ($O(N)$)
**Problem:** Calculate the greatest profit from a single buy and sell.

**My Approach:**
I loop through the prices once, keeping track of the lowest price I've seen so far. For each new price, I check the potential profit (current price - min price) and update the `maxProfit` if it's better than what I had before. This ensures $O(N)$ time.

```cpp
#include <iostream>
#include <vector>
#include <algorithm>

int calculateMaxProfit(const std::vector<int>& prices) {
    if (prices.empty()) return 0;
    int minPrice = prices[0];
    int maxProfit = 0;
    for (size_t i = 1; i < prices.size(); ++i) {
        maxProfit = std::max(maxProfit, prices[i] - minPrice);
        minPrice = std::min(minPrice, prices[i]);
    }
    return maxProfit;
}

int main() {
    std::vector<int> prices = {10, 7, 5, 8, 11, 2, 6};
    std::cout << "Max profit: " << calculateMaxProfit(prices) << std::endl;
    return 0;
}
```

---

### Task 4: Highest Product of Two ($O(N)$)
**Problem:** Find the highest product of any two numbers in an array.

**My Approach:**
The answer is either the product of the two largest numbers or the two smallest (most negative) numbers. I track both in a single pass to maintain $O(N)$ complexity.

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

long long findHighestProduct(const std::vector<int>& nums) {
    if (nums.size() < 2) return 0;
    long long max1 = LLONG_MIN, max2 = LLONG_MIN;
    long long min1 = LLONG_MAX, min2 = LLONG_MAX;

    for (int n : nums) {
        if (n > max1) { max2 = max1; max1 = n; }
        else if (n > max2) max2 = n;

        if (n < min1) { min2 = min1; min1 = x; }
        else if (n < min2) min2 = n;
    }
    return std::max(max1 * max2, min1 * min2);
}

int main() {
    std::vector<int> nums = {5, -10, -6, 9, 4};
    std::cout << "Highest product: " << findHighestProduct(nums) << std::endl;
    return 0;
}
```

---

### Task 5: Body Temperature Sorter ($O(N)$)
**Problem:** Sort temperature readings between 97.0 and 99.0 in $O(N)$.

**My Approach:**
Since the range is very limited, I used **Counting Sort**. I map each temperature to an integer index (0 to 20), count the occurrences, and then reconstruct the array. This avoids the $O(N \log N)$ cost of standard sorting.

```cpp
#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>

void sortTemps(std::vector<float>& temps) {
    int counts[21] = {0};
    for (float t : temps) {
        int index = (int)std::round((t - 97.0) * 10.0);
        if (index >= 0 && index < 21) counts[index]++;
    }
    temps.clear();
    for (int i = 0; i < 21; ++i) {
        float val = 97.0f + (i / 10.0f);
        for (int j = 0; j < counts[i]; ++j) temps.push_back(val);
    }
}

int main() {
    std::vector<float> data = {98.6, 98.0, 97.1, 99.0, 98.9, 97.8, 98.5, 98.2, 98.0, 97.1};
    sortTemps(data);
    for (float t : data) std::cout << std::fixed << std::setprecision(1) << t << " ";
    return 0;
}
```

---

### Task 6: Longest Consecutive Sequence ($O(N)$)
**Problem:** Find the length of the longest consecutive integer sequence.

**My Approach:**
I use an `unordered_set` for $O(1)$ lookups. I only start counting a sequence if the current number is the "start" (i.e., `num - 1` is not in the set). This ensures each number is processed only once, keeping the total time at $O(N)$.

```cpp
#include <iostream>
#include <vector>
#include <unordered_set>
#include <algorithm>

int longestConsecutive(const std::vector<int>& nums) {
    if (nums.empty()) return 0;
    std::unordered_set<int> numSet(nums.begin(), nums.end());
    int longest = 0;
    for (int n : numSet) {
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
    std::vector<int> test = {10, 5, 12, 3, 55, 30, 4, 11, 2};
    std::cout << "Longest sequence: " << longestConsecutive(test) << std::endl;
    return 0;
}
```

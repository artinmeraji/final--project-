# C++ Solutions — 6 Tasks

---

## Task 1 — Common Players (O(N+M))

I load every player from the first roster into an `unordered_set` as a `"first last"` string. One pass over N. Then I walk the second roster and check each name against the set. One pass over M. Total: O(N+M). No sorting, no nested loops.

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

std::vector<std::string> commonPlayers(const std::vector<Player>& a,
                                        const std::vector<Player>& b) {
    std::unordered_set<std::string> setA;
    for (const auto& p : a)
        setA.insert(p.first_name + " " + p.last_name);

    std::unordered_set<std::string> seen;
    std::vector<std::string> result;
    for (const auto& p : b) {
        std::string full = p.first_name + " " + p.last_name;
        if (setA.count(full) && !seen.count(full)) {
            result.push_back(full);
            seen.insert(full);
        }
    }
    return result;
}

int main() {
    std::vector<Player> roster1 = {
        {"Jill", "Huang", "Gators"},
        {"Janko", "Barton", "Sharks"},
        {"Wanda", "Vakulskas", "Sharks"},
        {"Jill", "Moloney", "Gators"},
        {"Luuk", "Watkins", "Gators"}
    };
    std::vector<Player> roster2 = {
        {"Hanzla", "Radosti", "32ers"},
        {"Tina", "Watkins", "Barleycorns"},
        {"Alex", "Patel", "32ers"},
        {"Jill", "Huang", "Barleycorns"},
        {"Wanda", "Vakulskas", "Barleycorns"}
    };

    for (const auto& name : commonPlayers(roster1, roster2))
        std::cout << name << "\n";
    // Output:
    // Jill Huang
    // Wanda Vakulskas
    return 0;
}
```

---

## Task 2 — Missing Number (O(N))

Gauss says the sum of 0..N is N*(N+1)/2. I compute the actual sum in one pass and subtract. Whatever's left is the gap. O(N) time, O(1) space — no hash map needed at all.

```cpp
#include <iostream>
#include <vector>

int missingNumber(const std::vector<int>& nums) {
    int n = static_cast<int>(nums.size());
    int expected = n * (n + 1) / 2;
    int actual = 0;
    for (int x : nums) actual += x;
    return expected - actual;
}

int main() {
    // Array has values from 0..6, missing 4
    std::vector<int> nums = {2, 3, 0, 6, 1, 5};
    std::cout << missingNumber(nums) << "\n";
    // Output: 4

    // Array has values from 0..9, missing 1
    std::vector<int> nums2 = {8, 2, 3, 9, 4, 7, 5, 0, 6};
    std::cout << missingNumber(nums2) << "\n";
    // Output: 1
    return 0;
}
```

---

## Task 3 — Max Stock Profit (O(N))

One pass. I keep a running minimum — the cheapest price I've seen so far. At each index I check: if I sell today, is that a new best profit? Update the minimum after the profit check so I never accidentally buy after I sell. O(N), no extra space.

```cpp
#include <iostream>
#include <vector>
#include <algorithm>

int maxProfit(const std::vector<int>& prices) {
    if (prices.size() < 2) return 0;
    int minPrice  = prices[0];
    int bestProfit = 0;
    for (int i = 1; i < static_cast<int>(prices.size()); ++i) {
        bestProfit = std::max(bestProfit, prices[i] - minPrice);
        minPrice   = std::min(minPrice,  prices[i]);
    }
    return bestProfit;
}

int main() {
    std::vector<int> prices = {10, 7, 5, 8, 11, 2, 6};
    std::cout << maxProfit(prices) << "\n";
    // Output: 6  (buy at 5, sell at 11)
    return 0;
}
```

---

## Task 4 — Highest Product of Two (O(N))

The biggest product of two numbers is either the two largest positives or the two most-negative numbers (negatives cancel into a big positive). I track both in one pass: top-2 max and bottom-2 min. Then I return whichever product wins. O(N), one loop.

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

long long highestProduct(const std::vector<int>& nums) {
    if (nums.size() < 2) return 0;
    
    long long max1 = LLONG_MIN, max2 = LLONG_MIN;
    long long min1 = LLONG_MAX, min2 = LLONG_MAX;

    for (int x_int : nums) {
        long long x = (long long)x_int;
        if (x >= max1) { max2 = max1; max1 = x; }
        else if (x > max2) { max2 = x; }

        if (x <= min1) { min2 = min1; min1 = x; }
        else if (x < min2) { min2 = x; }
    }
    return std::max(max1 * max2, min1 * min2);
}

int main() {
    std::vector<int> nums = {5, -10, -6, 9, 4};
    std::cout << highestProduct(nums) << "\n";
    // Output: 60 (-10 * -6)
    return 0;
}
```

---

## Task 5 — Sort Temperatures (O(N))

The domain is fixed: 97.0–99.0 with one decimal place = exactly 21 possible values. I map each float to a bucket index with `round((t - 97.0) * 10)`, count occurrences in one pass, then reconstruct the sorted array in order. No comparisons between elements — pure counting sort. O(N).

```cpp
#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>

std::vector<float> sortTemperatures(const std::vector<float>& temps) {
    int counts[21] = {};

    for (float t : temps) {
        int idx = static_cast<int>(std::round((t - 97.0f) * 10.0f));
        if (idx >= 0 && idx < 21) {
            counts[idx]++;
        }
    }

    std::vector<float> sorted;
    sorted.reserve(temps.size());
    for (int i = 0; i < 21; ++i) {
        float val = 97.0f + static_cast<float>(i) * 0.1f;
        for (int j = 0; j < counts[i]; ++j)
            sorted.push_back(val);
    }
    return sorted;
}

int main() {
    std::vector<float> temps = {98.6, 98.0, 97.1, 99.0, 98.9, 97.8, 98.5, 98.2, 98.0, 97.1};

    for (float t : sortTemperatures(temps))
        std::cout << std::fixed << std::setprecision(1) << t << " ";
    std::cout << "\n";
    // Output: 97.1 97.1 97.8 98.0 98.0 98.2 98.5 98.6 98.9 99.0
    return 0;
}
```

---

## Task 6 — Longest Consecutive Sequence (O(N))

I dump everything into an `unordered_set`. Then for each number I only start a count if `num - 1` is NOT in the set — meaning this number is the beginning of a sequence. From there I walk forward as long as the chain continues. Every element is visited as part of exactly one sequence start, so the total work across all chains is O(N) amortized. No sorting.

```cpp
#include <iostream>
#include <vector>
#include <unordered_set>
#include <algorithm>

int longestConsecutive(const std::vector<int>& nums) {
    std::unordered_set<int> s(nums.begin(), nums.end());
    int longest = 0;

    for (int n : s) {
        if (s.count(n - 1)) continue;  // not a sequence start, skip

        int length = 1;
        while (s.count(n + length)) ++length;
        longest = std::max(longest, length);
    }
    return longest;
}

int main() {
    std::vector<int> nums = {10, 5, 12, 3, 55, 30, 4, 11, 2};
    std::cout << longestConsecutive(nums) << "\n";
    // Output: 4 (2-3-4-5)

    std::vector<int> nums2 = {19, 13, 15, 12, 18, 14, 17, 11};
    std::cout << longestConsecutive(nums2) << "\n";
    // Output: 5 (11-12-13-14-15)
    return 0;
}
```

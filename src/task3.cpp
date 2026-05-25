# Stock Prediction Software

/*
 * Task 3: Calculate the greatest profit from a single buy and sell.
 * 
 * Logic:
 * We need O(N). I loop through the prices once, keeping track of the 
 * lowest price I've seen so far (the best day to buy). For each new price, 
 * I check the potential profit (current price - min price) and update 
 * the 'maxProfit' if it's better than what I had before.
 */

#include <iostream>
#include <vector>
#include <algorithm>

int calculateMaxProfit(const std::vector<int>& prices) {
    if (prices.empty()) return 0;

    int minPrice = prices[0];
    int maxProfit = 0;

    for (size_t i = 1; i < prices.size(); ++i) {
        // Potential profit if we sold today
        int currentProfit = prices[i] - minPrice;
        
        // Is this better than our previous best?
        if (currentProfit > maxProfit) {
            maxProfit = currentProfit;
        }

        // Update the lowest price we've encountered
        if (prices[i] < minPrice) {
            minPrice = prices[i];
        }
    }

    return maxProfit;
}

int main() {
    std::vector<int> prices = {10, 7, 5, 8, 11, 2, 6};
    std::cout << "Max profit (expected 6): " << calculateMaxProfit(prices) << std::endl;

    return 0;
}

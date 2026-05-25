# Sports Analysis - Common Players

/*
 * Task 1: Finding players who play both Basketball and Football.
 * 
 * Logic:
 * Instead of using two nested loops (which would be slow O(N*M)),
 * I used a Hash Set (std::unordered_set). I first store all basketball
 * players in the set, then check the football players against it.
 * This keeps the runtime at O(N+M).
 */

#include <iostream>
#include <vector>
#include <string>
#include <unordered_set>

struct Player {
    std::string first_name;
    std::string last_name;
    std::string team;
};

// Function to find common players across two sports rosters
std::vector<std::string> findCommonPlayers(const std::vector<Player>& basketball, 
                                            const std::vector<Player>& football) {
    std::unordered_set<std::string> basketballSet;
    std::vector<std::string> overlappingPlayers;

    // Fill the set with full names from the first array
    for (const auto& p : basketball) {
        basketballSet.insert(p.first_name + " " + p.last_name);
    }

    // Check names from the second array against our set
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
        {"Jill", "Huang", "Gators"},
        {"Janko", "Barton", "Sharks"},
        {"Wanda", "Vakulskas", "Sharks"},
        {"Jill", "Moloney", "Gators"},
        {"Luuk", "Watkins", "Gators"}
    };

    std::vector<Player> football_players = {
        {"Hanzla", "Radosti", "32ers"},
        {"Tina", "Watkins", "Barleycorns"},
        {"Alex", "Patel", "32ers"},
        {"Jill", "Huang", "Barleycorns"},
        {"Wanda", "Vakulskas", "Barleycorns"}
    };

    std::vector<std::string> common = findCommonPlayers(basketball_players, football_players);

    std::cout << "Players who play both sports:" << std::endl;
    for (const std::string& name : common) {
        std::cout << "- " << name << std::endl;
    }

    return 0;
}

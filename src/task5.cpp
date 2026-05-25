# Body Temperature Sorter

/*
 * Task 5: Sort temperature readings between 97.0 and 99.0 in O(N).
 * 
 * Logic:
 * Standard sorting like Quicksort is O(N log N). But since we have a 
 * very limited range of values (97.0 to 99.0 with one decimal), 
 * I can use Counting Sort. 
 * I map each temperature to an integer index (0 to 20), count them, 
 * and then rewrite the array based on those counts.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>

void sortTemps(std::vector<float>& temps) {
    // 97.0 to 99.0 is 21 possible values (97.0, 97.1 ... 99.0)
    int counts[21] = {0};

    // Count occurrences
    for (float t : temps) {
        int index = (int)std::round((t - 97.0) * 10.0);
        if (index >= 0 && index < 21) {
            counts[index]++;
        }
    }

    // Reconstruct the array
    temps.clear();
    for (int i = 0; i < 21; ++i) {
        float tempVal = 97.0f + (i / 10.0f);
        for (int j = 0; j < counts[i]; ++j) {
            temps.push_back(tempVal);
        }
    }
}

int main() {
    std::vector<float> data = {98.6, 98.0, 97.1, 99.0, 98.9, 97.8, 98.5, 98.2, 98.0, 97.1};

    sortTemps(data);

    std::cout << "Sorted temperatures:" << std::endl;
    for (float t : data) {
        std::cout << std::fixed << std::setprecision(1) << t << " ";
    }
    std::cout << std::endl;

    return 0;
}

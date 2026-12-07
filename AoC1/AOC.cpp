/**
 * Advent Of Code Day 1 submission. Find the most and least common numbers in a list and find
 * their products
 * @author Toast
 */

#include <fstream>
#include <iostream>
#include <unordered_map>
#include <queue>
#include <array>

using namespace std; // im still learning c++, dont crucify me :(

/**
 * function to read the provided file and create an unordered map to store each number and their frequencies.
 * @return a frequency map
 */
static unordered_map<int, int> create_frequency_map() {
    int ID;
    unordered_map<int, int> frequency;

    string StringID;
    ifstream IDFile("ids.txt");

    while (getline(IDFile, StringID)) {
        ID = stoi(StringID);

        if (frequency.contains(ID)) {
            frequency[ID]++;
        }
        else {
            frequency[ID] = 1;
        }
    }

    return frequency;
}

/**
 * @param FrequencyMap
 * @return an array of the most frequent numbers in the map
 */
static array<int, 3> findLargestNumbers(unordered_map<int, int> FrequencyMap) {
    array<int, 3> numberArray{};

    int largest = 0;
    int secondLargest = 0;
    int thirdLargest = 0;

    for (auto item : FrequencyMap) {

        /* checks if the frequency of the current item is greater than or equal to the already found largest. shifts
         * the values down.
         * e.g. largest = 404[5]; second = 505[4]; third = 606[3]; item = 303[6];
         *   -> largest = 303[6]; second = 404[5]; third = 505[4]
         */
        if (item.second >= FrequencyMap[largest]) {
            thirdLargest = FrequencyMap[secondLargest] >= FrequencyMap[thirdLargest] ? secondLargest : thirdLargest;
            secondLargest = FrequencyMap[largest] >= FrequencyMap[secondLargest] ? largest : secondLargest;
            largest = item.first;
        }
    }
    numberArray = {largest, secondLargest, thirdLargest};

    return numberArray;
}

/**
 * @param FrequencyMap
 * @return an array of the least frequent numbers in the map
 */
static array<int, 3> findSmallestNumbers(unordered_map<int, int> FrequencyMap) {
    array<int, 3> numberArray = findLargestNumbers(FrequencyMap);

    int smallest = numberArray[2];
    int secondSmallest = numberArray[1];
    int thirdSmallest = numberArray[0];

    for (auto item : FrequencyMap) {

        /*
         * checks if the current number is smaller than the current smallest number,
         * if not then checks if it is smaller than the current second-smallest number,
         * if not then checks if it is smaller than the current third-smallest number
         */
        if (item.second < FrequencyMap[smallest]) {
            smallest = item.first;
        }
        else if (item.second < FrequencyMap[secondSmallest]) {
            secondSmallest = item.first;
        }
        else if (item.second < FrequencyMap[thirdSmallest]) {
            thirdSmallest = item.first;
        }
    }
    numberArray = {smallest, secondSmallest, thirdSmallest};
    return numberArray;
}

int main() {
    unordered_map<int, int> FrequencyMap = create_frequency_map();

    const array<int, 3> LARGEST_NUMBERS = findLargestNumbers(FrequencyMap);
    const array<int, 3> SMALLEST_NUMBERS = findSmallestNumbers(FrequencyMap);

    cout << LARGEST_NUMBERS[0] * LARGEST_NUMBERS[1] * LARGEST_NUMBERS[2] << endl;
    cout << SMALLEST_NUMBERS[0] * SMALLEST_NUMBERS[1] * SMALLEST_NUMBERS[2] << endl;


    return 0;
}

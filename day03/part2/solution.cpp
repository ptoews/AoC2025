#include <string>
#include <vector>
#include <fstream>
#include <iostream>

using namespace std;

struct MaxResult {
    int value;
    int index;
};

MaxResult findMaxDigit(string s) {
    int ci = 0;
    int max_val = -1;
    int max_idx;
    for (char c: s) {
        // Use the fact that chars are just bytes; C++ automatically converts this result to int
        int digit = c - '0';  
        if (digit > max_val) {
            max_val = digit;
            max_idx = ci;
        }
        ci++;
    }
    MaxResult result;
    result.value = max_val;
    result.index = max_idx;
    return result;
}

int main() {
    ifstream InputFile("../input");
    string line;
    vector<string> lines;
    while (getline(InputFile, line)) {
        lines.push_back(line);
    }

    long int total_joltage = 0;
    for (string line: lines) {
        int l = line.length();
        int startIdx = 0;
        string joltageDigits;
        for (int i = 0; i < 12; i++) {
            // For each battery we search the maximum in a substring that ends
            // at the latest possible battery where we still have enough batteries
            // following to choose 12 batteries in total
            int substr_length = l - startIdx - (11 - i);
            MaxResult r = findMaxDigit(line.substr(startIdx, substr_length));
            // r.index is relative to the substr we constructed above
            int absolute_idx = startIdx + r.index;
            startIdx = absolute_idx + 1;
            joltageDigits += line[absolute_idx];
        }
        long int bank_joltage = stol(joltageDigits);
        cout << line << "   " << bank_joltage << "\n";
        total_joltage += bank_joltage;
    }
    cout << "Total joltage: " << total_joltage << "\n";
}
#include <string>
#include <vector>
#include <fstream>
#include <iostream>

using namespace std;

int main() {
    ifstream InputFile("../input");
    string line;
    vector<string> lines;
    while (getline(InputFile, line)) {
        lines.push_back(line);
    }

    int total_joltage = 0;
    for (string line: lines) {
        int ci = 0;
        int max_val = -1;
        int max_idx;
        for (char c: line) {
            // Use the fact that chars are just bytes; C++ automatically converts this result to int
            int digit = c - '0';  
            // Find largest digit excluding the last digit (because we need two)
            if (digit > max_val && ci < line.length() - 1) {
                max_val = digit;
                max_idx = ci;
            }
            ci++;
        }
        // Now do the same again, but starting behind the maximum we found
        int max_second_val = -1;
        for (int ci = max_idx + 1; ci < line.length(); ci++) {
            int digit = line[ci] - '0';
            if (digit > max_second_val) {
                max_second_val = digit;
            }
        }
        int line_result = 10 * max_val + max_second_val;
        cout << line << "   " << line_result << "\n";
        total_joltage += line_result;
    }
    cout << "Total joltage: " << total_joltage << "\n";
}
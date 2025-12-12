#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

int mod100(int x) {
    if (x < 0) {
        x = 100 - (-x % 100);
    } 
    x = x % 100;
    return x;
}

int main() {
    string line;
    ifstream InputFile("../input");
    vector<string> lines;
    while (getline(InputFile, line)) {
        lines.push_back(line);
    }
    InputFile.close(); 

    // Count how often we pass zero
    int zeroCounter = 0;
    int dial = 50;
    int dialBefore = dial;

    for (string line: lines) {
        // Parse direction and magnitude
        bool left = line[0] == 'L';
        string numberString = line.substr(1, line.length() - 1);
        int number = stoi(numberString);

        // Add the amount of times we pass zero because the offset
        // is a multiple of 100
        zeroCounter += number / 100;

        // Remove the "hundreds" out of the number
        number = mod100(number);
        if (left) {
            number *= -1;
        }

        // Apply the remaining offset
        dial += number;
        // Check for another zero pass
        if ((dial <= 0 && dialBefore > 0) || dial > 99) {
            zeroCounter++;
        }
        dial = mod100(dial);
        cout << "Dial: " << dial << "\n";
        dialBefore = dial;
    }
    cout << zeroCounter << "\n";
}
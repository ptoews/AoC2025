#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string line;
    ifstream InputFile("../input");
    vector<string> lines;
    while (getline(InputFile, line)) {
        lines.push_back(line);
    }
    InputFile.close(); 

    // Counts how often we reach zero
    int zeroCounter = 0;
    // The current dial position
    int dial = 50;

    for (string line: lines) {
        // Parse direction and magnitude
        bool left = line[0] == 'L';
        string numberString = line.substr(1, line.length() - 1);
        int number = stoi(numberString);
        if (left) {
            number *= -1;
        }
        cout << line << ": " << number << "\n";

        // Update dial
        dial += number;
        if (dial < 0) {
            // C++'s modulo operator returns negative numbers unchanged;
            // so we have to work around it
            dial = 100 - (-dial % 100);
        } 
        // We apply modulo here even for the negative case
        // (for the case dial == 100 after above calculation)
        dial = dial % 100;
        cout << "Dial: " << dial << "\n";
        if (dial == 0) {
            zeroCounter++;
        }
    }
    cout << zeroCounter << "\n";
}
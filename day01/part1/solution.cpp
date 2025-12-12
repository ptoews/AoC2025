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
    int dial = 50;

    for (string line: lines) {
        bool left = line[0] == 'L';
        string numberString = line.substr(1, line.length() - 1);
        int number = stoi(numberString);
        if (left) {
            number *= -1;
        }
        cout << line << ": " << number << "\n";
        dial += number;
        if (dial < 0) {
            dial = 100 - (-dial % 100);
        } 
        dial = dial % 100;
        cout << "Dial: " << dial << "\n";
        if (dial == 0) {
            zeroCounter++;
        }
    }
    cout << zeroCounter << "\n";
}
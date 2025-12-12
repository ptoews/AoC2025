#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

struct Range {
    long int a;
    long int b;
};

vector<Range> readRanges() {
    // Parse input file
    string line;
    ifstream InputFile("../input");
    getline (InputFile, line);

    vector<Range> ranges;
    string currentNumber;
    Range currentRange;

    for (char c : line) {
        if (c == '-') {
            cout << currentNumber << "\n";
            currentRange.a = stol(currentNumber);
            currentNumber = "";
        } else if (c == ',')
        {
            cout << currentNumber << "\n";
            currentRange.b = stol(currentNumber);
            currentNumber = "";
            ranges.push_back(currentRange);
        } else {
            currentNumber += c;
        }
        
    }
    for (auto range : ranges) {
        cout << range.a << "-" << range.b << "\n";
    }
    return ranges;
}

/**
 * Checks if s is a repetition of el
 */
bool isRepetition(string s, string el) {
    if (s.length() == 0) {
        return true;
    }
    int l = el.length();
    return s.substr(0, l) == el && isRepetition(s.substr(l), el);
}

bool isInvalid(string sid) {
    // Try all substrings from length 1 to the half of the total length
    for (int l = 1; l <= sid.length() / 2; l++) {
        if (isRepetition(sid.substr(l), sid.substr(0, l))) {
            return true;
        }
    }
    return false;
}

int main() {
    auto ranges = readRanges();

    int invalidCount = 0;
    long int invalidSum = 0;

    for (auto range: ranges) {
        for (long int id = range.a; id <= range.b; id++) {
            string sid = to_string(id);
            if (isInvalid(sid)) {
                cout << "INVALID: " << sid << "\n";
                invalidCount++;
                invalidSum += id;
            }
        }
    }

    cout << "Total invalid: " << invalidCount << "\n";
    cout << "Sum of invalid: " << invalidSum << "\n";
}
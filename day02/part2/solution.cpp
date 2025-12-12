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
    // Create a text string, which is used to output the text file
    string myText;

    // Read from the text file
    ifstream MyReadFile("../input");

    getline (MyReadFile, myText);

    vector<Range> ranges;
    string currentNumber;
    Range currentRange;

    for (char c : myText) {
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

// Checks if s is a repetition of el
bool checkEl(string s, string el) {
    if (s.length() == 0) {
        return true;
    }
    int l = el.length();
    return s.substr(0, l) == el && checkEl(s.substr(l), el);
}

bool check(string sid) {
    for (int l = 1; l <= sid.length() / 2; l++) {
        if (checkEl(sid.substr(l), sid.substr(0, l))) {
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
            if (check(sid)) {
                cout << "INVALID: " << sid << "\n";
                invalidCount++;
                invalidSum += id;
            }
        }
    }

    cout << "Total invalid: " << invalidCount << "\n";
    cout << "Sum of invalid: " << invalidSum << "\n";
}
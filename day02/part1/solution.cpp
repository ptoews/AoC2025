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

int main() {
    auto ranges = readRanges();

    int invalidCount = 0;
    long int invalidSum = 0;

    for (auto range: ranges) {
        for (long int id = range.a; id <= range.b; id++) {
            string sid = to_string(id);
            if (sid.length() % 2 == 0) {
                // cout << "sid: " << sid;
                string p1 = sid.substr(0, sid.length() / 2);
                // cout << " | " << "p1: " << p1;
                string p2 = sid.substr(sid.length() / 2, sid.length() / 2);
                // cout << " | " << "p2: " << p2 << "\n"; 
                if (p1 == p2) {
                    cout << "INVALID: " << sid << "\n";
                    invalidCount++;
                    invalidSum += id;
                }
            }
        }
    }

    cout << "Total invalid: " << invalidCount << "\n";
    cout << "Sum of invalid: " << invalidSum << "\n";
}
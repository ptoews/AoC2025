#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

class Range {
    public:
        long int a;
        long int b;

        static Range fromString(string s) {
            Range range;
            string currentNumber;
            for (char c : s) {
                if (c == '-') {
                    range.a = stol(currentNumber);
                    currentNumber = "";
                } else {
                    currentNumber += c;
                }
            }
            range.b = stol(currentNumber);
            return range;
        }

        bool contains(long int x) {
            return (a <= x) && (x <= b);
        }
};

int main() {
    ifstream InputFile("../input");
    string line;
    vector<Range> freshRanges;
    vector<long int>availableIds;
    bool foundBlank = false;
    while (getline(InputFile, line)) {
        if (line == "") {
            foundBlank = true;
            continue;
        }
        // Parse line depending on whether we have seen the blank line
        // separating fresh ranges and available ids
        if (!foundBlank) {
            freshRanges.push_back(Range::fromString(line));
        } else {
            availableIds.push_back(stol(line));
        }
    }

    int freshCount = 0;
    for (auto availableId: availableIds)  {
        for (Range range: freshRanges) {
            if (range.contains(availableId)) {
                freshCount++;
                break;
            }
        }
    }

    cout << "Fresh: " << freshCount << "\n";
}
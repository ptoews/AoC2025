#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <set>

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
        bool contains(Range otherRange) {
            return contains(otherRange.a) && contains(otherRange.b);
        }
};

void printRanges(vector<Range> ranges) {
    for (Range range: ranges) {
        cout << range.a << "-" << range.b << "\n";
    }
}

vector<Range> compactRanges(vector<Range> ranges) {
    vector<Range> compactedRanges;
    for (Range range: ranges) {
        bool rangeHandled = false;
        for (Range& compactedRange: compactedRanges) {
            if (compactedRange.contains(range)) {
                // Already fully contained, skip
                rangeHandled = true;
                break;
            }
            if (compactedRange.contains(range.a)) {
                // left part of range overlaps, extend compacted range
                compactedRange.b = range.b;
                rangeHandled = true;
                break;
            }
            if (compactedRange.contains(range.b)) {
                // right part of range overlaps, extend compacted range
                compactedRange.a = range.a;
                rangeHandled = true;
                break;
            }
            if (range.contains(compactedRange)) {
                // compacted range is contained within new range;
                // extend in both directions
                compactedRange.a = range.a;
                compactedRange.b = range.b;
                rangeHandled = true;
                break;
            }
        }
        if (!rangeHandled) {
            // No overlap was found, so we add the range as a new one
            compactedRanges.push_back(range);
        }
    }
    // cout << "Ranges:" << "\n";
    // printRanges(compactedRanges);
    return compactedRanges;
}

long int countRangesLength(vector<Range> ranges) {
    long int sum = 0;
    for (Range range: ranges) {
        sum += range.b - range.a + 1;
    }
    return sum;
}

int main() {
    ifstream InputFile("../input");
    string line;
    vector<Range> freshRanges;
    while (getline(InputFile, line)) {
        if (line == "") {
            break;
        }
        freshRanges.push_back(Range::fromString(line));
    }
    
    vector<Range> compactedRanges = compactRanges(freshRanges);
    while (true) {
        int sizeBefore = compactedRanges.size();
        cout << "Size: " << sizeBefore << "\n";
        compactedRanges = compactRanges(compactedRanges);
        // Terminate when the count of ranges doesn't change anymore
        if (compactedRanges.size() == sizeBefore) {
            break;
        }
    }

    cout << "Fresh: " << countRangesLength(compactedRanges) << "\n";
}
#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

template<typename T> using Grid = vector<vector<T>>;

int main() {
    ifstream InputFile("../input");
    string line;
    Grid<string> content;
    int maxCol = -1;
    while(getline(InputFile, line)) {
        vector<string> row;
        string currentStr;
        for (char c: line) {
            if (c == ' ') {
                if (currentStr == "") {
                    // Ignore if we have multiple spaces
                    continue;
                }
                row.push_back(currentStr);
                currentStr = "";
            } else {
                currentStr += c;
            }
        }
        if (currentStr != "") {
            row.push_back(currentStr);
        }
        content.push_back(row);
        cout << "Cols: " << row.size() << "\n";
        maxCol = max(maxCol, (int)row.size());
    }

    long int totalSum = 0;
    for (int j = 0; j < maxCol; j++) {
        // Retrieve operator to use
        string op = content[content.size() - 1][j];
        long int accumulator;
        if (op == "+") {
            accumulator = 0;
        } else if (op == "*") {
            accumulator = 1;
        }
        for (int i = 0; i < content.size() - 1; i++) {
            if (op == "+") {
                accumulator += stol(content[i][j]);
            } else if (op == "*") {
                accumulator *= stol(content[i][j]);
            }
        }
        totalSum += accumulator;
    }
    cout << "Total sum: " << totalSum << "\n";
}
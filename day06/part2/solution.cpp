#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

template<typename T> using Grid = vector<vector<T>>;

long int accumulate(vector<int> numbers, char op) {
    long int accumulator;
    if (op == '+') {
        accumulator = 0;
    } else if (op == '*') {
        accumulator = 1;
    } else {
        throw invalid_argument("Invalid op: " + op);
    }
    for (int number: numbers) {
        if (op == '+') {
            accumulator += number;
        } else if (op == '*') {
            accumulator *= number;
        }
    }
    return accumulator;
}

int main() {
    ifstream InputFile("../input");
    string line;
    Grid<char> content;
    int maxCol = -1;
    while(getline(InputFile, line)) {
        vector<char> row;
        for (char c: line) {
            row.push_back(c);
        }
        // Add empty column at the end for the detection algorithm below
        row.push_back(' ');
        content.push_back(row);
        cout << "Cols: " << row.size() << "\n";
        maxCol = max(maxCol, (int)row.size());
    }

    // Find column separators
    long int totalSum = 0;
    Grid<int> numbers;
    int colStart = 0;
    for (int j = 0; j < maxCol; j++) {
        bool foundEntry = false;
        for (int i = 0; i < content.size(); i++) {
            if (content[i][j] != ' ') {
                foundEntry = true;
                break;
            }
        }
        if (!foundEntry) {
            // We finished collecting a column group
            vector<int> group;
            for (int k = colStart; k < j; k++) {
                string currentStr;
                for (int i = 0; i < content.size() - 1; i++) {
                    currentStr += content[i][k];
                }
                group.push_back(stoi(currentStr));
                cout << currentStr << ",";
            }
            char op = content[content.size() - 1][colStart];
            cout << op << "\n";
            totalSum += accumulate(group, op);
            colStart = j + 1;
        }
    }

    cout << "Total sum: " << totalSum << "\n";
}
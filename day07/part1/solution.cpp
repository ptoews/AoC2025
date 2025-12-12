#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

typedef vector<vector<char>> Grid;

int findStartIdx(vector<char> row) {
    for (int i = 0; i < row.size(); i++) {
        if (row[i] == 'S') {
            return i;
        }
    }
    return -1;
}

int main() {
    ifstream InputFile("../input");
    string line;
    Grid grid;
    while(getline(InputFile, line)) {
        vector<char> row;
        for (char c: line) {
            row.push_back(c);
        }
        grid.push_back(row);
    }

    // Set initial ray
    grid.at(1).at(findStartIdx(grid[0])) = '|';

    int nSplits = 0;
    // i always points at the next row of beams
    for(int i = 2; i < grid.size(); i+=2) {
        for (int j = 0; j < grid.at(i).size(); j++) {
            if (grid.at(i).at(j) == '^' && grid.at(i - 1).at(j) == '|') {
                // Split beam
                grid.at(i + 1).at(j - 1) = '|';
                grid.at(i + 1).at(j + 1) = '|';
                nSplits++;
            } else if (grid.at(i - 1).at(j) == '|') {
                // Extend beam
                grid.at(i + 1).at(j) = '|';
            }
        }
    }
    for (vector<char> row: grid) {
        for (char c: row) {
            cout << c;
        }
        cout << "\n";
    }
    cout << "nSplits: " << nSplits << "\n";
}
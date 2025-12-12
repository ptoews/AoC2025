#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;


template<typename T> using Grid = vector<vector<T>>;

/**
 * Adds padding of width 1 and the given value around the grid.
 */
template <typename T> void addPadding(Grid<T>& grid, T value) {
    int width = grid.at(0).size();
    for (vector<T>& row: grid) {
        row.insert(row.begin(), value);
        row.insert(row.end(), value);
    }
    grid.insert(grid.begin(), vector<T>(width + 2, value));
    grid.insert(grid.end(), vector<T>(width + 2, value));
}

template <typename T> void printGrid(Grid<T> grid, int windowSize) {
    for (int i = 0; i < windowSize; i++) {
        for (int j = 0; j < windowSize; j++) {
            cout << grid.at(i).at(j);
        }
        cout << "\n";
    }
}

int countSuccessivelyAccessibleRolls(Grid<bool> grid) {
    int nAccessible = 0;
    int nRemoved = 0;
    do {
        nRemoved = 0;
        // Iterate over all grid cells
        for (int i = 1; i < grid.size() - 1; i++) {
            for (int j = 1; j < grid.at(0).size() - 1; j++) {
                if (!grid.at(i).at(j)) {
                    // No roll, we don't care
                    continue;
                }
                int nFree = 0;
                // Iterate over all neighboring cells
                for (int di = -1; di <= 1; di++) {
                    for (int dj = -1; dj <= 1; dj++) {
                        if (!grid.at(i + di).at(j + dj)) {
                            nFree++;
                        }
                    }
                }
                if (nFree > 4) {
                    nAccessible++;
                    // Remove roll from this cell
                    grid.at(i).at(j) = false;
                    nRemoved++;
                }
            }
        }
    } while(nRemoved > 0);
    return nAccessible;
}


int main() {
    ifstream InputFile("../input");
    string line;
    Grid<bool> grid;
    int rowIdx = 0;
    while(getline(InputFile, line)) {
        vector<bool> row;
        for (char c: line) {
            row.push_back(c == '@');
        }
        grid.push_back(row);
    }
    cout << grid[1][1] << "\n";

    printGrid(grid, 5);
    addPadding(grid, false);
    printGrid(grid, 5);

    cout << "Accessible rolls: " << countSuccessivelyAccessibleRolls(grid) << "\n";
}
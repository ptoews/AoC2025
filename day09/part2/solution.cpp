#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <queue>
#include <array>
#include <functional>

using namespace std;

typedef pair<int, int> Tile;
typedef vector<vector<char>> Grid;


void printGrid(Grid grid) {
    for (vector<char> row: grid) {
        for (char c: row) {
            cout << c;
        }
        cout << "\n";
    }
}

/**
 *  Helper function to iterate through consecutive pairs of corners
 * and apply a function to all the tiles on the line between them.
 * 
 * If func returns false, the processing is aborted early.
 * 
 * Returns false if func caused an early abort, true otherwise.
 */
bool processEdges(vector<Tile>& corners, function<bool(int, int)> func) {
    for (int idx = 0; idx < corners.size(); idx++) {
        Tile c1 = corners[idx];
        Tile c2 = corners[(idx + 1) % corners.size()]; // Wraps around to first

        // Iterate through all tiles between the two corners 
        // Only one of these loops will have multiple iterations
        // since corners are in the same row or column
        for (int i = min(c1.first, c2.first); i <= max(c1.first, c2.first); i++) {
            for (int j = min(c1.second, c2.second); j <= max(c1.second, c2.second); j++) {
                if (!func(i, j)) {
                    return false;
                }
            }
        }
    }
    return true;
}

Grid buildGrid(vector<Tile> corners) {
    // Find max coords
    int maxI = -1, maxJ = -1;
    for (Tile corner: corners) {
        maxI = max(maxI, corner.first);
        maxJ = max(maxJ, corner.second);
    }

    // Create empty grid
    vector<char> row(maxJ + 1, '.');
    Grid grid(maxI + 1, row);
    cout << grid.size() << "," << grid.at(0).size() << "\n";

    // Fill green edge tiles first
    processEdges(corners, [&grid](int i, int j) {
        grid.at(i).at(j) = 'X';
        return true;
    });
    // Fill red corner tiles
    for (Tile corner: corners) {
        grid.at(corner.first).at(corner.second) = '#';
    }
    return grid;
}

void floodFill(Grid& grid, Tile seed) {
    // We can't do it recursively as the grid is too big which causes
    // a stack overflow
    queue<Tile> tilesToFill;
    grid.at(seed.first).at(seed.second) = 'X';
    tilesToFill.push(seed);
    while (!tilesToFill.empty()) {
        Tile tile = tilesToFill.front();
        tilesToFill.pop();
        // Iterate over four neighboring tiles
        for (pair<int, int> d: {pair(-1, 0), pair(0, 1), pair(1, 0), pair(0, -1)}) {
            Tile tileToFill = pair(tile.first + d.first, tile.second + d.second);
            // Check if neighbor tile is within grid limits
            if (tileToFill.first >= 0 && tileToFill.first < grid.size()) {
                if (tileToFill.second >= 0 && tileToFill.second < grid.at(tileToFill.first).size()) {
                    // cout << "Filling " << tileToFill.first << "," << tileToFill.second << "\n";
                    char& tile = grid.at(tileToFill.first).at(tileToFill.second);
                    if (tile == '.') {
                        // cout << "Filling " << tileToFill.first << "," << tileToFill.second << "\n";
                        tile = 'X';
                        // printGrid(grid);
                        tilesToFill.push(tileToFill);
                    } 
                }
            }
        }
    }
}

bool isRectangleValid(Grid& grid, Tile c1, Tile c2) {
    vector<Tile> corners = {c1, Tile(c1.first, c2.second), c2, Tile(c2.first, c1.second)};
    // We only need to check along the edges, since there are no holes in the colored tiles
    bool allTilesColored = processEdges(corners, [&grid](int i, int j) {
        if (grid.at(i).at(j) == '.') {
            return false;
        }
        return true;
    });
    return allTilesColored;
}



int main() {
    ifstream InputFile("../input");
    string line;
    vector<pair<int, int>> corners;
    while(getline(InputFile, line)) {
        pair<int, int> corner;
        string temp;
        for (char c: line) {
            if (c == ',') {
                // We inverse order here to have row,col pairs
                corner.second = stoi(temp);
                temp = "";
            } else {
                temp += c;
            }
        }
        corner.first = stoi(temp);
        corners.push_back(corner);
    }

    Grid grid = buildGrid(corners);
    cout << "Built grid\n";
    // printGrid(grid);
    // We need to set the initial fill tile to a tile within the shape;
    // As it's hard to find out where inside and outside are just from the edges,
    // we just guess for the purpose of this puzzle
    floodFill(grid, pair(corners.at(0).first + 1, corners.at(0).second - 1));
    cout << "Filled grid\n";
    //printGrid(grid);

    long int largestArea = 0;
    int i = 0;
    for (pair<int, int> c1: corners) {
        for (pair<int, int> c2: corners) {
            long int area = (((long int)abs(c1.first - c2.first) + 1)) * (abs(c1.second - c2.second) + 1);
            if (area > largestArea && isRectangleValid(grid, c1, c2)) {
                largestArea = area;
            }
        }
        cout << ++i << "/" << corners.size() << "\n";
    }
    cout << "Largest area: " << largestArea << "\n";
}
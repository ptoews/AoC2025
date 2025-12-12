#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>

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

class BeamExplorer {
    private:
        map<tuple<int, int>, long int> cache;

    public:
        /**
         * param i: row of the currently explored beam
         * param j: col of the currently explored beam
         */
        long int exploreBeams(Grid grid, int i, int j) {
            tuple pos = make_tuple(i, j);
            if (cache.count(pos)) {
                // cout << "Using cache at " << i << ", " << j << "\n";
                return cache.at(pos);
            }
            if (i >= grid.size() - 1) {
                // Reached bottom of the grid, finished one timeline
                return 1;
            }
            long int timelineCount = 0;
            if (grid.at(i + 1).at(j) == '^') {
                timelineCount += exploreBeams(grid, i + 2, j - 1);
                timelineCount += exploreBeams(grid, i + 2, j + 1);
            } else {
                timelineCount += exploreBeams(grid, i + 2, j);
            }
            // cout << "Caching" << "\n";
            cache[pos] = timelineCount;
            return timelineCount;
        }
};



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

    BeamExplorer beamExplorer;
    long int nTimelines = beamExplorer.exploreBeams(grid, 1, findStartIdx(grid.at(0)));

    cout << "Timelines: " << nTimelines << "\n";
}
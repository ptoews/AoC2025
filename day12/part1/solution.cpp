#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

// Hardcoded number of cells needed for each present
const int presentArea[6] = {7, 7, 6, 7, 5, 7};

struct Region {
    int width, height;
    vector<int> presentCounts;

    int area() {
        return width * height;
    }
};

void printRegion(Region region) {
    cout << region.width << "x" << region.height << ": ";
    for (int c: region.presentCounts) {
        cout << c << ", ";
    }
    cout << "\n";
}

int main() {
    ifstream InputFile("../input");
    string line;
    vector<Region> regions;
    while(getline(InputFile, line)) {
        if (line.length() < 5) {
            continue;
        }
        Region region;
        int s = line.find(':');
        string dim = line.substr(0, s);
        string counts = line.substr(s + 2, line.length() - (s+2));
        region.width = stoi(string{dim[0]} + dim[1]);
        region.height = stoi(string{dim[3]} + dim[4]);
        for (int i = 0; i < 6; i++) {
            int presentCount = stoi(string{counts[i*3]} + counts[i*3+1]);
            region.presentCounts.push_back(presentCount);
        }
        regions.push_back(region);
    }

    int nFitting = 0;
    int nNotFitting = 0;
    int nUnsure = 0;
    for (Region region: regions) {
        int minArea = 0;
        int maxArea = 0;
        for (int presentIdx = 0; presentIdx < region.presentCounts.size(); presentIdx++) {
            // Lower limit: Each grid cell can be filled
            minArea += region.presentCounts.at(presentIdx) * presentArea[presentIdx];
            // Upper limit: No overlap is possible between shapes
            maxArea += region.presentCounts.at(presentIdx) * 9;
        }
        if (region.area() < minArea) {
            nNotFitting++;
        } else if (region.area() >= maxArea) {
            nFitting++;
        } else {
            nUnsure++;
            printRegion(region);
            cout << "minArea: " << minArea << ", ";
            cout << "maxArea: " << maxArea << ", ";
            cout << "region area: " << region.area() << "\n";
        }        
    }
    cout << "nFitting: " << nFitting << "\n";
    cout << "nNotFitting: " << nNotFitting << "\n";
    cout << "nUnsure: " << nUnsure << "\n";
}
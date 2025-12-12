#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;



int main() {
    ifstream InputFile("../input");
    string line;
    vector<pair<int, int>> corners;
    while(getline(InputFile, line)) {
        pair<int, int> corner;
        string temp;
        for (char c: line) {
            if (c == ',') {
                corner.first = stoi(temp);
                temp = "";
            } else {
                temp += c;
            }
        }
        corner.second = stoi(temp);
        corners.push_back(corner);
    }

    long int largestArea = 0;
    // Try all corner combinations (could be optimized)
    for (pair<int, int> c1: corners) {
        for (pair<int, int> c2: corners) {
            long int area = (((long int)abs(c1.first - c2.first) + 1)) * (abs(c1.second - c2.second) + 1);
            if (area > largestArea) {
                largestArea = area;
            }
        }
    }
    cout << "Largest area: " << largestArea << "\n";
}
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <math.h>
#include <set>
#include <algorithm>
#include <map>

using namespace std;

/**
 * Point in 3D space.
 * Operators are defined such that this struct can be used in an std::set.
 */
struct Point {
    int x, y, z;

    bool operator<(const Point& other) const {
        return std::tie(x, y, z) < std::tie(other.x, other.y, other.z);
    }

    bool operator==(const Point& other) const {
        return std::tie(x, y, z) == std::tie(other.x, other.y, other.z);
    }

    string toString() {
        return "Point(" + to_string(x) + ", " + to_string(y) + ", " + to_string(z) + ")";
    }
};

float distance(Point p1, Point p2) {
    return sqrt(
        pow(p1.x - p2.x, 2) +
        pow(p1.y - p2.y, 2) +
        pow(p1.z - p2.z, 2)
    );
}

set<Point>* findCircuit(vector<set<Point>>& circuits, Point junctionBox) {
    for (set<Point>& circuit: circuits) {
        if (circuit.count(junctionBox)) {
            return &circuit;
        }
    }
    return NULL;
}

bool compareSize(set<Point> a, set<Point> b) {
    return a.size() > b.size();
}

map<float, pair<Point, Point>> calculateAndSortDistances(vector<Point> points) {
    map<float, pair<Point, Point>> distancesToPoints;
    for (Point p1: points) {
        for (Point p2: points) {
            if (p1 == p2) {
                continue;
            }
            float dist = distance(p1, p2);
            distancesToPoints[dist] = pair(p1, p2);
        }
    }
    return distancesToPoints;
}

int main() {
    ifstream InputFile("../input");
    string line;
    vector<Point> points;
    while(getline(InputFile, line)) {
        vector<int> numbers;
        string temp;
        for (char c: line) {
            if (c == ',') {
                numbers.push_back(stoi(temp));
                temp = "";
            } else {
                temp += c;
            }
        }
        numbers.push_back(stoi(temp));
        Point point;
        point.x = numbers.at(0);
        point.y = numbers.at(1);
        point.z = numbers.at(2);
        points.push_back(point);
    }

    map<float, pair<Point, Point>> sortedPoints = calculateAndSortDistances(points);

    vector<set<Point>> circuits;
    int i = 0;
    for (auto currentPair: sortedPoints) {
        cout << "We are at " << circuits.size() << " circuits.\n";
        Point p1 = currentPair.second.first;
        Point p2 = currentPair.second.second;
        cout << "p1: " << p1.toString() << ", p2: " << p2.toString() << " with dist " << currentPair.first << "\n";

        set<Point>* circuitP1 = findCircuit(circuits, p1);
        set<Point>* circuitP2 = findCircuit(circuits, p2);
        cout << "P1 in circuit: " << circuitP1 << "\n";
        cout << "P2 in circuit: " << circuitP2 << "\n";

        if (circuitP1 == circuitP2) {
            if (circuitP1 == NULL) {
                set<Point> newCircuit;
                newCircuit.insert(p1);
                newCircuit.insert(p2);
                circuits.push_back(newCircuit);
            } else {
                // Nothing to do, points are already in same circuit
            }
        } else if (circuitP1 == NULL && circuitP2 != NULL) {
            circuitP2->insert(p1);
        } else if (circuitP1 != NULL && circuitP2 == NULL) {
            circuitP1->insert(p2);
        } else {
            // In this case both points are in different circuits; merge them
            cout << "Merging circuits with " << circuitP1->size() << " and " << circuitP2->size() << " junction boxes\n";
            for (Point p: *circuitP2) {
                circuitP1->insert(p);
            }
            circuits.erase(find(circuits.begin(), circuits.end(), *circuitP2));
        }
        i++;
        if (i == 1000) {
            break;
        }
    }

    sort(circuits.begin(), circuits.end(), compareSize);
    long int acc = 1;
    for (int i = 0; i < 3; i++) {
        int n = circuits.at(i).size();
        cout << n << "\n";
        acc *= n;
    }
    cout << "Result: " << acc << "\n";
}
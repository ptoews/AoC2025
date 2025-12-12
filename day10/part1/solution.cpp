#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <set>

using namespace std;

struct MachineDescription {
    int target;
    vector<int> buttons;
    vector<int> joltages;
};

void printMachineDescription(MachineDescription machineDescription) {
    cout << "#" << machineDescription.target << "; ";
    cout << "(";
    for (int button: machineDescription.buttons) {
        cout << button << ",";
    }
    cout << ") ";
    cout << "{";
    for (int j: machineDescription.joltages) {
        cout << j << ", ";
    }
    cout << "}\n";
}

vector<MachineDescription> parseFile(string path) {
    ifstream InputFile(path);
    string line;
    string temp;
    vector<MachineDescription> machineDescriptions;
    while(getline(InputFile, line)) {
        MachineDescription machineDescription;
        for (char c: line) {
            if(c == ']') {
                int target = 0;
                // Convert to binary representation
                for (int i = 0; i < temp.size(); i++) {
                    if (temp[i] == '#') {
                        // We interpret it as LSB to align with the following
                        // button indexes that start from left
                        target += 1 << i;
                    }
                }
                machineDescription.target = target;
                temp = "";
            } else if (c == ')') {
                vector<int> buttonIdxs;
                for (char cb: temp) {
                    if (cb == ',') {
                        continue;
                    } else {
                        buttonIdxs.push_back(cb - '0');
                    }
                }
                // Convert list of indexes to binary representation
                int button = 0;
                for (int lightIdx: buttonIdxs) {
                    button += 1 << lightIdx;
                }
                machineDescription.buttons.push_back(button);
                temp = "";
            } else if(c == '}') {
                string curNumberStr;
                for (char cj: temp) {
                    if (cj == ',') {
                        machineDescription.joltages.push_back(stoi(curNumberStr));
                        curNumberStr = "";
                    } else {
                        curNumberStr += cj;
                    }
                }
                machineDescription.joltages.push_back(stoi(curNumberStr));
                temp = "";
            } else if(set<char>{' ', '(', '[', '{'}.count(c)) {
                continue;
            } else {
                temp += c;
            }
        }
        printMachineDescription(machineDescription);
        machineDescriptions.push_back(machineDescription);
    }
    return machineDescriptions;
}

int searchButtonPresses(MachineDescription machineDescription) {
    // First dimension is count of presses, second is the reachable states
    // with that many presses
    vector<vector<int>> buttonPresses;
    buttonPresses.push_back(machineDescription.buttons);
    set<int> reachedStates(machineDescription.buttons.begin(), machineDescription.buttons.end());
    int currentDepth = 0;
    while(true) {
        buttonPresses.push_back(vector<int>());
        for (int state: buttonPresses.at(currentDepth)) {
            if (state == machineDescription.target) {
                return currentDepth + 1;
            }
            // Try all buttons from here
            for (int buttonPress: machineDescription.buttons) {
                int newState = state ^ buttonPress;
                if (!reachedStates.count(newState)) {
                    buttonPresses.at(currentDepth + 1).push_back(newState);
                    reachedStates.insert(newState);
                }
            }
        }
        currentDepth += 1;
    }
}

int main() {
    vector<MachineDescription> machineDescriptions = parseFile("../input");
    long int totalPresses = 0;
    for (MachineDescription machineDescription: machineDescriptions) {
        int presses = searchButtonPresses(machineDescription);
        cout << presses << "\n";
        totalPresses += presses;
    }
    cout << totalPresses << "\n";
}
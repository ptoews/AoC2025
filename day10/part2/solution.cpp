#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <set>
#include <queue>
#include <map>
#include <limits.h>
#include <algorithm>

#include <z3++.h>


using namespace std;

typedef vector<int> State;


struct MachineDescription {
    int target;
    vector<vector<int>> buttons;
    vector<int> joltages;
};

string to_string(vector<int> v) {
    string s;
    for (int i: v) {
        s += to_string(i) + ",";
    }
    return s;
}

void printMachineDescription(MachineDescription machineDescription) {
    cout << "#" << machineDescription.target << "; ";
    for (vector<int> button: machineDescription.buttons) {
        cout << "(" << to_string(button) << ") ";
    }
    cout << "{";
    for (int j: machineDescription.joltages) {
        cout << j << ", ";
    }
    cout << "}\n";
}

// This allows to access the underlying container of a priority queue
// Taken from https://stackoverflow.com/a/29325258/31968020
template <class ADAPTER>
typename ADAPTER::container_type & get_container (ADAPTER &a)
{
    struct hack : ADAPTER {
        static typename ADAPTER::container_type & get (ADAPTER &a) {
            return a.*&hack::c;
        }
    };
    return hack::get(a);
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
                machineDescription.buttons.push_back(buttonIdxs);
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
        // printMachineDescription(machineDescription);
        machineDescriptions.push_back(machineDescription);
    }
    return machineDescriptions;
}


// Attempt 1: BFS with early stopping (takes way too long)
int searchButtonPresses(MachineDescription machineDescription) {
    // First dimension is count of presses, second is the reachable states
    // with that many presses, third is the state as vector of joltage counters
    vector<vector<vector<int>>> buttonPresses;

    // Add initial state (0,...,0)
    buttonPresses.push_back(vector<vector<int>>());
    buttonPresses[0].push_back(vector<int>(machineDescription.joltages.size(), 0));

    set<vector<int>> reachedStates;
    int currentDepth = 0;
    while(true) {
        buttonPresses.push_back(vector<vector<int>>());
        auto nextButtonPresses = buttonPresses.at(currentDepth);
        if (nextButtonPresses.size() == 0) {
            throw runtime_error("No solution found");
        }
        for (const vector<int> state: nextButtonPresses) {
            if (state == machineDescription.joltages) {
                return currentDepth;
            }
            // Try all buttons from here
            for (const vector<int>& button: machineDescription.buttons) {
                vector<int> newState(state);
                for (int i = 0; i < button.size(); i++) {
                    newState[button[i]]++;
                }
                // cout << currentDepth << ": " << to_string(state) << " + " << to_string(button) << " = " << to_string(newState) << "\n";

                // Check if one of the counters is already too large
                bool tooLarge = false;
                for (int i = 0; i < newState.size(); i++) {
                    if (newState[i] > machineDescription.joltages[i]) {
                        tooLarge = true;
                        break;
                    }
                }
                if (tooLarge) {
                    continue;
                }

                if (!reachedStates.count(newState)) {
                    buttonPresses.at(currentDepth + 1).push_back(newState);
                    reachedStates.insert(newState);
                }
            }
        }
        currentDepth += 1;
    }
}


// Attempt 2: A* (still takes way too long)
int searchWithAStar(MachineDescription machineDescription) {
    // This corresponds to the cost function g(x) in A*
    map<State, int> presses;

    // This corresponds to the cost function h(x) in A*
    auto h = [&machineDescription](State s) {
        // Use manhattan distance to target state as heuristic
        // TODO: is this a feasible heuristic? it overestimates the actual cost
        int d = 0;
        for (int i = 0; i < machineDescription.joltages.size(); i++) {
            int di = machineDescription.joltages.at(i) - s.at(i);
            if (di < 0) {
                // Target state not reachable from here
                return INT_MAX;
            }
            d += di;
        }
        return d;
    };

    // This corresponds to the cost function f(x) in A*
    map<State, int> f;

    auto cmp = [&f](State s1, State s2) {
        return f.at(s1) < f.at(s2);
    };

    priority_queue<State, vector<State>, decltype(cmp)> pq(cmp);
    auto pqContainer = get_container(pq);

    State initial = vector<int>(machineDescription.joltages.size(), 0);
    pq.push(initial);
    presses[initial] = 0;
    f[initial] = h(initial);

    while(!pq.empty()) {
        State state = pq.top();
        pq.pop();
        if (state == machineDescription.joltages) {
            return presses.at(state);
        }

        for (vector<int> button: machineDescription.buttons) {
            // cout << "Checking " << to_string(button) << "\n";
            vector<int> newState(state);
            for (int i = 0; i < button.size(); i++) {
                newState.at(button.at(i))++;
            }
            // cout << "new state is: " << to_string(newState);
            int nPressesForNewState = presses.at(state) + 1;
            if (!presses.count(newState) || nPressesForNewState < presses.at(newState)) {
                presses[newState] = nPressesForNewState;
                f[newState] = nPressesForNewState + h(state);
                if (find(pqContainer.begin(), pqContainer.end(), newState) == pqContainer.end()) {
                    pq.push(newState);
                    cout << presses[newState] << "\n";
                }
            }

        }
    }
    throw runtime_error("No solution found");
}


// Attempt 3: Using z3 library to optimize system of linear equations (~300ms total run time)
int optimizeWithZ3(MachineDescription machineDescription) {
    z3::context c;
    z3::optimize opt(c);
    // These vars correspond to how often each button is pressed
    z3::expr_vector vars(c);
    for (int i = 0; i < machineDescription.buttons.size(); i++) {
        z3::expr v = c.int_const((string("x") + to_string(i)).c_str());
        vars.push_back(v);
        opt.add(v >= 0);
    }
    // For each joltage counter we collect the buttons that increment it
    vector<vector<int>> buttonsPerPosition(machineDescription.joltages.size(), vector<int>());
    for (int buttonIdx = 0; buttonIdx < machineDescription.buttons.size(); buttonIdx++) {
        vector<int> button = machineDescription.buttons[buttonIdx];
        // For this button, we iterate over all the positions/counters it increments...
        for (int position: button) {
            // ...and add the index of this button to the vector of buttons that increment this position
            buttonsPerPosition[position].push_back(buttonIdx);
        }
    }
    // Now, we iterate over the positions/counters
    for (int positionIdx = 0; positionIdx < buttonsPerPosition.size(); positionIdx++) {
        // Here we have all the buttons that increment this position
        vector<int> buttons = buttonsPerPosition[positionIdx];
        // We collect all the z3 variables that correspond to these buttons
        z3::expr_vector coeffs(c);
        for (int buttonIdx: buttons) {
            coeffs.push_back(vars[buttonIdx]);
        }
        // We add an equation that the sum of these button presses must be equal to the 
        // required joltage for this position
        opt.add(z3::sum(coeffs) == machineDescription.joltages[positionIdx]);
    }
    z3::expr totalPresses = z3::sum(vars);
    z3::optimize::handle h1 = opt.minimize(totalPresses);
    // cout << "Assertions: " << opt.assertions() << "\n";
    // cout << "Objectives: " << opt.objectives() << "\n";
    if (z3::sat == opt.check()) {
        z3::model m = opt.get_model();
        return m.eval(totalPresses).get_numeral_int();
    }
    throw runtime_error("No solution found");
}

int main() {
    vector<MachineDescription> machineDescriptions = parseFile("../input");
    long int totalPresses = 0;
    for (MachineDescription machineDescription: machineDescriptions) {
        printMachineDescription(machineDescription);
        int presses = optimizeWithZ3(machineDescription);
        cout << presses << "\n";
        totalPresses += presses;
    }
    cout << totalPresses << "\n";
}
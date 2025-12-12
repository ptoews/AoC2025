#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>

using namespace std;


typedef vector<string> Path;

struct Node {
    string name;
    vector<string> in, out;
};

struct PathCount {
    long int withDac = 0;
    long int withFft = 0;
    long int neither = 0;
    long int both = 0;
};

map<string, Node> parseFile(string filepath) {
    ifstream InputFile(filepath);
    string line;
    map<string, Node> nodes;
    while(getline(InputFile, line)) {
        string temp;
        // We use the string name of the node and not a reference here
        // (and everywhere else), because references might become invalid 
        // since the nodes are stored in a std::map that might reallocate 
        // space for its elements
        string sourceNodeName;
        for (char c: line) {
            if (c == ':') {
                if (!nodes.count(temp)) {
                    nodes[temp] = Node();
                }
                sourceNodeName = temp;
                nodes[temp].name = temp;
                temp = "";
            } else if (c == ' ') {
                if (temp.size() > 0) {
                    if (!nodes.count(temp)) {
                        nodes[temp] = Node();
                    }
                    nodes[temp].name = temp;
                    nodes[temp].in.push_back(sourceNodeName);
                    nodes[sourceNodeName].out.push_back(temp);
                    temp = "";
                }
            } else {
                temp += c;
            }
        }
        if (!nodes.count(temp)) {
            nodes[temp] = Node();
        }
        nodes[temp].name = temp;
        nodes[temp].in.push_back(sourceNodeName);
        nodes[sourceNodeName].out.push_back(temp);
    }
    return nodes;
}

class Pathfinder {
    private:
        string dest;
        map<string, Node> nodes;
        map<string, PathCount> memo;

    public:

        Pathfinder(string dest, map<string, Node> nodes) {
            this->dest = dest;
            this->nodes = nodes;
        }

        // Too memory intensive

        // vector<Path> findPaths(string from, Path currentPath) {
        //     currentPath.push_back(from);
        //     if (from == dest) {
        //         return vector<Path>(1, currentPath);
        //     }
        //     if (memo.count(from)) {
        //         return memo.at(from);
        //     }
        //     vector<Path> paths;
        //     for (string n: nodes.at(from).out) {
        //         for (Path p: findPaths(n, currentPath)) {
        //             paths.push_back(p);
        //         }
        //     }
        //     memo[from] = paths;
        //     return paths;
        // }

        PathCount countPaths(string from) {
            if (from == dest) {
                PathCount pc;
                pc.neither = 1;
                return pc;
            }
            if (memo.count(from)) {
                return memo.at(from);
            }
            PathCount totalPc;
            for (string n: nodes.at(from).out) {
                PathCount pc = countPaths(n);
                totalPc.withDac += pc.withDac;
                totalPc.withFft += pc.withFft;
                totalPc.neither += pc.neither;
                totalPc.both += pc.both;
            }
            // Move all paths counts to the field were the respective node
            // is included
            if (from == "dac") {
                totalPc.withDac += totalPc.neither;
                totalPc.neither = 0;
                totalPc.both += totalPc.withFft;
                totalPc.withFft = 0;
            }
            if (from == "fft") {
                totalPc.withFft += totalPc.neither;
                totalPc.neither = 0;
                totalPc.both += totalPc.withDac;
                totalPc.withDac = 0;
            }

            memo[from] = totalPc;

            return totalPc;
        }
};

int main() {
    map<string, Node> nodes = parseFile("../input");
    for (auto m: nodes) {
        Node n = m.second;
        cout << n.name << " -> ";
        for (string on: n.out) {
            cout << on << ", ";
        }
        cout << "\n";
    }
    Pathfinder pf("out", nodes);
    PathCount pc = pf.countPaths("svr");
    cout << "with fft: " << pc.withFft << "\n";
    cout << "with dac: " << pc.withDac << "\n";
    cout << "with both: " << pc.both << "\n";
}
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>

using namespace std;


struct Node {
    string name;
    vector<string> out;
};

int countPaths(Node node, map<string, Node> nodes) {
    int nPaths = 0;
    if (node.name == "out") {
        return 1;
    }
    for (string outName: node.out) {
        Node outNode = nodes.at(outName);
        nPaths += countPaths(outNode, nodes);
    }
    return nPaths;
}

int main() {
    ifstream InputFile("../input");
    string line;
    map<string, Node> nodes;
    while(getline(InputFile, line)) {
        string temp;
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
        nodes[sourceNodeName].out.push_back(temp);
    }

    for (auto m: nodes) {
        Node n = m.second;
        cout << n.name << " -> ";
        for (string on: n.out) {
            cout << on << ", ";
        }
        cout << "\n";
    }

    int nPaths = countPaths(nodes["you"], nodes);
    cout << nPaths << "\n";
}
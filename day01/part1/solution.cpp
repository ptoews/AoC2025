#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

int main() {
    // Create a text string, which is used to output the text file
    string myText;

    // Read from the text file
    ifstream MyReadFile("../input");

    vector<string> lines;

    // Use a while loop together with the getline() function to read the file line by line
    while (getline (MyReadFile, myText)) {
    // Output the text from the file
        lines.push_back(myText);
    }

    // Close the file
    MyReadFile.close(); 

    int zeroCounter = 0;
    int dial = 50;

    for (string line: lines) {
        bool left = line[0] == 'L';
        string numberString = line.substr(1, line.length() - 1);
        int number = stoi(numberString);
        if (left) {
            number *= -1;
        }
        cout << line << ": " << number << "\n";
        dial += number;
        if (dial < 0) {
            dial = 100 - (-dial % 100);
        } 
        dial = dial % 100;
        cout << "Dial: " << dial << "\n";
        if (dial == 0) {
            zeroCounter++;
        }
    }
    cout << zeroCounter << "\n";
}
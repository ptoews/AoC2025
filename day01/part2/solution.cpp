#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

int mod100(int x) {
    if (x < 0) {
        x = 100 - (-x % 100);
    } 
    x = x % 100;
    return x;
}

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
    int dialBefore = dial;

    for (string line: lines) {
        bool left = line[0] == 'L';
        string numberString = line.substr(1, line.length() - 1);
        int number = stoi(numberString);
        zeroCounter += number / 100;
        cout << "Adding " << number / 100 << "\n";
        number = mod100(number);
        if (left) {
            number *= -1;
        }
        cout << line << ": " << number << "\n";
        dial += number;
        if ((dial <= 0 && dialBefore > 0) || dial > 99) {
            zeroCounter++;
            cout << "Adding 1 for out of range" << "\n";
        }
        dial = mod100(dial);
        cout << "Dial: " << dial << "\n";
        dialBefore = dial;
    }
    cout << zeroCounter << "\n";
}
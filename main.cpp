#include <iostream>
#include <string>
#include <fstream>
using namespace std;

// function prototypes
int sum_ascii(string choice);

int main() {
    
    ifstream inputFile("data.txt");
    if (!inputFile.is_open()) {
        cout << "File didn't open." << endl;
        return 1;
    }

    string choice;
    int grandTotal = 0;

    while (inputFile >> choice) {
        grandTotal += sum_ascii(choice);
    }
    inputFile.close();

    cout << "Grand Total: " << grandTotal << endl;

    return 0;
}

// function definition
int sum_ascii(string choice) {
    int sum = 0;

    for (int i = 0; i < choice.length(); i++) {
        char currentChar = choice[i];
        int asciiValue = (int) currentChar;
        sum += asciiValue;
    }
    return sum;
}

/*
These targets are present in the dataset and can be used for testing:
536B9DFC93AF
1DA9D64D02A0
666D109AA22E
E1D2665B21EA
*/
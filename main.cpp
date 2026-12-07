#include <iostream>
#include <string>
#include <fstream>
#include <map>
#include <list>
using namespace std;

// function prototypes
int gen_hash_index(string choice);

int main() {
    // create map to store hash keys and associated strings
    map<int, list<string> > hash_table;

    // open data.txt and verify the file is opened successfully
    ifstream inputFile("data.txt");
    if (!inputFile.is_open()) {
        cout << "File didn't open." << endl;
        return 1;
    }

    string choice;

    // read each string, calculate hash index, insert it into the map
    while (inputFile >> choice) {
        int hashIndex = gen_hash_index(choice);
        hash_table[hashIndex].push_back(choice);
    }
    inputFile.close();

    int menuChoice = 0;

    // display the interactive menu until user decides to exit
    do {
        cout << "===== HASH TABLE MENU =====\n";
        cout << "\n";
        cout << "1. Print first 100 entries.\n";
        cout << "2. Search for a key.\n";
        cout << "3. Add a key.\n";
        cout << "4. Remove a key.\n";
        cout << "5. Modify a key.\n";
        cout << "6. Exit.\n";
        cout << "  > ";
        cin >> menuChoice;

        switch (menuChoice) {
            case 1: {
                int count = 0;

                for (const auto& entry : hash_table) {
                    cout << entry.first << ": ";

                    for (const auto& code : entry.second) {
                        cout << code << " ";
                    }
                    cout << endl;
                    count++;

                    if (count == 100) {
                        break;
                    }
                }
                break;
            }
            case 2: {
                int searchKey;
                cout << "Enter key: ";
                cin >> searchKey;

                auto it = hash_table.find(searchKey);

                if (it != hash_table.end()) {
                    cout << it->first << ": ";

                    for (const auto& code : it->second) {
                        cout << code << endl;
                    }
                    cout << endl;
                } else {
                    cout << "Key not found." << endl;
                    cout << endl;
                }
                break;
            }
            case 3: {
                int newKey;
                string newCode;

                cout << "Enter new key: ";
                cin >> newKey;

                auto it = hash_table.find(newKey);

                if (it == hash_table.end()) {
                    cout << "Enter new string: ";
                    cin >> newCode;

                    hash_table[newKey].push_back(newCode);
                    cout << "New key successfully added." << endl;
                    cout << endl;
                } else {
                    cout << "Key already exists." << endl;
                    cout << endl;
                }
                break;
            }
            case 4: {
                int removeKey;
                cout << "Enter key to remove: ";
                cin >> removeKey;

                auto it = hash_table.find(removeKey);

                if (it != hash_table.end()) {
                    hash_table.erase(it);
                    cout << "Key successfully removed." << endl;
                    cout << endl;
                } else {
                    cout << "Key not found." << endl;
                    cout << endl;
                }
                break;
            }
            case 5: {
                int oldKey;
                int newKey;

                cout << "Enter key to modify: ";
                cin >> oldKey;

                auto it = hash_table.find(oldKey);

                if (it != hash_table.end()) {
                    cout << "Enter replacement key: ";
                    cin >> newKey;

                    auto newIt = hash_table.find(newKey);

                    if (newIt != hash_table.end()) {
                        cout << "Key already exists." << endl;
                        cout << endl;
                    } else {
                        // copy associated strings before removing old key
                        hash_table[newKey] = it->second;
                        hash_table.erase(it);
                        cout << "Key successfully modified." << endl;
                        cout << endl;
                    }
                } else {
                    cout << "Key not found." << endl;
                    cout << endl;
                }
                break;
            }
            case 6: {
                cout << "Exiting Program... Good-bye." << endl;
                break;
            }
            default:
                cout << "Invalid selection. Try again." << endl;
                break;
        }
    } while (menuChoice != 6);

    return 0;
}

// function definition
int gen_hash_index(string choice) {
    int sum = 0;

    for (size_t i = 0; i < choice.length(); i++) {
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
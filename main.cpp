
#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>

using namespace std;

// Append user input to original file
void appendUserInput(const string& filename) {

    ofstream outputFile(filename, ios::app);

    if (!outputFile.is_open()) {
        cerr << "Error opening original file\n";
        return;
    }

    string userInput;

    cout << "\nEnter text to append to the file\n";
    cout << "Type END on a separate line when finished:\n";

    while (true) {
        getline(cin, userInput);

        if (userInput == "END") {
            break;
        }

        outputFile << userInput << '\n';
    }

    outputFile.close();

    cout << "\nText successfully appended\n";
}

// Reverse all characters in original file
void reverseFile(
    const string& inputFilename,
    const string& outputFilename) {

    ifstream inputFile(inputFilename, ios::binary);

    if (!inputFile.is_open()) {
        cerr << "Error opening input file\n";
        return;
    }

    // Read complete original file
    string fileContents(
        (istreambuf_iterator<char>(inputFile)),
        istreambuf_iterator<char>()
    );

    inputFile.close();

    // Reverse every character
    reverse(fileContents.begin(), fileContents.end());

    // Save reversed content to new file
    ofstream outputFile(outputFilename, ios::binary);

    if (!outputFile.is_open()) {
        cerr << "Error creating reversed file\n";
        return;
    }

    outputFile.write(
        fileContents.data(),
        static_cast<streamsize>(fileContents.size())
    );

    outputFile.close();

    cout << "Reversed content successfully saved\n";
}

int main() {

    const string originalFile =
        "CSC450_CT5_mod5.txt";

    const string reversedFile =
        "CSC450-mod5-reverse.txt";

    cout << " CSC450 Module 5 File Reversal Tool\n";

    // Append user input
    appendUserInput(originalFile);

    // Reverse complete original file
    reverseFile(originalFile, reversedFile);

    cout << "\nProcessing complete\n";
    cout << "Original file: " << originalFile << '\n';
    cout << "Reversed file: " << reversedFile << '\n';

    return 0;
}

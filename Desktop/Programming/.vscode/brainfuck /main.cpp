
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <stack>

using namespace std;

void generateInstructions(char ch, string& output) {
    switch (ch) {
        case '+':
            output += "tape[ptr]++;\n";
            break;

        case '-':
            output += "tape[ptr]--;\n";
            break;

        case '>':
            output += "ptr++;\n";
            break;

        case '<':
            output += "ptr--;\n";
            break;

        case '.':
            output += "cout << static_cast<char>(tape[ptr]);\n";
            break;

        case ',':
            output += "tape[ptr] = cin.get();\n";
            break;

        default:
            break;
    }
}

int main() {
    ifstream file("program.bf");

    if (!file.is_open()) {
        cerr << "Error: Could not open file\n";
        return 1;
    }

    stringstream buffer;
    buffer << file.rdbuf();

    string program = buffer.str();
    string generatedCode;

    for (int i = 0; i < program.length(); i++) {
        char instruction = program[i];
        generateInstructions(instruction, generatedCode);
    }

    cout << generatedCode;

    file.close();

    return 0;
}

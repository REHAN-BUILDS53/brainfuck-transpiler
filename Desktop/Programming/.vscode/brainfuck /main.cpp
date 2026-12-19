

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <stack>

using namespace std;

// Matches opening and closing brackets using a stack
bool buildJumpMap(const string& program, vector<int>& jumpMap) {

    stack<int> st;
    jumpMap.assign(program.length(), -1);

    for (int i = 0; i < program.length(); i++) {
        char instruction = program[i];

        if (instruction == '[') {
            st.push(i);
        }
        else if (instruction == ']') {

            if (st.empty()) {
                return false;
            }
            else {
                int openingIndex = st.top();
                st.pop();

                jumpMap[openingIndex] = i;
                jumpMap[i] = openingIndex;
            }
        }
    }

    // Check if any opening brackets are left unmatched
    if (!st.empty()) {
        return false;
    }

    return true;
}

// Converts basic Brainfuck instructions into C++ code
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

    vector<int> jumpMap;

    if (!buildJumpMap(program, jumpMap)) {
        cerr << "Error: Unmatched Brainfuck brackets\n";
        return 1;
    }

    string generatedCode;

    generatedCode += "#include <iostream>\n";
    generatedCode += "#include <vector>\n";
    generatedCode += "using namespace std;\n\n";
    generatedCode += "int main() {\n";
    generatedCode += "vector<unsigned char> tape(30000, 0);\n";
    generatedCode += "int ptr =0 ;\n";
       

       
    for (int i = 0; i < program.length(); i++) {

    char instruction = program[i];

    if (instruction == '[') {
        

        generatedCode += "while (tape[ptr] != 0) {\n";
    }
    else if (instruction == ']') {
        generatedCode += "}\n";
    }
    else {
        generateInstructions(instruction, generatedCode);
    }
}

    generatedCode += "return 0;\n";
    generatedCode += "}\n";
ofstream outputFile("generated.cpp");

if (!outputFile.is_open()) {
    cerr << "Could not create generated.cpp\n";
    return 1;
}

outputFile << generatedCode;

if (!outputFile.good()) {
    cerr << "Error writing generated code!\n";
    return 1;
}

outputFile.close();

cout << "Generated file created successfully!\n";
    file.close();

    return 0;
}

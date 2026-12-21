
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <stack>

using namespace std;

// Validate brackets and build matching positions
bool buildJumpMap(const string& program, vector<int>& jumpMap) {
    stack<int> brackets;
    jumpMap.assign(program.length(), -1);

    for (int i = 0; i < (int)program.length(); i++) {
        if (program[i] == '[') {
            brackets.push(i);
        }
        else if (program[i] == ']') {
            if (brackets.empty()) {
                cerr << "Error: Unmatched closing bracket at position " << i << '\n';
                return false;
            }

            int opening = brackets.top();
            brackets.pop();

            jumpMap[opening] = i;
            jumpMap[i] = opening;
        }
    }

    if (!brackets.empty()) {
        cerr << "Error: Unmatched opening bracket at position "
             << brackets.top() << '\n';
        return false;
    }

    return true;
}

// Generate C++ instructions for Brainfuck commands
void generateInstructions(char ch, string& output) {
    switch (ch) {
        case '+':
            output += "tape[ptr]++;\n";
            break;

        case '-':
            output += "tape[ptr]--;\n";
            break;

        case '>':
            output += "if (ptr >= 29999) return 1;\n";
            output += "ptr++;\n";
            break;

        case '<':
            output += "if (ptr <= 0) return 1;\n";
            output += "ptr--;\n";
            break;

        case '.':
            output += "cout << static_cast<char>(tape[ptr]);\n";
            break;

        case ',':
            output += "{\n";
            output += "int input = cin.get();\n";
            output += "tape[ptr] = (input == EOF ? 0 : input);\n";
            output += "}\n";
            break;

        default:
            break;
    }
}

int main(int argc, char* argv[]) {

    if (argc != 2) {
        cerr << "Usage: ./transpiler <input_file.bf>\n";
        return 1;
    }

    ifstream file(argv[1]);

    if (!file.is_open()) {
        cerr << "Error: Could not open input file: "
             << argv[1] << '\n';
        return 1;
    }

    stringstream buffer;
    buffer << file.rdbuf();

    if (file.bad()) {
        cerr << "Error reading input file\n";
        return 1;
    }

    string program = buffer.str();
    file.close();

    vector<int> jumpMap;

    if (!buildJumpMap(program, jumpMap)) {
        return 1;
    }

    string generatedCode;

    generatedCode += "#include <iostream>\n";
    generatedCode += "#include <vector>\n";
    generatedCode += "using namespace std;\n\n";

    generatedCode += "int main() {\n";
    generatedCode += "vector<unsigned char> tape(30000, 0);\n";
    generatedCode += "int ptr = 0;\n";

    for (int i = 0; i < (int)program.length(); i++) {

        char ch = program[i];

        if (ch == '[') {
            generatedCode += "while (tape[ptr] != 0) {\n";
        }
        else if (ch == ']') {
            generatedCode += "}\n";
        }
        else {
            generateInstructions(ch, generatedCode);
        }
    }

    generatedCode += "return 0;\n";
    generatedCode += "}\n";

    ofstream outputFile("generated.cpp");

    if (!outputFile.is_open()) {
        cerr << "Error: Could not create generated.cpp\n";
        return 1;
    }

    outputFile << generatedCode;
    outputFile.close();

    if (!outputFile) {
        cerr << "Error writing generated.cpp\n";
        return 1;
    }

    cout << "Generated file created successfully!\n";

    return 0;
}


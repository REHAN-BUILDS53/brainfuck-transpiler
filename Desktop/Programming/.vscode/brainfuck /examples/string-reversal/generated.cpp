#include <iostream>
#include <vector>
using namespace std;

int main() {
vector<unsigned char> tape(30000, 0);
int ptr = 0;
if (ptr >= 29999) return 1;
ptr++;
{
int input = cin.get();
tape[ptr] = (input == EOF ? 0 : input);
}
tape[ptr]--;
tape[ptr]--;
tape[ptr]--;
tape[ptr]--;
tape[ptr]--;
tape[ptr]--;
tape[ptr]--;
tape[ptr]--;
tape[ptr]--;
tape[ptr]--;
while (tape[ptr] != 0) {
tape[ptr]++;
tape[ptr]++;
tape[ptr]++;
tape[ptr]++;
tape[ptr]++;
tape[ptr]++;
tape[ptr]++;
tape[ptr]++;
tape[ptr]++;
tape[ptr]++;
if (ptr >= 29999) return 1;
ptr++;
{
int input = cin.get();
tape[ptr] = (input == EOF ? 0 : input);
}
tape[ptr]--;
tape[ptr]--;
tape[ptr]--;
tape[ptr]--;
tape[ptr]--;
tape[ptr]--;
tape[ptr]--;
tape[ptr]--;
tape[ptr]--;
tape[ptr]--;
}
if (ptr <= 0) return 1;
ptr--;
while (tape[ptr] != 0) {
cout << static_cast<char>(tape[ptr]);
if (ptr <= 0) return 1;
ptr--;
}
return 0;
}

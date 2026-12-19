#include <iostream>
#include <vector>
using namespace std;

int main() {
vector<unsigned char> tape(30000, 0);
int ptr =0 ;
tape[ptr]++;
tape[ptr]++;
tape[ptr]++;
tape[ptr]++;
tape[ptr]++;
tape[ptr]++;
tape[ptr]++;
tape[ptr]++;
while (tape[ptr] != 0) {
ptr++;
tape[ptr]++;
tape[ptr]++;
tape[ptr]++;
tape[ptr]++;
while (tape[ptr] != 0) {
ptr++;
tape[ptr]++;
tape[ptr]++;
ptr++;
tape[ptr]++;
tape[ptr]++;
tape[ptr]++;
ptr++;
tape[ptr]++;
tape[ptr]++;
tape[ptr]++;
ptr++;
tape[ptr]++;
ptr--;
ptr--;
ptr--;
ptr--;
tape[ptr]--;
}
ptr++;
tape[ptr]++;
ptr++;
tape[ptr]++;
ptr++;
tape[ptr]--;
ptr++;
ptr++;
tape[ptr]++;
while (tape[ptr] != 0) {
ptr--;
}
ptr--;
tape[ptr]--;
}
ptr++;
ptr++;
cout << static_cast<char>(tape[ptr]);
ptr++;
tape[ptr]--;
tape[ptr]--;
tape[ptr]--;
cout << static_cast<char>(tape[ptr]);
tape[ptr]++;
tape[ptr]++;
tape[ptr]++;
tape[ptr]++;
tape[ptr]++;
tape[ptr]++;
tape[ptr]++;
cout << static_cast<char>(tape[ptr]);
cout << static_cast<char>(tape[ptr]);
tape[ptr]++;
tape[ptr]++;
tape[ptr]++;
cout << static_cast<char>(tape[ptr]);
ptr++;
ptr++;
cout << static_cast<char>(tape[ptr]);
ptr--;
tape[ptr]--;
cout << static_cast<char>(tape[ptr]);
ptr--;
cout << static_cast<char>(tape[ptr]);
tape[ptr]++;
tape[ptr]++;
tape[ptr]++;
cout << static_cast<char>(tape[ptr]);
tape[ptr]--;
tape[ptr]--;
tape[ptr]--;
tape[ptr]--;
tape[ptr]--;
tape[ptr]--;
cout << static_cast<char>(tape[ptr]);
tape[ptr]--;
tape[ptr]--;
tape[ptr]--;
tape[ptr]--;
tape[ptr]--;
tape[ptr]--;
tape[ptr]--;
tape[ptr]--;
cout << static_cast<char>(tape[ptr]);
ptr++;
ptr++;
tape[ptr]++;
cout << static_cast<char>(tape[ptr]);
ptr++;
tape[ptr]++;
tape[ptr]++;
cout << static_cast<char>(tape[ptr]);
return 0;
}

#include <cmath>
#include <iostream>

using namespace std;

#define MAX_LEN 128 //if MAX_LEN is still set as 1024, the local variable will be too large for the stack,
                    //and return exit code -1073741571 (0xC00000FD) stack overflow

void initSquare(int square[][MAX_LEN], int len) {
    for (int i = 0; i < len; ++i) {
        for (int j = 0; j < len; ++j) {
            square[i][j] = 1;
        }
    }
}

// REQUIRES: the square with left-upper corner at (x,y)
//           and length len is within square[MAX_LEN][MAX_LEN]
// MODIFIES: square[][]
// EFFECTS: fully update the specified square
void updateSquare(int square[][MAX_LEN], int x, int y, int len) {
    if (len == 1) { return; }
    else {
        int new_len = int(len / 2);
        for (int i = x; i < x + new_len; i++){
            for (int j = y; j < y + new_len; j++){
                square[i][j] = 0;
            }
        }

        updateSquare(square, x + new_len, y, new_len);
        updateSquare(square, x, y + new_len, new_len);
        updateSquare(square, x + new_len, y + new_len, new_len);
    }
}

void printSquare(int square[][MAX_LEN], int len) {
    for (int i = 0; i < len; ++i) {
        for (int j = 0; j < len; ++j) {
            cout << square[i][j] << " ";
        }
        cout << endl;
    }
}

int main() {
    int square[MAX_LEN][MAX_LEN];

    int size; cin >> size;
    initSquare(square, int(pow(2,size)));
    updateSquare(square, 0, 0, int(pow(2,size)));
    printSquare(square, int(pow(2,size)));
    return 0;
}

/*
 * VE280 Lab 3, SU2020.
 * Written by Guoxin Yin
 */

#include <iostream>

using namespace std;

const int MAXSIZE = 10;

bool canWin(int count, int arr[], int position, bool isValid[]) { //another array "isValid" is added to record
    // EFFECTS: return whether the player can win given the start position
    // and the card sequence
    if (position < 0 or position > count - 1 or !isValid[position]) { return false; }
    else if (arr[position] == 280) { return true; }
    else {
        isValid[position] = false;
        return canWin(count, arr, position + arr[position], isValid) or
                canWin(count, arr, position - arr[position], isValid);
    }
}

int main() {
    int count;
    cin >> count;
    int arr[MAXSIZE];
    for (int i = 0; i < count; ++i) {
        cin >> arr[i];
    }
    int position;
    cin >> position;
    bool isValid[MAXSIZE];
    for (int i = 0; i < count; ++i) { isValid[i] = true; }
    cout << canWin(count, arr, position, isValid);
    return 0;
}
#include <iostream>
#include <limits.h>
#include "ex2.h"

using namespace std;


int fold (int count, int arr[], int (*fn) (int, int), int initial) {
    // EFFECTS: returns the result of the fold function
    if (count == 0) { return initial; }
    else {
        int temp = fn(*arr, initial);
        return fold(count - 1, arr + 1, fn, temp);
    }
}


int fn_add (int a, int b) {
    return a + b;
}


int fn_count_odd (int a, int n) {
    return int(abs(a) % 2 == 1) + n;
}

#include <iostream>

using namespace std;

#define RANGE 100000

void generateIsPrime(bool* isPrime) {
    isPrime[0] = false; isPrime[1] = false;
    for (int i = 2; i < RANGE + 1; i++) { isPrime[i] = true; }
    int ptr_smallest_prime = 2; int multiple;
    while (ptr_smallest_prime < RANGE + 1) {
        while (!isPrime[ptr_smallest_prime]) {
            ptr_smallest_prime++;
            if (ptr_smallest_prime > RANGE) { break; }
        }
        multiple = 2;
        while (ptr_smallest_prime * multiple < RANGE + 1) {
            isPrime[ptr_smallest_prime * multiple] = false;
            multiple++;
        }
        ptr_smallest_prime++;
    }
}

int main() {
    bool isPrime[RANGE + 1];
    generateIsPrime(isPrime);

    int list_length; cin >> list_length;
    int list[list_length]; for (int i = 0; i < list_length; i++) { cin >> list[i]; }

    for (int i = 0; i < list_length; i++){
        if (isPrime[list[i]]) {
            cout << list[i] << " ";
        }
    }
    return 0;
}
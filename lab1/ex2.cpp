/*
 * This is a starter file for EX 2, VE280 Lab 1, SU2023.
 */

#include <iostream>
using namespace std;


// EFFECTS: return true if the password is a valid one
bool isValidPassword(char password[]){
    bool letter = false, number = false, sign = false; int i = 0;
    while (i < 50 and letter * number * sign == 0){
        //cout << int(password[i]) << endl;
        if ((int(password[i]) >= 65 and int(password[i]) <= 90) or (int(password[i]) >= 97 and int(password[i]) <= 122)){
            letter = true;
        } else if (int(password[i]) >= 48 and int(password[i]) <= 57){
            number = true;
        } else if (int(password[i]) != 0) {
            sign = true;
        }
        i++;
    }
    return letter * number * sign;
}


int main(){
    char password[50] = {};
    cin >> password;
    cout << isValidPassword(password) << endl;
}

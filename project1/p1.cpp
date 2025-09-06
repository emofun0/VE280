#include <iostream>
#include <cmath>
#include <string>
#include <cstdlib>

// Starter file for Project 1, SU2023.

void print_prompt() {
    std::cout << "Please enter the integer and the test number: ";
}

void read_number(int &num1, int &num2){ //return two numbers if range requirements are met
    while  (!(num1 > 0 and num1 < 10000001 and (num2 == 1 or num2 == 2 or num2 == 3 or num2 == 4))) {
        print_prompt();
        std::cin >> num1 >> num2; //result of cin always gets tested
    }
}

bool test_armstrong(int num){ // for all positive integers b that are smaller than n, 𝑏^n 𝑚𝑜𝑑 𝑛 = 𝑏.
    for (int b = 1; b < num; b++) {
        if (int (pow(b, num)) % num != b) {return false;} //if a counter example is found, return false
    }
    return true;
}

bool test_cyclone_jet(int num){ //loop number: 12321
    std::string str = std::to_string(num); //convert integer to string
    for (int i = 0; i < ceil(0.5 * double(str.size())); i++) { //loop through half of the string
        //compare the first digit with last, second with last second, etc
        if (str[i] != str[str.size() - i - 1]) {return false;} //if a counter example is found, return false
    }
    return true;
}

bool test_black_premium_car(int num){ //(sqrt(24n+1)+1)/6 is integer
    double son = (sqrt(24 * num + 1) + 1) / 6; //calculate son as a double
    return int(son) == son; //if son is integer, return true, if not, return false
}

bool test_auspicious(int num){ //the sum of its proper divisors exceeds the integer, including 1
    int sum = 0;
    for (int i = 1; i < num; i++) {
        if (num % i == 0) {sum += i;} //if a divisor is found, add it to sum
    }
    return sum > num; //if sum > num, return true, if not, return false
}

bool test_number(int num, int choice){ //assign which to test according to serial number
    if (choice == 1) {return test_armstrong(num);}
    else if (choice == 2) {return test_cyclone_jet(num);}
    else if (choice == 3) {return test_black_premium_car(num);}
    else if (choice == 4) {return test_auspicious(num);}
    else {return false;} //not likely to happen
}

int main() {
    int test_num, serial_num;
    int *num1 = &test_num, *num2 = &serial_num;
    bool test_result;
    read_number(*num1, *num2);
    test_result = test_number(test_num, serial_num);
    std::cout << test_result << std::endl;
    return 0;
}
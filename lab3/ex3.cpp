/*
 * VE280 Lab 3, SU2021.
 * Written by Yanjun Chen
 */

#include <string>
#include "cstring"
#include "iostream"
const std::string help_message("Hey, I love Integers.");
const std::string add_message("This is add operation.");
const std::string small_message("This is small operation.");
const std::string no_op_message("No work to do!");

int sum(int count, const int arr[]){
    int sum = 0;
    for (int i = 0; i < count; i++) {
        sum += arr[i];
    }
    return sum;
}

int min(int count, const int arr[]){
    int min = arr[0];
    for (int i = 0; i < count; i++) {
        if (arr[i] < min) { min = arr[i]; }
    }
    return min;
}

int main(int argc, char** argv) {
    int count;
    std::cin >> count;
    int arr[count];
    for (int i = 0; i < count; ++i) {
        std::cin >> arr[i];
    }

	int cnt_help = 0; int cnt_add = 0; int cnt_small = 0; int cnt_verbose = 0;
    int small;
    for (int i = 0; i < argc; i++) {
        if (!strcmp(argv[i], "--help")) { cnt_help++; }
        else if (!strcmp(argv[i], "--add")) { cnt_add++; }
        else if (!strcmp(argv[i], "--small")) { cnt_small++; small = std::stoi(argv[i+1]); }
        else if (!strcmp(argv[i], "--verbose")) { cnt_verbose++; }
    }

    if (cnt_help == 1){ std::cout << help_message; }
    else if (cnt_add + cnt_small == 0) { std::cout << no_op_message;}
    else {
        if (cnt_add == 1) {
            if (cnt_verbose == 1) { std::cout << add_message; }
            std::cout << " " << sum(count, arr) << " ";
        }
        if (cnt_small == 1) {
            if (cnt_verbose == 1) { std::cout << small_message; }
            std::cout << " " << min(count, arr) + small << " ";
        }
    }
	return 0;
}
/*
 * This is a starter file for EX 3, VE280 Lab 1, SU2023.
 */

#include <iostream>
using namespace std;


// EFFECTS: return the trace of the Laplacian of the weight matrix.
int traceLaplacian(int weight[][50], int size){
    int degree[50][50] = {};
    int laplacian[50][50] = {};
    int trace = 0;
    //calculate degree matrix
    for (int i = 0; i < size; i++){
        for (int j = 0; j < size; j++){
            if (i != j){degree[i][j] = 0;}
            degree[i][i] += weight[i][j];
        }
    }
    //calculate laplacian
    for (int i = 0; i < size; i++){
        for (int j = 0; j < size; j++){
            laplacian[i][j] = degree[i][j] - weight[i][j];
        }
    }
    //calculate trace
    for (int i = 0; i < size; i++){
        trace += laplacian[i][i];
    }
    return trace;
}


int main(){
    int size, trace;
    int weight[50][50] = {};
    cin >> size;
    for (int i = 0; i < size; ++i)
        for (int j = 0; j < size; ++j)
            cin >> weight[i][j];
    trace = traceLaplacian(weight, size);
    cout << trace << endl;
}


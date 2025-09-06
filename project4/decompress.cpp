#include "binaryTree.h"
#include "huffmanTree.h"
#include <iostream>
#include <string>
#include <fstream>

using namespace std;

string readChar(const Node* node, string location) {
    if (location.empty()) { return node->getstr(); } //found
    else if (location[0] == '0'){ return readChar(node->leftSubtree(), location.erase(0, 1)); } //go left
    else if (location[0] == '1'){ return readChar(node->rightSubtree(), location.erase(0, 1)); } //go right
    else { return ""; }
}

int main(int argc, char *argv[]) {
    if (argc != 3) { return -1; }
    HuffmanTree tree = HuffmanTree(argv[1]);
    ifstream ifs(argv[2], ios::in);
    if (ifs.is_open()) {
        string temp;
        while (ifs >> temp) {
            cout << readChar(tree.root, temp);
        }
        ifs.close();
    }
    return 0;
}
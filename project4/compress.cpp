#include "binaryTree.h"
#include "huffmanTree.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

using namespace std;

vector<Node*> readFile(const string &filename) { //read from input
    ifstream ifs(filename, ios_base::in); //input from ...
    if (ifs.is_open()) {
        vector<Node *> nodes;
        char temp;
        string tempStr;
        int repeat;
        while (ifs.get(temp)) { //traverse file
            repeat = -1;
            tempStr = temp;
            for (int i = 0; i < nodes.size(); i++) {
                if (nodes[i]->getstr() == tempStr) {
                    repeat = i;
                    break;
                } //char already exist
            }
            if (repeat == -1) { //new char
                Node *tempNode = new Node(tempStr, 1);
                nodes.push_back(tempNode);
            } else { //char already exist
                nodes[repeat]->incnum();
            }
        }
        ifs.close();
        return nodes;
    } else {
        cout << "Input file does not open." << endl;
        return {};
    }
}

bool compareNode(Node* node1, Node* node2) {
    if (node1->getnum() == node2->getnum()){
        return node1->getstr() < node2->getstr(); //if frequency same, compare by ASCII
    } else {
        return node1->getnum() < node2->getnum();
    }
}

HuffmanTree* buildTree(vector<Node*> nodes) {
    //if (nodes.empty()) { return nullptr; }
    while (nodes.size() > 1) {
        sort(nodes.begin(), nodes.end(), compareNode);
        nodes.push_back(Node::mergeNodes(nodes[1], nodes[0])); //merge a new node, delete the original two.
        nodes.erase(nodes.begin());
        nodes.erase(nodes.begin());
    }
    static HuffmanTree tree = HuffmanTree(nodes[0]);
    return &tree;
}

int main(int argc, char *argv[]) {
    string filename;
    if (argc == 2) { //output binary code
        filename = argv[1];
        HuffmanTree *tree = buildTree(readFile(filename));
        ifstream ifs(filename, ios_base::in); //read again to compress
        if (ifs.is_open()) {
            char temp;
            string tempStr;
            while (ifs.get(temp)) { //traverse file
                tempStr = temp;
                cout << tree->findPath(tempStr) << " ";
            }
            ifs.close();
        }
    }
    else if (argc == 3) { //output the tree
        filename = argv[2];
        HuffmanTree *tree = buildTree(readFile(filename));
        tree->printTree();
    }
    else { return -1; }
    return 0;
}

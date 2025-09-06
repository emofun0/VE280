#include "binaryTree.h"
#include <iostream>
#include <vector>
//#include <fstream>
//#include <sstream>

using namespace std;

/* ================================== Node =================================== */
Node::Node(const std::string &str, int num, Node *left, Node *right) {
    this->str = str;
    this->num = num;
    this->left = left;
    this->right = right;
}

Node* Node::leftSubtree() const{
    return this->left;
}

void Node::setleft(Node *n) {
    this->left = n;
}

Node* Node::rightSubtree() const{
    return this->right;
}

void Node::setright(Node *n) {
    this->right = n;
}

string Node::getstr() const {
    return this->str;
}

int Node::getnum() const {
    return this->num;
}

void Node::incnum() {
    this->num ++;
}

Node *Node::mergeNodes(Node *leftNode, Node *rightNode) {
    string new_str = leftNode->getstr() + rightNode->getstr();
    int new_num = leftNode->getnum() + rightNode->getnum();
    Node *new_node = new Node(new_str, new_num, leftNode, rightNode);
    return new_node;
}

/* =============================== Binary Tree =============================== */

BinaryTree::BinaryTree(Node *rootNode){
    this->root = rootNode;
}

void delete_node(Node *node) { //Delete node recursively. Serve as recursion helper for ~BinaryTree.
    if (node->leftSubtree() != nullptr) { delete_node(node->leftSubtree()); }
    if (node->rightSubtree() != nullptr) { delete_node(node->rightSubtree()); }
    delete node;
}

BinaryTree::~BinaryTree() {
    delete_node(this->root);
}

string findPath_helper(Node *node, const string &s) { //Serve as recursion helper for findPath.
    if (node == nullptr) { return "-1"; } else {
        if (node->getstr() == s) { return ""; }
        else {
            string left_result = findPath_helper(node->leftSubtree(), s);
            string right_result = findPath_helper(node->rightSubtree(), s);
            if (left_result == "-1" and right_result == "-1") { return "-1"; }
            else if (left_result != "-1" and right_result == "-1") { return "0" + left_result; }
            else if (left_result == "-1" and right_result != "-1") { return "1" + right_result; }
            else { cerr << "repeated str in a tree" << endl; return "-2";} //not likely to happen
        }
    }
}

string BinaryTree::findPath(const string &s) const{
    return findPath_helper(this->root, s);
}

int sum_helper(Node *node) { //Serve as recursion helper for sum.
    if (node == nullptr) { return 0; } else {
        int left_result = sum_helper(node->leftSubtree());
        int right_result = sum_helper(node->rightSubtree());
        return node->getnum() + left_result + right_result;
    }
}

int BinaryTree::sum() const {
    return sum_helper(this->root);
}

int depth_helper(Node *node) { //Serve as recursion helper for depth.
    if (node == nullptr) { return 0; } else {
        int left_depth = 1 + depth_helper(node->leftSubtree());
        int right_depth = 1 + depth_helper(node->rightSubtree());
        return max(left_depth, right_depth);
    }
}

int BinaryTree::depth() const {
    return depth_helper(this->root);
}

void print_helper(Node *node, int num) { //Serve as recursion helper for preorder.
    if (node == nullptr) { return; } else {
        if (num == 0) { //preorder
            cout << node->getnum() << " ";
            print_helper(node->leftSubtree(), 0);
            print_helper(node->rightSubtree(), 0);
        } else if (num == 1) { //inorder
            print_helper(node->leftSubtree(), 1);
            cout << node->getstr() << " ";
            print_helper(node->rightSubtree(), 1);
        } else if (num == 2) { //postorder
            print_helper(node->leftSubtree(), 2);
            print_helper(node->rightSubtree(), 2);
            cout << node->getnum() << " ";
        }
    }
}

void BinaryTree::preorder_num() const {
    print_helper(this->root, 0);
}

void BinaryTree::inorder_str() const {
    print_helper(this->root, 1);
}

void BinaryTree::postorder_num() const {
    print_helper(this->root, 2);
}

int leastsum(Node *node) { //Serve as recursion helper for allPathSumGreater.
    if (node == nullptr) { return 0; } else {
        int left_result = leastsum(node->leftSubtree());
        int right_result = leastsum(node->rightSubtree());
        return node->getnum() + min(left_result, right_result);
    }
}

bool BinaryTree::allPathSumGreater(int sum) const {
    return leastsum(this->root) > sum;
}

bool cover_helper(Node *node1, Node *node2) { //Serve as recursion helper for covered_by. Return node1<=node2
    if (node1 == nullptr) { return true; }
    else if (node2 == nullptr) { return false; }
    else {
        return (node1->getnum() == node2->getnum() and
                cover_helper(node1->leftSubtree(), node2->leftSubtree()) and
                cover_helper(node1->rightSubtree(), node2->rightSubtree()));
    }
}

bool BinaryTree::covered_by(const BinaryTree &tree) const {
    return cover_helper(this->root, tree.root);
}

bool contain_helper(Node *node1, Node *node2) { //Serve as recursion helper for contained_by. Return node1<=node2
    if (node1 == nullptr) { return true; }
    else if (node2 == nullptr) { return false; }
    else {
        return (cover_helper(node1, node2) or contain_helper(node1, node2->leftSubtree())
                or contain_helper(node1, node2->rightSubtree()));
    }
}

bool BinaryTree::contained_by(const BinaryTree &tree) const {
    return contain_helper(this->root, tree.root);
}

Node *copy_node(const Node* node) { //Serve as recursion helper for copy.
    if (node == nullptr) { return nullptr; } else {
        Node *new_node = new Node(node->getstr(), node->getnum(),
                                  copy_node(node->leftSubtree()), copy_node(node->rightSubtree()));
        return new_node;
    }
}

BinaryTree BinaryTree::copy() const {
    BinaryTree new_tree = BinaryTree(copy_node(this->root));
    return new_tree;
}

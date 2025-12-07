#include "tree.h"
#include <iostream>
#include <fstream>
#include <queue>
#include <vector>
#include <functional>
#include <algorithm>
#include <climits>
using namespace std;

TreeNode::TreeNode() : key(0), left(nullptr), right(nullptr), parent(nullptr) {}
TreeNode::~TreeNode() {}
Tree::Tree() : root(nullptr) {}
Tree::~Tree() {
    clear();
}
TreeNode* Tree::createNode(int key, TreeNode* parent) {
    TreeNode* newNode = new TreeNode();
    newNode->key = key;
    newNode->left = nullptr;
    newNode->right = nullptr;
    newNode->parent = parent;
    return newNode;
}
void Tree::create(int key) {
    if (root != nullptr) {
        clear();
    }
    root = createNode(key);
}
void Tree::init() {
    clear();
}
void Tree::insert(int value) {
    if (root == nullptr) {
        root = createNode(value);
        return;
    }
    
    TreeNode* current = root;
    TreeNode* parent = nullptr;
    
    while (current != nullptr) {
        parent = current;
        
        if (value < current->key) {
            current = current->left;
        } else if (value > current->key) {
            current = current->right;
        } else {
            // без дубликатов
            return;
        }
    }
    
    if (value < parent->key) {
        parent->left = createNode(value, parent);
    } else {
        parent->right = createNode(value, parent);
    }
}
void Tree::getElementsInOrderRecursive(TreeNode* node, vector<int>& result) {
    if (node == nullptr) return;
    getElementsInOrderRecursive(node->left, result);
    result.push_back(node->key);
    getElementsInOrderRecursive(node->right, result);
}

vector<int> Tree::getElementsInOrder() {
    vector<int> result;
    getElementsInOrderRecursive(root, result);
    return result;
}

void Tree::insertAt(int parentValue, int newValue, bool isLeft) {
    TreeNode* parentNode = findNode(parentValue);
    if (parentNode == nullptr) {
        throw runtime_error("Родительский узел не найден");
    }
    
    if (isLeft) {
        if (parentNode->left != nullptr) {
            throw runtime_error("Левый ребенок уже существует");
        }
        parentNode->left = createNode(newValue, parentNode);
    } else {
        if (parentNode->right != nullptr) {
            throw runtime_error("Правый ребенок уже существует");
        }
        parentNode->right = createNode(newValue, parentNode);
    }
}
TreeNode* Tree::findNode(int value) {
    TreeNode* current = root;
    while (current != nullptr) {
        if (value == current->key) {
            return current;
        } else if (value < current->key) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return nullptr;
}
bool Tree::contain(int value) {
    return findNode(value) != nullptr;
}
TreeNode* Tree::findMinNode(TreeNode* node) {
    while (node != nullptr && node->left != nullptr) {
        node = node->left;
    }
    return node;
}
TreeNode* Tree::removeRecursive(TreeNode* node, int value) {
    if (node == nullptr) {
        return nullptr;
    }
    
    if (value < node->key) {
        node->left = removeRecursive(node->left, value);
        if (node->left != nullptr) {
            node->left->parent = node;
        }
    } else if (value > node->key) {
        node->right = removeRecursive(node->right, value);
        if (node->right != nullptr) {
            node->right->parent = node;
        }
    } else {
        // Узел найден
        if (node->left == nullptr) {
            TreeNode* rightChild = node->right;
            delete node;
            return rightChild;
        } else if (node->right == nullptr) {
            TreeNode* leftChild = node->left;
            delete node;
            return leftChild;
        } else {
            // Узел имеет двух потомков
            TreeNode* successor = findMinNode(node->right);
            node->key = successor->key;
            node->right = removeRecursive(node->right, successor->key);
            if (node->right != nullptr) {
                node->right->parent = node;
            }
        }
    }
    return node;
}
void Tree::remove(int value) {
    root = removeRecursive(root, value);
}
void Tree::clearRecursive(TreeNode* node) {
    if (node == nullptr) return;
    clearRecursive(node->left);
    clearRecursive(node->right);
    delete node;
}
void Tree::clear() {
    clearRecursive(root);
    root = nullptr;
}
void Tree::printBFS() {
    if (root == nullptr) {
        cout << "Дерево пусто" << endl;
        return;
    }
    
    queue<TreeNode*> q;
    q.push(root);
    
    cout << "BFS обход: ";
    while (!q.empty()) {
        TreeNode* current = q.front();
        q.pop();
        cout << current->key << " ";
        
        if (current->left != nullptr) q.push(current->left);
        if (current->right != nullptr) q.push(current->right);
    }
    cout << endl;
}
void Tree::printDFSPreOrderRecursive(TreeNode* node) {
    if (node == nullptr) return;
    cout << node->key << " ";
    printDFSPreOrderRecursive(node->left);
    printDFSPreOrderRecursive(node->right);
}
void Tree::printDFSPreOrder() {
    cout << "DFS Pre-order: ";
    printDFSPreOrderRecursive(root);
    cout << endl;
}
void Tree::printDFSInOrderRecursive(TreeNode* node) {
    if (node == nullptr) return;
    printDFSInOrderRecursive(node->left);
    cout << node->key << " ";
    printDFSInOrderRecursive(node->right);
}
void Tree::printDFSInOrder() {
    cout << "DFS In-order: ";
    printDFSInOrderRecursive(root);
    cout << endl;
}
void Tree::printDFSPostOrderRecursive(TreeNode* node) {
    if (node == nullptr) return;
    printDFSPostOrderRecursive(node->left);
    printDFSPostOrderRecursive(node->right);
    cout << node->key << " ";
}
void Tree::printDFSPostOrder() {
    cout << "DFS Post-order: ";
    printDFSPostOrderRecursive(root);
    cout << endl;
}
void Tree::printTreeRecursive(TreeNode* node, string prefix, bool isLeft) {
    if (node == nullptr) return;
    cout << prefix;
    cout << (isLeft ? "├── " : "└── ");
    cout << node->key << endl;
    string newPrefix = prefix + (isLeft ? "│   " : "    ");
    printTreeRecursive(node->left, newPrefix, true);
    printTreeRecursive(node->right, newPrefix, false);
}
void Tree::writeToTextStream(ofstream& file) {
    file << size() << " ";

    writeInOrderRecursive(root, file);
}


void Tree::writeInOrderRecursive(TreeNode* node, ofstream& file){
    if (node == nullptr) return;

    writeInOrderRecursive(node->left, file);
    file << node->key << " ";  // Записываем ключ
    writeInOrderRecursive(node->right, file);
}


void Tree::readFromTextStream(ifstream& file) {
    clear();
    int elementCount;
    file >> elementCount;
    readAndInsertElements(file, elementCount);
}


void Tree::readAndInsertElements(ifstream& file, int count) {
    for (int i = 0; i < count; i++) {
        int value;
        file >> value;
        insert(value);
    }
}
void Tree::printTree() {
    if (root == nullptr) {
        cout << "Дерево пусто" << endl;
        return;
    }
    printTreeRecursive(root, "", true);
}
bool Tree::isFullRecursive(TreeNode* node) {
    if (node == nullptr) return true;
    if (node->left == nullptr && node->right == nullptr) return true;
    if (node->left != nullptr && node->right != nullptr) {
        return isFullRecursive(node->left) && isFullRecursive(node->right);
    }
    return false;
}
bool Tree::isFull() {
    return isFullRecursive(root);
}
bool Tree::isComplete() {
    if (root == nullptr) return true;
    
    queue<TreeNode*> q;
    q.push(root);
    bool foundNull = false;
    
    while (!q.empty()) {
        TreeNode* current = q.front();
        q.pop();
        
        if (current == nullptr) {
            foundNull = true;
        } else {
            if (foundNull) return false;
            q.push(current->left);
            q.push(current->right);
        }
    }
    return true;
}
bool Tree::isBSTRecursive(TreeNode* node, int minVal, int maxVal) {
    if (node == nullptr) return true;
    if (node->key <= minVal || node->key >= maxVal) return false;
    return isBSTRecursive(node->left, minVal, node->key) &&
           isBSTRecursive(node->right, node->key, maxVal);
}
bool Tree::isBST() {
    return isBSTRecursive(root, INT_MIN, INT_MAX);
}
int Tree::sizeRecursive(TreeNode* node) {
    if (node == nullptr) return 0;
    return 1 + sizeRecursive(node->left) + sizeRecursive(node->right);
}
int Tree::size() {
    return sizeRecursive(root);
}
int Tree::heightRecursive(TreeNode* node) {
    if (node == nullptr) return 0;
    return 1 + max(heightRecursive(node->left), heightRecursive(node->right));
}
int Tree::height() {
    return heightRecursive(root);
}
bool Tree::empty() {
    return root == nullptr;
}
void Tree::writeToBinaryFileRecursive(TreeNode* node, ofstream& file) const {
    if (node == nullptr) {
        int32_t marker = -1;
        file.write(reinterpret_cast<const char*>(&marker), sizeof(marker));
        return;
    }

    file.write(reinterpret_cast<const char*>(&node->key), sizeof(node->key));
    writeToBinaryFileRecursive(node->left, file);
    writeToBinaryFileRecursive(node->right, file);
}
void Tree::writeToBinaryFile(ofstream& file) const {
    writeToBinaryFileRecursive(root, file);
}
TreeNode* Tree::readFromBinaryFileRecursive(ifstream& file, TreeNode* parent) {
    int32_t value;
    file.read(reinterpret_cast<char*>(&value), sizeof(value));

    if (value == -1) {
        return nullptr;
    }

    TreeNode* node = createNode(value, parent);
    node->left = readFromBinaryFileRecursive(file, node);
    node->right = readFromBinaryFileRecursive(file, node);
    return node;
}
void Tree::readFromBinaryFile(ifstream& file) {
    clear();
    root = readFromBinaryFileRecursive(file, nullptr);
}

#ifndef TREE_H
#define TREE_H

#include <string>
#include <vector>
using namespace std;

class TreeNode {
private:
    	int key;
    	TreeNode* left;
    	TreeNode* right;
    	TreeNode* parent;
    	friend class Tree;
public:
	TreeNode();
	~TreeNode();
};

class Tree {
private:
    	TreeNode* root;
public:
	Tree();
	~Tree();


	TreeNode* createNode(int key, TreeNode* parent = nullptr);
	void create(int key);
	void init();
	void insert(int value);
	void insertAt(int parentValue, int newValue, bool isLeft);
	TreeNode* findNode(int value);
	bool contain(int value);
    TreeNode* findMinNode(TreeNode* node);
    TreeNode* removeRecursive(TreeNode* node, int value);

    void remove(int value);
    void clearRecursive(TreeNode* node);
    void clear();
	void printBFS();
    void printDFSPreOrderRecursive(TreeNode* node);
	void printDFSPreOrder();
    void printDFSInOrderRecursive(TreeNode* node);
    void printDFSInOrder();
    void printDFSPostOrderRecursive(TreeNode* node);
    void printDFSPostOrder();
    void printTreeRecursive(TreeNode* node, string prefix, bool isLeft);
    void printTree();
    bool isFullRecursive(TreeNode* node);
	bool isFull();
	bool isComplete();
    bool isBSTRecursive(TreeNode* node, int minVal, int maxVal);
    bool isBST();
    int sizeRecursive(TreeNode* node);
	int size();
    int heightRecursive(TreeNode* node);
    int height();
	bool empty();
    void writeToBinaryFileRecursive(TreeNode* node, ofstream& file) const;
    void writeToBinaryFile(ofstream& file) const;
    TreeNode* readFromBinaryFileRecursive(ifstream& file, TreeNode* parent);
    void readFromBinaryFile(ifstream& file);
    vector<int> getElementsInOrder();
    void getElementsInOrderRecursive(TreeNode* node, vector<int>& result);
    // Текстовый формат
    void writeToTextStream(ofstream& file);
    void readFromTextStream(ifstream& file);

    void writeInOrderRecursive(TreeNode* node, ofstream& file);
    void readAndInsertElements(ifstream& file, int count);
};


#endif

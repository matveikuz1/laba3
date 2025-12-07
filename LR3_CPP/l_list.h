#ifndef L_LIST_H
#define L_LIST_H
#include <string>
using namespace std;

class Lnode {
private:
    	string key;
    	Lnode* next;
    	Lnode* prev;
    	friend class Llist;
public:
	Lnode();
	explicit Lnode(string k);
	~Lnode();
};

class Llist {
private:
    	Lnode* head;
    	Lnode* tail;
public:
	Llist();
	~Llist();

	Lnode* createNode(string key);
	void addHead(string value);
	void addTail(string value);
	Lnode* findNode(string value);
	Lnode* getNodeAt(int index);
	void addAfter(int targetIndex, string newValue);
	void addBefore(int targetIndex, string newValue);
	void remove(string value);
	void removeHead();
	void removeTail();
	void removeAfter(int targetIndex);
	void removeBefore(int targetIndex);
	string readHead();
	string readTail();
	string readAt(int index);
	string readAtReverse(int indexFromEnd);
	int findPos(string value);
	bool contain(string value);
	void printForward();
	void printBackward();
	int size();
	bool empty();
    void clear();
    void writeToBinaryFile(ofstream& file);
    void readFromBinaryFile(ifstream& file);

};

#endif

#ifndef Queue_H
#define Queue_H
#include <string>

using namespace std;

class Qnode {
private:
    string key;
    Qnode* next;
    friend class Queue;
public:
    Qnode() : key(""), next(nullptr) {};
    Qnode(const string& k) : key(k), next(nullptr) {};
    ~Qnode() = default;
};

class Queue {
private:
    Qnode* head;
    Qnode* tail;
    int size;
public:
	Queue();
	~Queue();

	void push(string data);
	void pop();
	int qsize() const;
	void clear();
	string peek() const;
	bool empty() const;
	void print();
    void writeToBinaryFile(ofstream& file);
    void readFromBinaryFile(ifstream& file);
    void writeToTextStream(ofstream& file) const;
    void readFromTextStream(ifstream& file);
};


#endif

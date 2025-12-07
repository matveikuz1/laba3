#ifndef F_LIST_H
#define F_LIST_H
#include <string>
using namespace std;

class Fnode {
private:
    string key;
    Fnode* next;
    
public:
    Fnode() : key(""), next(nullptr) {}
    Fnode(const string& value) : key(value), next(nullptr) {}
    ~Fnode() {}
    

    friend class Flist;
};

class Flist {
private:
    Fnode* head;
    Fnode* tail;
    
public:
    Flist();
    ~Flist();
    
    void addHead(const string& value);
    void addTail(const string& value);
    Fnode* findNode(const string& value);
    void addAfter(int index, const string& newValue);
    void addBefore(int index, const string& newValue);
    void remove(const string& value);
    void removeHead();
    void removeTail();
    void clear();
    Fnode* getNodeAt(int index);
    void removeAfter(int index);
    void removeBefore(int index);
    string readHead();
    string readTail();
    string readAt(int index);
    string readValue(const string& value);
    int findPos(const string& value);
    bool contain(const string& value);
    void print();
    int size();
    bool empty();
    void writeToBinaryFile(ofstream& file);
    void readFromBinaryFile(ifstream& file);
};

#endif

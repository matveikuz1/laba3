#ifndef STACK_H
#define STACK_H

#include <string>
#include <fstream>

using namespace std;
struct Snode {
    std::string data;
    Snode* next;

    Snode(const std::string& d) : data(d), next(nullptr) {}
};

class Stack {
private:
    Snode* top;
    int Stack_size;

    void copyFrom(const Stack& other);

public:

    Stack();
    Stack(const Stack& other);
    Stack& operator=(const Stack& other);
    ~Stack();

    void push(const std::string& value);
    std::string pop();
    std::string peek() const;
    bool empty() const;
    int size() const;
    void clear();
    void print() const;

    void writeToBinaryFile(std::ofstream& file) const;
    void readFromBinaryFile(std::ifstream& file);

    void writeToTextStream(ofstream& file) const;
    void readFromTextStream(ifstream& file);
};

#endif
#include "stack.h"
#include <iostream>
#include <fstream>
#include <stdexcept>
#include <cstdint>


using namespace std;


Stack::Stack() : top(nullptr), Stack_size(0) {}


Stack::~Stack() {
    clear();
}

Stack::Stack(const Stack& other) : top(nullptr), Stack_size(0) {
    copyFrom(other);
}

Stack& Stack::operator=(const Stack& other) {
    if (this != &other) {
        clear();
        copyFrom(other);
    }
    return *this;
}

void Stack::push(const string& value) {
    Snode* newNode = new Snode(value);
    newNode->next = top;
    top = newNode;
    Stack_size++;

}

string Stack::pop() {
    if (empty()) {
        throw runtime_error("Stack is empty!");
    }

    Snode* nodeToDelete = top;
    string value = top->data;
    top = top->next;

    delete nodeToDelete;
    Stack_size--;
    return value;
}

string Stack::peek() const {
    if (empty()) {
        throw runtime_error("Stack is empty!");
    }
    return top->data;
}

bool Stack::empty() const {
    return top == nullptr;
}

int Stack::size() const {
    return Stack_size;
}

void Stack::clear() {
    while (!empty()) {
        pop();
    }
}

void Stack::print() const {
    if (empty()) {
        cout << "Stack is empty" << endl;
        return;
    }

    cout << "Stack (top to bottom): ";
    Snode* current = top;
    while (current != nullptr) {
        cout << current->data;
        if (current->next != nullptr) {
            cout << " -> ";
        }
        current = current->next;
    }
    cout << endl;
}

void Stack::writeToBinaryFile(ofstream& file) const {
    uint32_t stackSize = size();
    file.write(reinterpret_cast<const char*>(&stackSize), sizeof(stackSize));

    Snode* current = top;
    while (current != nullptr) {
        uint32_t strSize = current->data.size();
        file.write(reinterpret_cast<const char*>(&strSize), sizeof(strSize));
        if (strSize > 0) {
            file.write(current->data.data(), strSize);
        }
        current = current->next;
    }
}

void Stack::readFromBinaryFile(ifstream& file) {
    clear();

    uint32_t stackSize;
    file.read(reinterpret_cast<char*>(&stackSize), sizeof(stackSize));

    if (stackSize == 0) {
        return;
    }

    Stack tempStack;

    for (uint32_t i = 0; i < stackSize; i++) {
        uint32_t strSize;
        file.read(reinterpret_cast<char*>(&strSize), sizeof(strSize));

        string value;
        if (strSize > 0) {
            value.resize(strSize);
            file.read(&value[0], strSize);
        }
        tempStack.push(value);
    }

    while (!tempStack.empty()) {
        push(tempStack.pop());
    }
}
void Stack::writeToTextStream(ofstream& file) const {
    file << Stack_size << " ";


    Snode* current = top;
    while (current != nullptr) {
        file << current->data.size() << " " << current->data << " ";
        current = current->next;
    }
}


void Stack::readFromTextStream(ifstream& file) {
    clear();

    int stackSize;
    file >> stackSize;

    Stack tempStack;

    for (int i = 0; i < stackSize; i++) {
        size_t strSize;
        file >> strSize;

        string value;
        if (strSize > 0) {
            value.resize(strSize);
            file.ignore(1);
            file.read(&value[0], strSize);
        }
        tempStack.push(value);
    }
    while (!tempStack.empty()) {
        push(tempStack.pop());
    }
}

void Stack::copyFrom(const Stack& other) {
    if (other.empty()) {
        top = nullptr;
        Stack_size = 0;
        return;
    }
    Stack temp;
    Snode* current = other.top;
    while (current != nullptr) {
        temp.push(current->data);
        current = current->next;
    }
    current = temp.top;
    while (current != nullptr) {
        push(current->data);
        current = current->next;
    }
}
#include "l_list.h"
#include <iostream>
#include <fstream>
#include <cstdint>
using namespace std;

Lnode::Lnode() : key(""), next(nullptr), prev(nullptr) {}
Lnode::Lnode(string k) : key(k), next(nullptr), prev(nullptr) {}
Lnode::~Lnode() {}
Llist::Llist() : head(nullptr), tail(nullptr) {}
Llist::~Llist() {
	while (head != nullptr){
		removeHead();
	}
}
Lnode* Llist::createNode(string key) {
    return new Lnode(key);
}
void Llist::clear() {
    while (head != nullptr) {
        removeHead();
    }
}
void Llist::addHead(string value) {
    Lnode* newNode = createNode(value);
    newNode->next = head;

    if (head != nullptr) {
        head->prev = newNode;
    }
    head = newNode;

    if (tail == nullptr) {
        tail = newNode;
    }
}
void Llist::addTail(string value) {
    Lnode* newNode = createNode(value);
    newNode->prev = tail;

    if (tail != nullptr) {
        tail->next = newNode;
    }
    tail = newNode;

    if (head == nullptr) {
        head = newNode;
    }
}
Lnode* Llist::findNode(string value) {
    Lnode* current = head;
    while (current != nullptr) {
        if (current->key == value) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}
Lnode* Llist::getNodeAt(int index) {
    if (index < 0) return nullptr;
    
    Lnode* current = head;
    int count = 0;
    while (current != nullptr) {
        if (count == index) {
            return current;
        }
        count++;
        current = current->next;
    }
    return nullptr;
}
void Llist::remove(string value) {
    Lnode* targetNode = findNode(value);
    if (targetNode == nullptr) {
        cout << "Элемент " << value << " не найден!" << endl;
        return;
    }

    if (targetNode->prev != nullptr) {
        targetNode->prev->next = targetNode->next;
    } else {
        head = targetNode->next;
    }

    if (targetNode->next != nullptr) {
        targetNode->next->prev = targetNode->prev;
    } else {
        tail = targetNode->prev;
    }

    delete targetNode;
}
void Llist::removeHead() {
    if (head == nullptr) return;

    Lnode* temp = head;
    head = head->next;

    if (head != nullptr) {
        head->prev = nullptr;
    } else {
        tail = nullptr;
    }

    delete temp;
}
void Llist::removeTail() {
    if (tail == nullptr) return;

    Lnode* temp = tail;
    tail = tail->prev;

    if (tail != nullptr) {
        tail->next = nullptr;
    } else {
        head = nullptr;
    }

    delete temp;
}
void Llist::addAfter(int targetIndex, string newValue) {
    Lnode* targetNode = getNodeAt(targetIndex);
    if (targetNode == nullptr) {
        throw runtime_error("Элемент с индексом " + to_string(targetIndex) + " не найден!");
    }

    Lnode* newNode = createNode(newValue);
    newNode->next = targetNode->next;
    newNode->prev = targetNode;

    if (targetNode->next != nullptr) {
        targetNode->next->prev = newNode;
    }
    targetNode->next = newNode;

    if (targetNode == tail) {
        tail = newNode;
    }
}
void Llist::addBefore(int targetIndex, string newValue) {
    if (targetIndex == 0) {
        addHead( newValue);
        return;
    }

    Lnode* targetNode = getNodeAt(targetIndex);
    if (targetNode == nullptr) {
        throw runtime_error("Элемент с индексом " + to_string(targetIndex) + " не найден!");
    }

    Lnode* newNode = createNode(newValue);
    newNode->next = targetNode;
    newNode->prev = targetNode->prev;

    targetNode->prev->next = newNode;
    targetNode->prev = newNode;
}
void Llist::removeAfter(int targetIndex) {
    Lnode* targetNode = getNodeAt(targetIndex);
    if (targetNode == nullptr) {
        throw runtime_error("Элемент с индексом " + to_string(targetIndex) + " не найден!");
    }
    if (targetNode->next == nullptr) {
        throw runtime_error("Нет элемента для удаления после индекса " + to_string(targetIndex));
    }

    Lnode* delNode = targetNode->next;
    targetNode->next = delNode->next;

    if (delNode->next != nullptr) {
        delNode->next->prev = targetNode;
    } else {
        tail = targetNode;
    }

    delete delNode;
}
void Llist::removeBefore(int targetIndex) {
    if (targetIndex == 0) {
        throw runtime_error("Нет элемента для удаления перед индексом 0");
    }

    Lnode* targetNode = getNodeAt(targetIndex);
    if (targetNode == nullptr) {
        throw runtime_error("Элемент с индексом " + to_string(targetIndex) + " не найден!");
    }
    if (targetNode->prev == nullptr) {
        throw runtime_error("Нет элемента для удаления перед индексом " + to_string(targetIndex));
    }

    Lnode* delNode = targetNode->prev;

    if (delNode->prev != nullptr) {
        delNode->prev->next = targetNode;
    } else {
        head = targetNode;
    }

    targetNode->prev = delNode->prev;
    delete delNode;
}
string Llist::readHead() {
    if (head == nullptr) {
        throw runtime_error("Список пуст");
    }
    return head->key;
}
string Llist::readTail() {
    if (tail == nullptr) {
        throw runtime_error("Список пуст");
    }
    return tail->key;
}
string Llist::readAt(int index) {
    if (index < 0) throw out_of_range("Индекс отрицательный");

    Lnode* current = head;
    int count = 0;
    while (current != nullptr) {
        if (count == index) {
            return current->key;
        }
        count++;
        current = current->next;
    }
    throw out_of_range("Индекс за пределами списка");
}
string Llist::readAtReverse(int indexFromEnd) {
    if (indexFromEnd < 0) throw out_of_range("Индекс отрицательный");

    Lnode* current = tail;
    int count = 0;
    while (current != nullptr) {
        if (count == indexFromEnd) {
            return current->key;
        }
        count++;
        current = current->prev;
    }
    throw out_of_range("Индекс за пределами списка");
}
int Llist::findPos(string value) {
    Lnode* current = head;
    int position = 0;
    while (current != nullptr) {
        if (current->key == value) {
            return position;
        }
        position++;
        current = current->next;
    }
    return -1;
}
bool Llist::contain(string value) {
    return findNode(value) != nullptr;
}
void Llist::printForward() {
    cout << "Список слева направо: ";
    Lnode* current = head;
    while (current != nullptr) {
        cout << current->key;
        if (current->next != nullptr) {
            cout << " <-> ";
        }
        current = current->next;
    }
    cout << endl;
}
void Llist::printBackward() {
    cout << "Список справа налево: ";
    Lnode* current = tail;
    while (current != nullptr) {
        cout << current->key;
        if (current->prev != nullptr) {
            cout << " <-> ";
        }
        current = current->prev;
    }
    cout << endl;
}
int Llist::size() {
    int count = 0;
    Lnode* current = head;
    while (current != nullptr) {
        count++;
        current = current->next;
    }
    return count;
}
bool Llist::empty() {
    return head == nullptr;
}
void Llist::writeToBinaryFile(ofstream& file) {
    uint32_t listSize = size();
    file.write(reinterpret_cast<const char*>(&listSize), sizeof(listSize));

    Lnode* current = head;
    while (current != nullptr) {
        uint32_t strSize = current->key.size();
        file.write(reinterpret_cast<const char*>(&strSize), sizeof(strSize));
        if (strSize > 0) {
            file.write(current->key.data(), strSize);
        }
        current = current->next;
    }
}
void Llist::readFromBinaryFile(ifstream& file) {
    clear();

    uint32_t listSize;
    file.read(reinterpret_cast<char*>(&listSize), sizeof(listSize));

    for (uint32_t i = 0; i < listSize; i++) {
        uint32_t strSize;
        file.read(reinterpret_cast<char*>(&strSize), sizeof(strSize));

        string value;
        if (strSize > 0) {
            value.resize(strSize);
            file.read(&value[0], strSize);
        }
        addTail(value);
    }
}

#include "f_list.h"
#include <iostream>
#include <fstream>
#include <string>
#include <cstdint>
using namespace std;

Flist::Flist() : head(nullptr), tail(nullptr) {}
Flist::~Flist() {clear(); }
void Flist::addHead(const string& value) {
    auto* newFnode = new Fnode(value);
    newFnode->next = head;
    head = newFnode;
    if (tail == nullptr) {
        tail = newFnode;
    }
}
void Flist::addTail(const string& value) {
    auto* newFnode = new Fnode(value);
    
    if (tail == nullptr) {
        head = newFnode;
        tail = newFnode;
    } else {
        tail->next = newFnode;
        tail = newFnode; 
        }
}
Fnode* Flist::findNode(const string& value) {
    Fnode* current = head;
    while (current != nullptr) {
        if (current->key == value) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}
void Flist::remove(const string& value) {
    if (head == nullptr) return;

    if (head->key == value) {
        Fnode* temp = head;
        head = head->next;
        if (temp == tail) {
            tail = nullptr;
        }
        delete temp;
        return;
    }

    Fnode* current = head;
    while (current->next != nullptr && current->next->key != value) {
        current = current->next;
    }

    if (current->next != nullptr) {
        Fnode* temp = current->next;
        current->next = current->next->next;

        if (temp == tail) {
            tail = current;
        }
        delete temp;
    }
}
void Flist::removeHead() {
    if (head == nullptr) return;
    Fnode* temp = head;
    head = head->next;
    if (temp == tail) {
        tail = nullptr;
    }
    delete temp;
}
void Flist::removeTail() {
    if (head == nullptr) return;

    if (head == tail) {
        delete head;
        head = nullptr;
        tail = nullptr;
        return;
    }

    Fnode* current = head;
    while (current->next != tail) {
        current = current->next;
    }

    delete tail;
    tail = current;
    tail->next = nullptr;
}
void Flist::clear() {
	while (!empty()) {
		removeHead();
	}
}
Fnode* Flist::getNodeAt(int index) {
    if (index < 0) return nullptr;
    
    Fnode* current = head;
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
void Flist::addAfter(int targetIndex, const string& newValue) {
    Fnode* targetNode = getNodeAt(targetIndex);
    if (targetNode == nullptr) {
        cout << "Элемент с индексом " << targetIndex << " не найден!" << endl;
        return;
    }
    auto* newFnode = new Fnode(newValue);
    newFnode->next = targetNode->next;
    targetNode->next = newFnode;

    if (targetNode == tail) {
        tail = newFnode;
    }
}
void Flist::addBefore(int targetIndex, const string& newValue) {
    if (targetIndex == 0) {
        addHead(newValue);
        return;
    }

    Fnode* targetNode = getNodeAt(targetIndex);
    if (targetNode == nullptr) {
        cout << "Элемент с индексом " << targetIndex << " не найден!" << endl;
        return;
    }

    // Находим предыдущий узел
    Fnode* prevNode = getNodeAt(targetIndex - 1);
    if (prevNode == nullptr) {
        cout << "Не удалось найти предыдущий элемент!" << endl;
        return;
    }

    auto* newFnode = new Fnode(newValue);
    prevNode->next = newFnode;
    newFnode->next = targetNode;
}
void Flist::removeAfter(int targetIndex) {
    Fnode* targetNode = getNodeAt(targetIndex);
    if (targetNode == nullptr || targetNode->next == nullptr) {
        cout << "Нет элемента для удаления после индекса " << targetIndex << endl;
        return;
    }

    Fnode* temp = targetNode->next;
    targetNode->next = temp->next;

    if (temp == tail) {
        tail = targetNode;
    }
    delete temp;
}
void Flist::removeBefore(int targetIndex) {
    if (targetIndex == 0) {
        cout << "Нет элемента для удаления перед индексом 0" << endl;
        return;
    }
    if (targetIndex == 1) {
        removeHead();
        return;
    }
    Fnode* targetNode = getNodeAt(targetIndex);
    if (targetNode == nullptr) {
        cout << "Элемент с индексом " << targetIndex << " не найден!" << endl;
        return;
    }
    Fnode* delNode = getNodeAt(targetIndex - 1);
    if (delNode == nullptr) {
        cout << "Не удалось найти элемент для удаления!" << endl;
        return;
    }
    Fnode* prevNode = getNodeAt(targetIndex - 2);
    if (prevNode == nullptr) {
        head = delNode->next;
    } else {
        prevNode->next = targetNode;
    }

    delete delNode;
}
string Flist::readHead() {
    if (head == nullptr) {
        throw runtime_error("Список пуст");
    }
    return head->key;
}
string Flist::readTail() {
    if (tail == nullptr) {
        throw runtime_error("Список пуст");
    }
    return tail->key;
}
string Flist::readAt(int index) {
    if (index < 0) throw out_of_range("Индекс отрицательный");

    Fnode* current = head;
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
string Flist::readValue(const string& value) {
    Fnode* node = findNode(value);
    if (node == nullptr) {
        throw runtime_error("Элемент не найден");
    }
    return node->key;
}
int Flist::findPos(const string& value) {
    Fnode* current = head;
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
bool Flist::contain(const string& value) {
    return findNode(value) != nullptr;
}
void Flist::print() {
    cout << "Список: ";
    Fnode* current = head;
    while (current != nullptr) {
        cout << current->key;
        if (current->next != nullptr) {
            cout << " -> ";
        }
        current = current->next;
    }
    cout << endl;
}
int Flist::size() {
    int count = 0;
    Fnode* current = head;
    while (current != nullptr) {
        count++;
        current = current->next;
    }
    return count;
}
bool Flist::empty() {
    return head == nullptr;
}
void Flist::writeToBinaryFile(ofstream& file) {
    uint32_t listSize = size();
    file.write(reinterpret_cast<const char*>(&listSize), sizeof(listSize));

    Fnode* current = head;
    while (current != nullptr) {
        uint32_t strSize = current->key.size();
        file.write(reinterpret_cast<const char*>(&strSize), sizeof(strSize));
        if (strSize > 0) {
            file.write(current->key.data(), strSize);
        }
        current = current->next;
    }
}
void Flist::readFromBinaryFile(ifstream& file) {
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


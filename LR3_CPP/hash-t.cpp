#include "hash-t.h"
#include <fstream>
#include <iostream>
#include <cstdint>
#include <utility>
using namespace std;

HNode::HNode(string  k, int d) : key(std::move(k)), data(d), next(nullptr) {}
HTable::HTable(int capacity) : capacity(capacity), size(0) {
    buckets.resize(capacity, nullptr);
}
HTable::~HTable() {
    clear();
}
int HTable::hashFunction(const string& key) const {
    int hash = 0;
    for (char c : key) {
        hash = (hash * 31 + c) % capacity;
    }
    return hash;
}
bool HTable::contains(const string& key) const {
    int index = hashFunction(key);
    HNode* curr = buckets[index];

    while (curr != nullptr) {
        if (curr->key == key) {
            return true;
        }
        curr = curr->next;
    }
    return false;
}
bool HTable::insert(const string& key, int value) {
    int index = hashFunction(key);
    HNode *curr = buckets[index];


    while (curr != nullptr) {
        if (curr->key == key) {
            return false;
        }
        curr = curr->next;
    }


    auto *newHNode = new HNode(key, value);
    newHNode->next = buckets[index];
    buckets[index] = newHNode;
    size++;

    return true;
}
bool HTable::remove(const string& key) {
    int index = hashFunction(key);
    HNode* curr = buckets[index];
    HNode* prev = nullptr;

    while (curr != nullptr) {
        if (curr->key == key) {
            if (prev == nullptr) {
                buckets[index] = curr->next;
            } else {
                prev->next = curr->next;
            }

            delete curr;
            size--;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}
void HTable::printTable() const {
    cout << "Hash Table (Chaining) - size: " << size << endl;
    for (int i = 0; i < capacity; i++) {
        cout << "Bucket " << i << ": ";
        HNode* curr = buckets[i];
        while (curr != nullptr) {
            cout << curr->key << "(" << curr->data << ") -> ";
            curr = curr->next;
        }
        cout << "nullptr" << endl;
    }
}
int HTable::getSize() const {
    return size;
}
int HTable::getValue(const string& key) const {
    int index = hashFunction(key);
    HNode* curr = buckets[index];

    while (curr != nullptr) {
        if (curr->key == key) {
            return curr->data;
        }
        curr = curr->next;
    }
    return -1;
}
void HTable::clear() {
    for (int i = 0; i < capacity; i++) {
        HNode* curr = buckets[i];
        while (curr != nullptr) {
            HNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
        buckets[i] = nullptr;
    }
    size = 0;
}
HTable& HTable::operator=(const HTable& other) {
    if (this != &other) {
        clear();


        capacity = other.capacity;
        buckets.resize(capacity, nullptr);
        size = 0;


        for (int i = 0; i < capacity; i++) {
            HNode* curr = other.buckets[i];
            while (curr != nullptr) {
                insert(curr->key, curr->data);
                curr = curr->next;
            }
        }
    }
    return *this;
}
OATable::OATable(int capacity) : capacity(capacity), size(0) {
    cells.resize(capacity);
}
int OATable::hashFunction(const string& key) const {
    int hash = 0;
    for (char c : key) {
        hash = (hash * 31 + c) % capacity;
    }
    return hash;
}
int OATable::findSlot(const string& key) const {
    int index = hashFunction(key);
    int startIndex = index;
    int firstDeleted = -1;

    for (int i = 0; i < capacity; i++) {
        if (cells[index].state == OCCUPIED && cells[index].key == key) {
            return index;
        }
        if (cells[index].state == EMPTY) {
            return (firstDeleted != -1) ? firstDeleted : index;
        }
        if (cells[index].state == DELETED && firstDeleted == -1) {
            firstDeleted = index;
        }
        index = (index + 1) % capacity;
        if (index == startIndex) {
            break;
        }
    }

    return (firstDeleted != -1) ? firstDeleted : -1;
}
OATable& OATable::resize(int newCapacity) {
    if (newCapacity <= size) {
        cout << "New capacity must be greater than current size (" << size << ")" << endl;
        return *this;
    }


    vector<OACell> oldCells = cells;
    int oldCapacity = capacity;


    capacity = newCapacity;
    size = 0;
    cells.resize(capacity);

    for (int i = 0; i < capacity; i++) {
        cells[i].state = EMPTY;
        cells[i].key = "";
        cells[i].value = 0;
    }

    for (int i = 0; i < oldCapacity; i++) {
        if (oldCells[i].state == OCCUPIED) {

            int index = findSlot(oldCells[i].key);
            if (index != -1) {
                cells[index].key = oldCells[i].key;
                cells[index].value = oldCells[i].value;
                cells[index].state = OCCUPIED;
                size++;
            }
        }
    }

    return *this;
}
bool OATable::containsOA(const string& key) const {
    int index = findSlot(key);
    return index != -1 && cells[index].state == OCCUPIED && cells[index].key == key;
}
bool OATable::insertOA(const string& key, int value) {
    if (size >= capacity) {
        cout << "Hash table is full!" << endl;
        return false;
    }

    int index = findSlot(key);
    if (index == -1) {
        cout << "No available slot found!" << endl;
        return false;
    }

    if (cells[index].state == OCCUPIED && cells[index].key == key) {
        return false;
    }

    cells[index].key = key;
    cells[index].value = value;
    cells[index].state = OCCUPIED;
    size++;

    return true;
}
bool OATable::removeOA(const string& key) {
    int index = findSlot(key);
    if (index != -1 && cells[index].state == OCCUPIED && cells[index].key == key) {
        cells[index].state = DELETED;
        cells[index].key = "";
        cells[index].value = 0;
        size--;
        return true;
    }
    return false;
}
void OATable::printOATable() const {
    cout << "Hash Table (Open Addressing) - size: " << size << endl;
    for (int i = 0; i < capacity; i++) {
        cout << "Slot " << i << ": ";
        if (cells[i].state == OCCUPIED) {
            cout << cells[i].key << "(" << cells[i].value << ")";
        } else if (cells[i].state == DELETED) {
            cout << "DELETED";
        } else {
            cout << "EMPTY";
        }
        cout << endl;
    }
}
int OATable::getValueOA(const string& key) const {
    int index = findSlot(key);
    if (index != -1 && cells[index].state == OCCUPIED && cells[index].key == key) {
        return cells[index].value;
    }
    return -1;
}
int OATable::getSizeOA() const {
    return size;
}
void OATable::clear() {
    for (int i = 0; i < capacity; i++) {
        cells[i].state = EMPTY;
        cells[i].key = "";
        cells[i].value = 0;
    }
    size = 0;
}
OATable& OATable::operator=(const OATable& other) {
    if (this != &other) {
        capacity = other.capacity;
        size = other.size;
        cells = other.cells;
    }
    return *this;
}
void HTable::writeToBinaryFile(ofstream& file) const {

    uint32_t actualCount = 0;
    for (int i = 0; i < capacity; i++) {
        HNode* curr = buckets[i];
        while (curr != nullptr) {
            if (!curr->key.empty()) {
                actualCount++;
            }
            curr = curr->next;
        }
    }

    // Записываем исправленное количество
    file.write(reinterpret_cast<const char*>(&actualCount), sizeof(actualCount));
    file.write(reinterpret_cast<const char*>(&capacity), sizeof(capacity));

    // Записываем только элементы с непустыми ключами
    for (int i = 0; i < capacity; i++) {
        HNode* curr = buckets[i];
        while (curr != nullptr) {
            if (!curr->key.empty()) {
                uint32_t keySize = curr->key.size();
                file.write(reinterpret_cast<const char*>(&keySize), sizeof(keySize));
                if (keySize > 0) {
                    file.write(curr->key.data(), keySize);
                }
                file.write(reinterpret_cast<const char*>(&curr->data), sizeof(curr->data));
            }
            curr = curr->next;
        }
    }
}
void HTable::readFromBinaryFile(ifstream& file) {
    clear();

    uint32_t fileSize;
    file.read(reinterpret_cast<char*>(&fileSize), sizeof(fileSize));
    file.read(reinterpret_cast<char*>(&capacity), sizeof(capacity));

    buckets.resize(capacity, nullptr);
    size = 0;

    for (uint32_t i = 0; i < fileSize; i++) {
        uint32_t keySize;
        file.read(reinterpret_cast<char*>(&keySize), sizeof(keySize));

        string key;
        if (keySize > 0) {
            key.resize(keySize);
            file.read(&key[0], keySize);
        }

        int value;
        file.read(reinterpret_cast<char*>(&value), sizeof(value));

        if (!key.empty()) {
            insert(key, value);
        }
    }
}
void OATable::writeToBinaryFile(ofstream& file) const {
    // Записываем только количество занятых элементов и capacity
    file.write(reinterpret_cast<const char*>(&size), sizeof(size));
    file.write(reinterpret_cast<const char*>(&capacity), sizeof(capacity));

    // Записываем только занятые ячейки
    for (int i = 0; i < capacity; i++) {
        if (cells[i].state == OCCUPIED) {
            // Записываем индекс ячейки
            int32_t index = i;
            file.write(reinterpret_cast<const char*>(&index), sizeof(index));

            // Записываем ключ и значение
            uint32_t keySize = cells[i].key.size();
            file.write(reinterpret_cast<const char*>(&keySize), sizeof(keySize));
            if (keySize > 0) {
                file.write(cells[i].key.data(), keySize);
            }
            file.write(reinterpret_cast<const char*>(&cells[i].value), sizeof(cells[i].value));
        }
    }
}
vector<pair<string, int>> OATable::getAllOccupiedElements() const {
    vector<pair<string, int>> result;
    for (int i = 0; i < capacity; i++) {
        if (cells[i].state == OCCUPIED) {
            result.emplace_back(cells[i].key, cells[i].value);
        }
    }
    return result;
}
void OATable::readFromBinaryFile(ifstream& file) {
    clear();

    file.read(reinterpret_cast<char*>(&size), sizeof(size));
    file.read(reinterpret_cast<char*>(&capacity), sizeof(capacity));

    cells.resize(capacity);

    // Инициализируем все ячейки как EMPTY
    for (int i = 0; i < capacity; i++) {
        cells[i].state = EMPTY;
        cells[i].key = "";
        cells[i].value = 0;
    }

    // Читаем только занятые ячейки
    for (int i = 0; i < size; i++) { // читаем size элементов, а не capacity
        int32_t index;
        file.read(reinterpret_cast<char*>(&index), sizeof(index));

        if (index >= 0 && index < capacity) {
            uint32_t keySize;
            file.read(reinterpret_cast<char*>(&keySize), sizeof(keySize));

            if (keySize > 0) {
                cells[index].key.resize(keySize);
                file.read(&cells[index].key[0], keySize);
            }
            file.read(reinterpret_cast<char*>(&cells[index].value), sizeof(cells[index].value));
            cells[index].state = OCCUPIED;
        }
    }
}
int HTable::getCapacity() const {
    return capacity;
}
vector<pair<string, int>> HTable::getAllElements() const {
    vector<pair<string, int>> result;
    for (int i = 0; i < capacity; i++) {
        HNode *curr = buckets[i];
        while (curr != nullptr) {
            if (!curr->key.empty()) {
                result.emplace_back(curr->key, curr->data);
            }
            curr = curr->next;
        }
    }
    return result;
}
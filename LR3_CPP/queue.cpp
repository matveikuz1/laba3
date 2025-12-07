#include "queue.h"
#include <iostream>
#include <fstream>
#include <cstdint>
#include <utility>

Queue::Queue() : head(nullptr), tail(nullptr), size(0) {}
Queue::~Queue() {clear(); }
void Queue::push(string data) {
    auto* newQnode = new Qnode;
    newQnode->key = std::move(data);
    newQnode->next = nullptr;

    if (head == nullptr) {
        head = newQnode;
        tail = newQnode;
    } else {
        tail->next = newQnode;
        tail = newQnode;
    }
    size++;
}
void Queue::pop() {
    if (head == nullptr) {
        cout << "Queue is empty.\n";
        return;
    }
    Qnode* deleteQnode = head;
    if (deleteQnode == tail) {
        head = nullptr;
        tail = nullptr;
    } else {
        head = head->next;
    }
    delete deleteQnode;
    size--;
}
int Queue::qsize() const {
	return size;
}
void Queue::clear() {
    while (head != nullptr) {
        pop();
    }
}
 string Queue::peek() const {
    if (head == nullptr) {
        throw runtime_error("Queue is empty");
    }
    return head->key;
}
bool Queue::empty() const {
    return head == nullptr;
}
void Queue::print() {
    if (head == nullptr) {
        cout << "Queue is empty";
        return;
    }
    Qnode* currQnode = head;
    cout << "Queue: ";
    while (currQnode != nullptr) {
        cout << currQnode->key << " ";
        currQnode = currQnode->next;
    }
    cout << endl;
}

void Queue::writeToTextStream(ofstream& file) const {
    file << size << " ";  // Записываем размер очереди

    Qnode* current = head;
    while (current != nullptr) {
        // Записываем каждый элемент: сначала размер строки, потом саму строку
        file << current->key.size() << " " << current->key << " ";
        current = current->next;
    }
}

// Чтение из текстового формата
void Queue::readFromTextStream(ifstream& file) {
    clear();  // Очищаем текущую очередь

    int queueSize;
    file >> queueSize;  // Читаем размер очереди

    for (int i = 0; i < queueSize; i++) {
        size_t strSize;
        file >> strSize;  // Читаем размер следующей строки

        string value;
        if (strSize > 0) {
            value.resize(strSize);
            file.ignore(1);  // Пропускаем пробел после числа
            file.read(&value[0], strSize);
        }
        push(value);  // Добавляем элемент в очередь
    }
}
void Queue::writeToBinaryFile(ofstream& file) {
    uint32_t queueSize = size;
    file.write(reinterpret_cast<const char*>(&queueSize), sizeof(queueSize));

    Qnode* current = head;
    while (current != nullptr) {
        uint32_t strSize = current->key.size();
        file.write(reinterpret_cast<const char*>(&strSize), sizeof(strSize));
        if (strSize > 0) {
            file.write(current->key.data(), strSize);
        }
        current = current->next;
    }
}
void Queue::readFromBinaryFile(ifstream& file) {
    clear();

    uint32_t queueSize;
    file.read(reinterpret_cast<char*>(&queueSize), sizeof(queueSize));

    for (uint32_t i = 0; i < queueSize; i++) {
        uint32_t strSize;
        file.read(reinterpret_cast<char*>(&strSize), sizeof(strSize));

        string value;
        if (strSize > 0) {
            value.resize(strSize);
            file.read(&value[0], strSize);
        }
        push(value);
    }
}
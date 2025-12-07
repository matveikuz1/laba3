#include "arr.h"
#include <iostream>
#include <stdexcept>
#include <fstream>
#include <cstdint>
#include <utility>


Array::Array() : data(nullptr), capacity(0), size(0) {}
Array::Array(int initialCapacity) {
    if (initialCapacity > 0) {
        data = new string[initialCapacity];
        capacity = initialCapacity;
    } else {
        data = nullptr;
        capacity = 0;
    }
    size = 0;
}
Array::~Array() {
    delete[] data;
}
Array::Array(const Array& other) {
    capacity = other.capacity;
    size = other.size;
    if (capacity > 0) {
        data = new string[capacity];
        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    } else {
        data = nullptr;
    }
}
Array& Array::operator=(const Array& other) { //присваивание
    if (this != &other) { //х != х
        delete[] data; 
        capacity = other.capacity;
        size = other.size;
        if (capacity > 0) {
            data = new string[capacity];//новая память
            for (int i = 0; i < size; i++) {
                data[i] = other.data[i];
            }
        } else {
            data = nullptr;
        }
    }
    return *this;
}
void Array::create(int initialCapacity) {
    delete[] data;
    if (initialCapacity > 0) {
        data = new string[initialCapacity];
        capacity = initialCapacity;
    } else {
        data = nullptr;
        capacity = 0;
    }
    size = 0;
}
void Array::resize(int newCapacity) {
    if (newCapacity < size) {
        throw invalid_argument("New capacity cannot be less than current size");
    }

    if (newCapacity == capacity) {
        return;
    }

    if (newCapacity == 0) {
        delete[] data;
        data = nullptr;
        capacity = 0;
        size = 0;
        return;
    }

    auto* newData = new string[newCapacity];
    for (int i = 0; i < size; i++) {
        newData[i] = data[i];
    }

    delete[] data;
    data = newData;
    capacity = newCapacity;
}
void Array::appEnd(string value) {
    if (size >= capacity) {
        int newCapacity = (capacity == 0) ? 4 : capacity * 2;
        resize(newCapacity);
    }

    data[size] = std::move(value);
    size++;
}
void Array::insert(int index, string value) {
    if (index < 0 || index > size) {
        throw out_of_range("Index out of range");
    }

    if (size >= capacity) {
        int newCapacity = (capacity == 0) ? 4 : capacity * 2;
        resize(newCapacity);
    }

    for (int i = size; i > index; i--) {
        data[i] = data[i - 1];
    }

    data[index] = std::move(value);
    size++;
}
string Array::get(int index) {
    if (index < 0 || index >= size) {
        throw out_of_range("Index out of range");
    }
    return data[index];
}
void Array::remove(int index) {
    if (index < 0 || index >= size) {
        throw out_of_range("Index out of range");
    }

    for (int i = index; i < size - 1; i++) {
        data[i] = data[i + 1];
    }

    size--;

    if (size < capacity / 4 && capacity > 4) {
        resize(capacity / 2);
    }
}
void Array::set(int index, string value) {
    if (index < 0 || index >= size) {
        throw out_of_range("Index out of range");
    }
    data[index] = std::move(value);
}
int Array::length() const {
    return size;
}
const string* Array::read() {
    return data;
}
void Array::print() {
    cout << "Массив: [";
    for (int i = 0; i < size; i++) {
        cout << data[i];
        if (i < size - 1) {
            cout << ", ";
        }
    }
    cout << "]" << endl;
}
void Array::printInfo() {
    cout << "Размер: " << length() << endl;
    cout << "Вместимость: " << capacity << endl;
    print();
    cout << "-------------------" << endl;
}
void Array::writeToBinaryFile(ofstream& file) {
    file.write(reinterpret_cast<const char*>(&size), sizeof(size));
    file.write(reinterpret_cast<const char*>(&capacity), sizeof(capacity));

    for (int i = 0; i < size; i++) {
        uint32_t strSize = data[i].size();
        file.write(reinterpret_cast<const char*>(&strSize), sizeof(strSize));
        if (strSize > 0) {
            file.write(data[i].data(), strSize);
        }
    }
}
void Array::readFromBinaryFile(ifstream& file) {
    file.read(reinterpret_cast<char*>(&size), sizeof(size));
    file.read(reinterpret_cast<char*>(&capacity), sizeof(capacity));

    if (capacity > 0) {
        data = new string[capacity];
        for (int i = 0; i < size; i++) {
            uint32_t strSize;
            file.read(reinterpret_cast<char*>(&strSize), sizeof(strSize));
            if (strSize > 0) {
                data[i].resize(strSize);
                file.read(&data[i][0], strSize);
            } else {
                data[i] = "";
            }
        }
    }
}



#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <map>
#include <fstream>
#include <functional>
#include "arr.h"
#include "l_list.h"
#include "f_list.h"
#include "stack.h"
#include "queue.h"
#include "tree.h"
#include "hash-t.h"
#include <cstdint>
using namespace std;

using CommandHandler = function<void(const vector<string>&)>;
map<string, CommandHandler> commandHandlers;

map<string, Array> arrays;
map<string, Flist> forwardLists;
map<string, Llist> doubleLists;
map<string, Stack> stacks;
map<string, Queue> queues;
map<string, Tree> trees;
map<string, HTable> hashTablesChain;
map<string, OATable> hashTablesOA;

string currFilename;
enum FileFormat { BINARY, TEXT };
FileFormat fileFormat = BINARY;


void writeStringBinary(ofstream& file, const string& str) {
    uint32_t size = str.size();
    file.write(reinterpret_cast<const char*>(&size), sizeof(size));
    if (size > 0) {
        file.write(str.data(), size);
    }
}
string readStringBinary(ifstream& file) {
    uint32_t size;
    file.read(reinterpret_cast<char*>(&size), sizeof(size));
    if (size > 0) {
        string str(size, '\0');
        file.read(&str[0], size);
        return str;
    }
    return "";
}

string getFilenameWithExtension() {
    if (currFilename.empty()) {
        return "";
    }

    string filename = currFilename;

    if (filename.find('.') == string::npos) {
        if (fileFormat == BINARY) {
            filename += ".bin";
        } else {
            filename += ".txt";
        }
    }
    return filename;
}
void loadStructureBinary(const string& type, const string& name, ifstream& file) {


    if (type == "ARRAY") {
        arrays[name].readFromBinaryFile(file);
    }
    else if (type == "ONELIST") {
        forwardLists[name].readFromBinaryFile(file);
    }
    else if (type == "TWOLIST") {
        doubleLists[name].readFromBinaryFile(file);
    }
    else if (type == "STACK") {
        stacks[name].readFromBinaryFile(file);
    }
    else if (type == "QUEUE") {
        queues[name].readFromBinaryFile(file);
    }
    else if (type == "TREE") {
        trees[name].readFromBinaryFile(file);
    }
    else if (type == "HASH_CHAIN") {
        hashTablesChain[name].readFromBinaryFile(file);
    }
    else if (type == "HASH_OA") {
        hashTablesOA[name].readFromBinaryFile(file);
    }
}
void saveToBinaryFile() {
    string filename = getFilenameWithExtension();
    if (filename.empty()) {
        throw runtime_error("Ошибка: имя файла не установлено");
    }

    ofstream file(filename, ios::binary);
    if (!file.is_open()) {
        throw runtime_error("Ошибка: не удалось создать файл " + filename);
    }


    size_t arrayCount = arrays.size();
    file.write(reinterpret_cast<const char*>(&arrayCount), sizeof(arrayCount));
    for (auto& arr : arrays) {
        writeStringBinary(file, "ARRAY");
        writeStringBinary(file, arr.first);
        arr.second.writeToBinaryFile(file);
    }

    size_t flistCount = forwardLists.size();
    file.write(reinterpret_cast<const char*>(&flistCount), sizeof(flistCount));
    for (auto& list : forwardLists) {
        writeStringBinary(file, "ONELIST");
        writeStringBinary(file, list.first);
        list.second.writeToBinaryFile(file);
    }

    size_t dlistCount = doubleLists.size();
    file.write(reinterpret_cast<const char*>(&dlistCount), sizeof(dlistCount));
    for (auto& list : doubleLists) {
        writeStringBinary(file, "TWOLIST");
        writeStringBinary(file, list.first);
        list.second.writeToBinaryFile(file);
    }

    size_t stackCount = stacks.size();
    file.write(reinterpret_cast<const char*>(&stackCount), sizeof(stackCount));
    for (auto& stk : stacks) {
        writeStringBinary(file, "STACK");
        writeStringBinary(file, stk.first);
        stk.second.writeToBinaryFile(file);
    }

    size_t queueCount = queues.size();
    file.write(reinterpret_cast<const char*>(&queueCount), sizeof(queueCount));
    for (auto& q : queues) {
        writeStringBinary(file, "QUEUE");
        writeStringBinary(file, q.first);
        q.second.writeToBinaryFile(file);
    }

    size_t treeCount = trees.size();
    file.write(reinterpret_cast<const char*>(&treeCount), sizeof(treeCount));
    for (auto& tree : trees) {
        writeStringBinary(file, "TREE");
        writeStringBinary(file, tree.first);
        tree.second.writeToBinaryFile(file);
    }

    size_t hashChainCount = hashTablesChain.size();
    file.write(reinterpret_cast<const char*>(&hashChainCount), sizeof(hashChainCount));
    for (auto& ht : hashTablesChain) {
        writeStringBinary(file, "HASH_CHAIN");
        writeStringBinary(file, ht.first);
        ht.second.writeToBinaryFile(file);
    }

    size_t hashOACount = hashTablesOA.size();
    file.write(reinterpret_cast<const char*>(&hashOACount), sizeof(hashOACount));
    for (auto& ht : hashTablesOA) {
        writeStringBinary(file, "HASH_OA");
        writeStringBinary(file, ht.first);
        ht.second.writeToBinaryFile(file);
    }

    file.close();
}
void saveToTextFile() {
    string filename = getFilenameWithExtension();
    if (filename.empty()) {
        throw runtime_error("Ошибка: имя файла не установлено");
    }

    ofstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Ошибка: не удалось создать файл " + filename);
    }


    size_t arrayCount = arrays.size();
    file << "ARRAYS " << arrayCount << "\n";
    for (auto& arr : arrays) {
        file << "ARRAY " << arr.first << " ";
        file << arr.second.length() << " ";
        for (int i = 0; i < arr.second.length(); i++) {
            string value = arr.second.get(i);
            file << value.size() << " " << value << " ";
        }
        file << "\n";
    }


    size_t flistCount = forwardLists.size();
    file << "FLISTS " << flistCount << "\n";
    for (auto& list : forwardLists) {
        file << "FLIST " << list.first << " ";
        file << list.second.size() << " ";

        for (int i = 0; i < list.second.size(); i++) {
            try {
                string value = list.second.readAt(i);
                file << value.size() << " " << value << " ";
            } catch (...) {
                break;
            }
        }
        file << "\n";
    }


    size_t dlistCount = doubleLists.size();
    file << "DLISTS " << dlistCount << "\n";
    for (auto& list : doubleLists) {
        file << "DLIST " << list.first << " ";
        file << list.second.size() << " ";

        for (int i = 0; i < list.second.size(); i++) {
            try {
                string value = list.second.readAt(i);
                file << value.size() << " " << value << " ";
            } catch (...) {
                break;
            }
        }
        file << "\n";
    }

    size_t stackCount = stacks.size();
    file << "STACKS " << stackCount << "\n";
    for (auto& stk : stacks) {
        file << "STACK " << stk.first << " ";
        stk.second.writeToTextStream(file);
        file << "\n";
    }

    size_t queueCount = queues.size();
    file << "QUEUES " << queueCount << "\n";
    for (auto& q : queues) {
        file << "QUEUE " << q.first << " ";
        q.second.writeToTextStream(file);
        file << "\n";
    }

    size_t treeCount = trees.size();
    file << "TREES " << treeCount << "\n";
    for (auto& tree : trees) {
        file << "TREE " << tree.first << " ";
        tree.second.writeToTextStream(file);
        file << "\n";
    }

    size_t hashChainCount = hashTablesChain.size();
    file << "HASH_CHAINS " << hashChainCount << "\n";
    for (auto& ht : hashTablesChain) {
        file << "HASH_CHAIN " << ht.first << " ";
        file << ht.second.getSize() << " ";
        file << ht.second.getCapacity() << " ";

        auto elements = ht.second.getAllElements();
        for (const auto& elem : elements) {
            file << elem.first.size() << " " << elem.first << " ";
            file << elem.second << " ";
        }
        file << "\n";
    }

    size_t hashOACount = hashTablesOA.size();
    file << "HASH_OAS " << hashOACount << "\n";
    for (auto& ht : hashTablesOA) {
        file << "HASH_OA " << ht.first << " ";

        auto elements = ht.second.getAllOccupiedElements();
        file << elements.size() << " ";
        file << ht.second.getCapacity() << " ";

        for (const auto& elem : elements) {
            file << elem.first.size() << " " << elem.first << " ";
            file << elem.second << " ";
        }
        file << "\n";
    }

    file.close();
}
void saveToFile() {
    if (fileFormat == BINARY) {
        saveToBinaryFile();
    } else {
        saveToTextFile();
    }
}
void loadFromBinaryFile() {
    string filename = getFilenameWithExtension();
    if (filename.empty()) {
        return;
    }

    ifstream file(filename, ios::binary);
    if (!file.is_open()) {

        return;
    }

    arrays.clear();
    forwardLists.clear();
    doubleLists.clear();
    stacks.clear();
    queues.clear();
    trees.clear();
    hashTablesChain.clear();
    hashTablesOA.clear();

    try {

        size_t arrayCount;
        if (!file.read(reinterpret_cast<char*>(&arrayCount), sizeof(arrayCount))) {
            throw runtime_error("Ошибка чтения количества массивов");
        }

        for (size_t i = 0; i < arrayCount; i++) {
            string type = readStringBinary(file);
            string name = readStringBinary(file);
            loadStructureBinary(type, name, file);
        }

        size_t flistCount;
        if (!file.read(reinterpret_cast<char*>(&flistCount), sizeof(flistCount))) {
            throw runtime_error("Ошибка чтения количества односвязных списков");
        }

        for (size_t i = 0; i < flistCount; i++) {
            string type = readStringBinary(file);
            string name = readStringBinary(file);
            loadStructureBinary(type, name, file);
        }

        size_t dlistCount;
        if (!file.read(reinterpret_cast<char*>(&dlistCount), sizeof(dlistCount))) {
            throw runtime_error("Ошибка чтения количества двусвязных списков");
        }

        for (size_t i = 0; i < dlistCount; i++) {
            string type = readStringBinary(file);
            string name = readStringBinary(file);
            loadStructureBinary(type, name, file);
        }

        size_t stackCount;
        if (!file.read(reinterpret_cast<char*>(&stackCount), sizeof(stackCount))) {
            throw runtime_error("Ошибка чтения количества стеков");
        }

        for (size_t i = 0; i < stackCount; i++) {
            string type = readStringBinary(file);
            string name = readStringBinary(file);
            loadStructureBinary(type, name, file);
        }

        size_t queueCount;
        if (!file.read(reinterpret_cast<char*>(&queueCount), sizeof(queueCount))) {
            throw runtime_error("Ошибка чтения количества очередей");
        }

        for (size_t i = 0; i < queueCount; i++) {
            string type = readStringBinary(file);
            string name = readStringBinary(file);
            loadStructureBinary(type, name, file);
        }

        size_t treeCount;
        if (!file.read(reinterpret_cast<char*>(&treeCount), sizeof(treeCount))) {
            throw runtime_error("Ошибка чтения количества деревьев");
        }

        for (size_t i = 0; i < treeCount; i++) {
            string type = readStringBinary(file);
            string name = readStringBinary(file);
            loadStructureBinary(type, name, file);
        }

        size_t hashChainCount;
        if (!file.read(reinterpret_cast<char*>(&hashChainCount), sizeof(hashChainCount))) {
            throw runtime_error("Ошибка чтения количества хэш-таблиц (цепочки)");
        }

        for (size_t i = 0; i < hashChainCount; i++) {
            string type = readStringBinary(file);
            string name = readStringBinary(file);
            loadStructureBinary(type, name, file);
        }

        size_t hashOACount;
        if (!file.read(reinterpret_cast<char*>(&hashOACount), sizeof(hashOACount))) {
            throw runtime_error("Ошибка чтения количества хэш-таблиц (открытая адресация)");
        }

        for (size_t i = 0; i < hashOACount; i++) {
            string type = readStringBinary(file);
            string name = readStringBinary(file);
            loadStructureBinary(type, name, file);
        }

    } catch (const exception& e) {
        cout << "Ошибка при загрузке бинарного файла: " << e.what() << endl;
    }

    file.close();
}
void loadFromTextFile() {
    string filename = getFilenameWithExtension();
    if (filename.empty()) {
        return;
    }

    ifstream file(filename);
    if (!file.is_open()) {
        return;
    }

    arrays.clear();
    forwardLists.clear();
    doubleLists.clear();
    stacks.clear();
    queues.clear();
    trees.clear();
    hashTablesChain.clear();
    hashTablesOA.clear();

    string type;
    while (file >> type) {
        if (type == "ARRAYS") {
            size_t arrayCount;
            file >> arrayCount;
            for (size_t i = 0; i < arrayCount; i++) {
                file >> type;
                string name;
                file >> name;

                int size;
                file >> size;

                arrays[name].create(size);
                for (int j = 0; j < size; j++) {
                    size_t strSize;
                    file >> strSize;
                    string value(strSize, ' ');
                    file.ignore();
                    file.read(&value[0], strSize);
                    arrays[name].appEnd(value);
                }
            }
        }
        else if (type == "FLISTS") {
            size_t flistCount;
            file >> flistCount;
            for (size_t i = 0; i < flistCount; i++) {
                file >> type;
                string name;
                file >> name;

                int size;
                file >> size;

                forwardLists[name] = Flist();
                for (int j = 0; j < size; j++) {
                    size_t strSize;
                    file >> strSize;
                    string value(strSize, ' ');
                    file.ignore();
                    file.read(&value[0], strSize);
                    forwardLists[name].addTail(value);
                }
            }
        }
        else if (type == "DLISTS") {
            size_t dlistCount;
            file >> dlistCount;
            for (size_t i = 0; i < dlistCount; i++) {
                file >> type;
                string name;
                file >> name;

                int size;
                file >> size;

                doubleLists[name] = Llist();
                for (int j = 0; j < size; j++) {
                    size_t strSize;
                    file >> strSize;
                    string value(strSize, ' ');
                    file.ignore();
                    file.read(&value[0], strSize);
                    doubleLists[name].addTail(value);
                }
            }
        }
        else if (type == "STACKS") {
            size_t stackCount;
            file >> stackCount;
            for (size_t i = 0; i < stackCount; i++) {
                file >> type;
                string name;
                file >> name;

                stacks[name] = Stack();
                stacks[name].readFromTextStream(file);
            }
        }
        else if (type == "QUEUES") {
            size_t queueCount;
            file >> queueCount;
            for (size_t i = 0; i < queueCount; i++) {
                file >> type;
                string name;
                file >> name;

                queues[name] = Queue();
                queues[name].readFromTextStream(file);
            }
        }
        else if (type == "TREES") {
            size_t treeCount;
            file >> treeCount;
            for (size_t i = 0; i < treeCount; i++) {
                file >> type;
                string name;
                file >> name;

                trees[name] = Tree();
                trees[name].readFromTextStream(file);
            }
        }
        else if (type == "HASH_CHAINS") {
            size_t hashChainCount;
            file >> hashChainCount;
            for (size_t i = 0; i < hashChainCount; i++) {
                file >> type;
                string name;
                file >> name;

                int size, capacity;
                file >> size >> capacity;

                hashTablesChain[name] = HTable(capacity);

                for (int j = 0; j < size; j++) {
                    size_t keySize;
                    file >> keySize;
                    string key(keySize, ' ');
                    file.ignore();
                    file.read(&key[0], keySize);

                    int value;
                    file >> value;

                    hashTablesChain[name].insert(key, value);
                }
            }
        }
        else if (type == "HASH_OAS") {
            size_t hashOACount;
            file >> hashOACount;
            for (size_t i = 0; i < hashOACount; i++) {
                file >> type;
                string name;
                file >> name;

                int size, capacity;
                file >> size >> capacity;

                hashTablesOA[name] = OATable(capacity);


                for (int j = 0; j < size; j++) {
                    size_t keySize;
                    file >> keySize;
                    string key(keySize, ' ');
                    file.ignore();
                    file.read(&key[0], keySize);

                    int value;
                    file >> value;

                    hashTablesOA[name].insertOA(key, value);
                }
            }
        }
        else {

            string line;
            getline(file, line);
        }
    }

    file.close();
}
void MCREATE(const vector<string>& param) {
    if (param.size() < 2) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];

    int capacity = param.size() > 2 ? stoi(param[2]) : 10;
    arrays[name].create(capacity);

    saveToFile();
}
void MPUSH(const vector<string>& param) {
    if (param.size() < 3) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];
    const string& value = param[2];

    if (arrays.find(name) == arrays.end()) {
        throw runtime_error("Ошибка: массив не найден");
    }
    arrays[name].appEnd(value);

    saveToFile();
}
void MINSERT(const vector<string>& param) {
    if (param.size() < 4) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];
    int index = stoi(param[2]);
    const string& value = param[3];

    if (arrays.find(name) == arrays.end()) {
        throw runtime_error("Ошибка: массив не найден");
    }
    arrays[name].insert(index, value);

    saveToFile();
}
void MDEL(const vector<string>& param) {
    if (param.size() < 3) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];
    int index = stoi(param[2]);

    if (arrays.find(name) == arrays.end()) {
        throw runtime_error("Ошибка: массив не найден");
    }
    arrays[name].remove(index);

    saveToFile();
}
void MGET(const vector<string>& param) {
    if (param.size() < 3) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];
    int index = stoi(param[2]);

    if (arrays.find(name) == arrays.end()) {
        throw runtime_error("Ошибка: массив не найден");
    }
    cout << arrays[name].get(index) << '\n';
}
void MSET(const vector<string>& param) {
    if (param.size() < 4) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];
    int index = stoi(param[2]);
    const string& value = param[3];

    if (arrays.find(name) == arrays.end()) {
        throw runtime_error("Ошибка: массив не найден");
    }
    arrays[name].set(index, value);

    saveToFile();
}
void MSIZE(const vector<string>& param) {
    if (param.size() < 2) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];

    if (arrays.find(name) == arrays.end()) {
        throw runtime_error("Ошибка: массив не найден");
    }
    cout << arrays[name].length() << '\n';
}
void FCREATE(const vector<string>& param) {
    if (param.size() < 2) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];

    forwardLists[name] = Flist();

    saveToFile();
}
void FPUSHHEAD(const vector<string>& param) {
    if (param.size() < 3) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];
    const string& value = param[2];

    if (forwardLists.find(name) == forwardLists.end()) {
        throw runtime_error("Ошибка: список не найден");
    }
    forwardLists[name].addHead(value);

    saveToFile();
}
void FPUSHTAIL(const vector<string>& param) {
    if (param.size() < 3) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];
    const string& value = param[2];

    if (forwardLists.find(name) == forwardLists.end()) {
        throw runtime_error("Ошибка: список не найден");
    }
    forwardLists[name].addTail(value);

    saveToFile();
}
void FINSERTBEFORE(const vector<string>& param) {
    if (param.size() < 4) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];
    int index = stoi(param[2]);
    const string& value = param[3];

    if (forwardLists.find(name) == forwardLists.end()) {
        throw runtime_error("Ошибка: список не найден");
    }
    forwardLists[name].addBefore(index, value);

    saveToFile();
}
void FINSERTAFTER(const vector<string>& param) {
    if (param.size() < 4) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];
    int index = stoi(param[2]);
    const string& value = param[3];

    if (forwardLists.find(name) == forwardLists.end()) {
        throw runtime_error("Ошибка: список не найден");
    }
    forwardLists[name].addAfter(index, value);

    saveToFile();
}
void FDELHEAD(const vector<string>& param) {
    if (param.size() < 2) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];

    if (forwardLists.find(name) == forwardLists.end()) {
        throw runtime_error("Ошибка: список не найден");
    }
    forwardLists[name].removeHead();

    saveToFile();
}
void FDELTAIL(const vector<string>& param) {
    if (param.size() < 2) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];

    if (forwardLists.find(name) == forwardLists.end()) {
        throw runtime_error("Ошибка: список не найден");
    }
    forwardLists[name].removeTail();

    saveToFile();
}
void FDELBEFORE(const vector<string>& param) {
    if (param.size() < 3) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];
    int index = stoi(param[2]);

    if (forwardLists.find(name) == forwardLists.end()) {
        throw runtime_error("Ошибка: список не найден");
    }
    forwardLists[name].removeBefore(index);

    saveToFile();
}
void FDELAFTER(const vector<string>& param) {
    if (param.size() < 3) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];
    int index = stoi(param[2]);

    if (forwardLists.find(name) == forwardLists.end()) {
        throw runtime_error("Ошибка: список не найден");
    }
    forwardLists[name].removeAfter(index);

    saveToFile();
}
void FSEARCH(const vector<string>& param) {
    if (param.size() < 3) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];
    const string& value = param[2];

    if (forwardLists.find(name) == forwardLists.end()) {
        throw runtime_error("Ошибка: список не найден");
    }
    bool found = forwardLists[name].contain(value);
    cout << (found ? "Найдено" : "Не найдено") << '\n';
}
void LCREATE(const vector<string>& param) {
    if (param.size() < 2) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];

    doubleLists[name] = Llist();

    saveToFile();
}
void LPUSHHEAD(const vector<string>& param) {
    if (param.size() < 3) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];
    const string& value = param[2];

    if (doubleLists.find(name) == doubleLists.end()) {
        throw runtime_error("Ошибка: список не найден");
    }
    doubleLists[name].addHead(value);

    saveToFile();
}
void LPUSHTAIL(const vector<string>& param) {
    if (param.size() < 3) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];
    const string& value = param[2];

    if (doubleLists.find(name) == doubleLists.end()) {
        throw runtime_error("Ошибка: список не найден");
    }
    doubleLists[name].addTail(value);

    saveToFile();
}
void LINSERTBEFORE(const vector<string>& param) {
    if (param.size() < 4) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];
    int index = stoi(param[2]);
    const string& value = param[3];

    if (doubleLists.find(name) == doubleLists.end()) {
        throw runtime_error("Ошибка: список не найден");
    }
    doubleLists[name].addBefore(index, value);

    saveToFile();
}
void LINSERTAFTER(const vector<string>& param) {
    if (param.size() < 4) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];
    int index = stoi(param[2]);
    const string& value = param[3];

    if (doubleLists.find(name) == doubleLists.end()) {
        throw runtime_error("Ошибка: список не найден");
    }
    doubleLists[name].addAfter(index, value);

    saveToFile();
}
void LDELHEAD(const vector<string>& param) {
    if (param.size() < 2) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];

    if (doubleLists.find(name) == doubleLists.end()) {
        throw runtime_error("Ошибка: список не найден");
    }
    doubleLists[name].removeHead();

    saveToFile();
}
void LDELTAIL(const vector<string>& param) {
    if (param.size() < 2) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];

    if (doubleLists.find(name) == doubleLists.end()) {
        throw runtime_error("Ошибка: список не найден");
    }
    doubleLists[name].removeTail();

    saveToFile();
}
void LDELBEFORE(const vector<string>& param) {
    if (param.size() < 3) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];
    int index = stoi(param[2]);

    if (doubleLists.find(name) == doubleLists.end()) {
        throw runtime_error("Ошибка: список не найден");
    }
    doubleLists[name].removeBefore(index);

    saveToFile();
}
void LDELAFTER(const vector<string>& param) {
    if (param.size() < 3) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];
    int index = stoi(param[2]);

    if (doubleLists.find(name) == doubleLists.end()) {
        throw runtime_error("Ошибка: список не найден");
    }
    doubleLists[name].removeAfter(index);

    saveToFile();
}
void LSEARCH(const vector<string>& param) {
    if (param.size() < 3) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];
    const string& value = param[2];

    if (doubleLists.find(name) == doubleLists.end()) {
        throw runtime_error("Ошибка: список не найден");
    }
    bool found = doubleLists[name].contain(value);
    cout << (found ? "Найдено" : "Не найдено") << '\n';
}
void SCREATE(const vector<string>& param) {
    if (param.size() < 2) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];

    stacks[name] = Stack();

    saveToFile();
}
void SPUSH(const vector<string>& param) {
    if (param.size() < 3) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];
    const string& value = param[2];

    if (stacks.find(name) == stacks.end()) {
        throw runtime_error("Ошибка: стек не найден");
    }
    stacks[name].push(value);

    saveToFile();
}
void SPOP(const vector<string>& param) {
    if (param.size() < 2) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];

    if (stacks.find(name) == stacks.end()) {
        throw runtime_error("Ошибка: стек не найден");
    }
    if (stacks[name].empty()) {
        throw runtime_error("Ошибка: стек пуст");
    }
    string value = stacks[name].pop();
    cout << "Удален элемент: " << value << '\n';

    saveToFile();
}
void SPEEK(const vector<string>& param) {
    if (param.size() < 2) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];

    if (stacks.find(name) == stacks.end()) {
        throw runtime_error("Ошибка: стек не найден");
    }
    if (stacks[name].empty()) {
        throw runtime_error("Ошибка: стек пуст");
    }
    cout << stacks[name].peek() << '\n';
}
void QCREATE(const vector<string>& param) {
    if (param.size() < 2) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];

    queues[name] = Queue();

    saveToFile();
}
void QPUSH(const vector<string>& param) {
    if (param.size() < 3) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];
    const string& value = param[2];

    if (queues.find(name) == queues.end()) {
        throw runtime_error("Ошибка: очередь не найдена");
    }
    queues[name].push(value);

    saveToFile();
}
void QPOP(const vector<string>& param) {
    if (param.size() < 2) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];

    if (queues.find(name) == queues.end()) {
        throw runtime_error("Ошибка: очередь не найдена");
    }
    if (queues[name].empty()) {
        throw runtime_error("Ошибка: очередь пуста");
    }
    string value = queues[name].peek();
    queues[name].pop();
    cout << "Удален элемент: " << value << '\n';

    saveToFile();
}
void QPEEK(const vector<string>& param) {
    if (param.size() < 2) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];

    if (queues.find(name) == queues.end()) {
        throw runtime_error("Ошибка: очередь не найдена");
    }
    if (queues[name].empty()) {
        throw runtime_error("Ошибка: очередь пуста");
    }
    cout << queues[name].peek() << '\n';
}
void TCREATE(const vector<string>& param) {
    if (param.size() < 3) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];
    int value = stoi(param[2]);

    trees[name].create(value);

    saveToFile();
}
void TINSERT(const vector<string>& param) {
    if (param.size() < 3) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];
    int value = stoi(param[2]);

    if (trees.find(name) == trees.end()) {
        throw runtime_error("Ошибка: дерево не найдено");
    }
    trees[name].insert(value);

    saveToFile();
}
void TINSERTAT(const vector<string>& param) {
    if (param.size() < 5) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];
    int parentValue = stoi(param[2]);
    int newValue = stoi(param[3]);
    string position = param[4];
    bool isLeft = (position == "left");

    if (trees.find(name) == trees.end()) {
        throw runtime_error("Ошибка: дерево не найдено");
    }
    if (position != "left" && position != "right") {
        throw runtime_error("Ошибка: позиция должна быть 'left' или 'right'");
    }

    trees[name].insertAt(parentValue, newValue, isLeft);

    saveToFile();
}
void TREMOVE(const vector<string>& param) {
    if (param.size() < 3) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];
    int value = stoi(param[2]);

    if (trees.find(name) == trees.end()) {
        throw runtime_error("Ошибка: дерево не найдено");
    }
    trees[name].remove(value);

    saveToFile();
}
void TCLEAR(const vector<string>& param) {
    if (param.size() < 2) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];

    if (trees.find(name) == trees.end()) {
        throw runtime_error("Ошибка: дерево не найдено");
    }
    trees[name].clear();

    saveToFile();
}
void TSEARCH(const vector<string>& param) {
    if (param.size() < 3) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];
    int value = stoi(param[2]);

    if (trees.find(name) == trees.end()) {
        throw runtime_error("Ошибка: дерево не найдено");
    }
    bool found = trees[name].contain(value);
    cout << (found ? "Найдено" : "Не найдено") << '\n';
}
void TPRINTBFS(const vector<string>& param) {
    if (param.size() < 2) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];

    if (trees.find(name) == trees.end()) {
        throw runtime_error("Ошибка: дерево не найдено");
    }
    trees[name].printBFS();
}
void TPRINTDFS(const vector<string>& param) {
    if (param.size() < 3) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];
    string order = param[2];

    if (trees.find(name) == trees.end()) {
        throw runtime_error("Ошибка: дерево не найдено");
    }

    if (order == "pre") {
        trees[name].printDFSPreOrder();
    } else if (order == "in") {
        trees[name].printDFSInOrder();
    } else if (order == "post") {
        trees[name].printDFSPostOrder();
    } else {
        throw runtime_error("Ошибка: неверный тип обхода. Используйте: pre, in или post");
    }
}
void TPRINTTREE(const vector<string>& param) {
    if (param.size() < 2) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];

    if (trees.find(name) == trees.end()) {
        throw runtime_error("Ошибка: дерево не найдено");
    }
    trees[name].printTree();
}
void TSIZE(const vector<string>& param) {
    if (param.size() < 2) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];

    if (trees.find(name) == trees.end()) {
        throw runtime_error("Ошибка: дерево не найдено");
    }
    cout << trees[name].size() << '\n';
}
void THEIGHT(const vector<string>& param) {
    if (param.size() < 2) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];

    if (trees.find(name) == trees.end()) {
        throw runtime_error("Ошибка: дерево не найдено");
    }
    cout << trees[name].height() << '\n';
}
void TISFULL(const vector<string>& param) {
    if (param.size() < 2) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];

    if (trees.find(name) == trees.end()) {
        throw runtime_error("Ошибка: дерево не найдено");
    }
    bool isFull = trees[name].isFull();
    cout << (isFull ? "Да" : "Нет") << '\n';
}
void TISBST(const vector<string>& param) {
    if (param.size() < 2) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];

    if (trees.find(name) == trees.end()) {
        throw runtime_error("Ошибка: дерево не найдено");
    }
    bool isBST = trees[name].isBST();
    cout << (isBST ? "Да" : "Нет") << '\n';
}
void HCREATE_CHAIN(const vector<string>& param) {
    if (param.size() < 2) throw runtime_error("Ошибка: недостаточно параметров");
    const string& name = param[1];
    int capacity = param.size() > 2 ? stoi(param[2]) : 101;
    hashTablesChain[name] = HTable(capacity);

    saveToFile();
}
void HINSERT_CHAIN(const vector<string>& param) {
    if (param.size() < 3) throw runtime_error("Ошибка: недостаточно параметров");
    const string& name = param[1];
    const string& key = param[2];
    int value = param.size() > 3 ? stoi(param[3]) : 0;

    if (hashTablesChain.find(name) == hashTablesChain.end())
        throw runtime_error("Ошибка: хэш-таблица не найдена");

    bool success = hashTablesChain[name].insert(key, value);
    cout << (success ? "Добавлено" : "Ключ уже существует") << '\n';

    saveToFile();
}
void HREMOVE_CHAIN(const vector<string>& param) {
    if (param.size() < 3) throw runtime_error("Ошибка: недостаточно параметров");
    const string& name = param[1];
    const string& key = param[2];

    if (hashTablesChain.find(name) == hashTablesChain.end())
        throw runtime_error("Ошибка: хэш-таблица не найдена");

    bool success = hashTablesChain[name].remove(key);
    cout << (success ? "Удалено" : "Ключ не найден") << '\n';

    saveToFile();
}
void HCREATE_OA(const vector<string>& param) {
    if (param.size() < 2) throw runtime_error("Ошибка: недостаточно параметров");
    const string& name = param[1];
    int capacity = param.size() > 2 ? stoi(param[2]) : 101;
    hashTablesOA[name] = OATable(capacity);

    saveToFile();
}
void HINSERT_OA(const vector<string>& param) {
    if (param.size() < 3) throw runtime_error("Ошибка: недостаточно параметров");
    const string& name = param[1];
    const string& key = param[2];
    int value = param.size() > 3 ? stoi(param[3]) : 0;

    if (hashTablesOA.find(name) == hashTablesOA.end())
        throw runtime_error("Ошибка: хэш-таблица не найдена");

    bool success = hashTablesOA[name].insertOA(key, value);
    cout << (success ? "Добавлено" : "Ключ уже существует или таблица полна") << '\n';

    saveToFile();
}
void HREMOVE_OA(const vector<string>& param) {
    if (param.size() < 3) throw runtime_error("Ошибка: недостаточно параметров");
    const string& name = param[1];
    const string& key = param[2];

    if (hashTablesOA.find(name) == hashTablesOA.end())
        throw runtime_error("Ошибка: хэш-таблица не найдена");

    bool success = hashTablesOA[name].removeOA(key);
    cout << (success ? "Удалено" : "Ключ не найден") << '\n';

    saveToFile();
}
void HCONTAINS_CHAIN(const vector<string>& param) {
    if (param.size() < 3) throw runtime_error("Ошибка: недостаточно параметров");
    const string& name = param[1];
    const string& key = param[2];

    if (hashTablesChain.find(name) == hashTablesChain.end())
        throw runtime_error("Ошибка: хэш-таблица не найдена");

    bool exists = hashTablesChain[name].contains(key);
    cout << (exists ? "Найдено" : "Не найдено") << '\n';
}
void HCONTAINS_OA(const vector<string>& param) {
    if (param.size() < 3) throw runtime_error("Ошибка: недостаточно параметров");
    const string& name = param[1];
    const string& key = param[2];

    if (hashTablesOA.find(name) == hashTablesOA.end())
        throw runtime_error("Ошибка: хэш-таблица не найдена");

    bool exists = hashTablesOA[name].containsOA(key);
    cout << (exists ? "Найдено" : "Не найдено") << '\n';
}
void HGET_CHAIN(const vector<string>& param) {
    if (param.size() < 3) throw runtime_error("Ошибка: недостаточно параметров");
    const string& name = param[1];
    const string& key = param[2];

    if (hashTablesChain.find(name) == hashTablesChain.end())
        throw runtime_error("Ошибка: хэш-таблица не найдена");

    int value = hashTablesChain[name].getValue(key);
    if (value != -1) {
        cout << value << '\n';
    } else {
        cout << "Ключ не найден" << '\n';
    }
}
void HGET_OA(const vector<string>& param) {
    if (param.size() < 3) throw runtime_error("Ошибка: недостаточно параметров");
    const string& name = param[1];
    const string& key = param[2];

    if (hashTablesOA.find(name) == hashTablesOA.end())
        throw runtime_error("Ошибка: хэш-таблица не найдена");

    int value = hashTablesOA[name].getValueOA(key);
    if (value != -1) {
        cout << "Значение для ключа '" << key << "': " << value << '\n';
    } else {
        cout << "Ключ '" << key << "' не найден" << '\n';
    }
}
void HSIZE_CHAIN(const vector<string>& param) {
    if (param.size() < 2) throw runtime_error("Ошибка: недостаточно параметров");
    const string& name = param[1];

    if (hashTablesChain.find(name) == hashTablesChain.end())
        throw runtime_error("Ошибка: хэш-таблица не найдена");

    cout << hashTablesChain[name].getSize() << '\n';
}
void HSIZE_OA(const vector<string>& param) {
    if (param.size() < 2) throw runtime_error("Ошибка: недостаточно параметров");
    const string& name = param[1];

    if (hashTablesOA.find(name) == hashTablesOA.end())
        throw runtime_error("Ошибка: хэш-таблица не найдена");

    cout << hashTablesOA[name].getSizeOA() << '\n';
}
void HPRINT_CHAIN(const vector<string>& param) {
    if (param.size() < 2) throw runtime_error("Ошибка: недостаточно параметров");
    const string& name = param[1];

    if (hashTablesChain.find(name) == hashTablesChain.end())
        throw runtime_error("Ошибка: хэш-таблица не найдена");

    hashTablesChain[name].printTable();
}
void HPRINT_OA(const vector<string>& param) {
    if (param.size() < 2) throw runtime_error("Ошибка: недостаточно параметров");
    const string& name = param[1];

    if (hashTablesOA.find(name) == hashTablesOA.end())
        throw runtime_error("Ошибка: хэш-таблица не найдена");

    hashTablesOA[name].printOATable();
}
void HRESIZE_OA(const vector<string>& param) {
    if (param.size() < 3) throw runtime_error("Ошибка: недостаточно параметров");
    const string& name = param[1];
    int newCapacity = stoi(param[2]);

    if (hashTablesOA.find(name) == hashTablesOA.end())
        throw runtime_error("Ошибка: хэш-таблица не найдена");

    hashTablesOA[name].resize(newCapacity);
    cout << "Таблица переразмещена до размера: " << newCapacity << '\n';

    saveToFile();
}
void PRINT(const vector<string>& param) {
    if (param.size() < 2) {
        throw runtime_error("Ошибка: недостаточно параметров");
    }
    const string& name = param[1];

    if (arrays.find(name) != arrays.end()) {
        arrays[name].print();
    } else if (forwardLists.find(name) != forwardLists.end()) {
        forwardLists[name].print();
    } else if (doubleLists.find(name) != doubleLists.end()) {
        doubleLists[name].printForward();
    } else if (stacks.find(name) != stacks.end()) {
        stacks[name].print();
    } else if (queues.find(name) != queues.end()) {
        queues[name].print();
    } else if (trees.find(name) != trees.end()) {
        trees[name].printTree();
    } else if (hashTablesChain.find(name) != hashTablesChain.end()) {
        hashTablesChain[name].printTable();
    } else if (hashTablesOA.find(name) != hashTablesOA.end()) {
        hashTablesOA[name].printOATable();
    } else {
        throw runtime_error("Ошибка: структура не найдена");
    }
}
void HELP([[maybe_unused]] const vector<string>& param) {
    cout << "Доступные команды:" << '\n';
    cout << "Массивы:" << '\n';
    cout << "  MCREATE <name> [capacity] - Создать массив" << '\n';
    cout << "  MPUSH <name> <value> - Добавить элемент в конец" << '\n';
    cout << "  MINSERT <name> <index> <value> - Вставить элемент по индексу" << '\n';
    cout << "  MDEL <name> <index> - Удалить элемент по индексу" << '\n';
    cout << "  MGET <name> <index> - Получить элемент по индексу" << '\n';
    cout << "  MSET <name> <index> <value> - Заменить элемент по индексу" << '\n';
    cout << "  MSIZE <name> - Получить размер массива" << '\n';

    cout << "Односвязные списки:" << '\n';
    cout << "  FCREATE <name> - Создать список" << '\n';
    cout << "  FPUSHHEAD <name> <value> - Добавить в голову" << '\n';
    cout << "  FPUSHTAIL <name> <value> - Добавить в хвост" << '\n';
    cout << "  FINSERTBEFORE <name> <index> <value> - Вставить перед индексом" << '\n';
    cout << "  FINSERTAFTER <name> <index> <value> - Вставить после индекса" << '\n';
    cout << "  FDELHEAD <name> - Удалить голову" << '\n';
    cout << "  FDELTAIL <name> - Удалить хвост" << '\n';
    cout << "  FDELBEFORE <name> <index> - Удалить перед индексом" << '\n';
    cout << "  FDELAFTER <name> <index> - Удалить после индекса" << '\n';
    cout << "  FSEARCH <name> <value> - Поиск по значению" << '\n';

    cout << "Двусвязные списки:" << '\n';
    cout << "  LCREATE <name> - Создать список" << '\n';
    cout << "  LPUSHHEAD <name> <value> - Добавить в голову" << '\n';
    cout << "  LPUSHTAIL <name> <value> - Добавить в хвост" << '\n';
    cout << "  LINSERTBEFORE <name> <index> <value> - Вставить перед индексом" << '\n';
    cout << "  LINSERTAFTER <name> <index> <value> - Вставить после индекса" << '\n';
    cout << "  LDELHEAD <name> - Удалить голову" << '\n';
    cout << "  LDELTAIL <name> - Удалить хвост" << '\n';
    cout << "  LDELBEFORE <name> <index> - Удалить перед индексом" << '\n';
    cout << "  LDELAFTER <name> <index> - Удалить после индекса" << '\n';
    cout << "  LSEARCH <name> <value> - Поиск по значению" << '\n';

    cout << "Стеки:" << '\n';
    cout << "  SCREATE <name> - Создать стек" << '\n';
    cout << "  SPUSH <name> <value> - Добавить элемент" << '\n';
    cout << "  SPOP <name> - Удалить и вернуть верхний элемент" << '\n';
    cout << "  SPEEK <name> - Посмотреть верхний элемент" << '\n';

    cout << "Очереди:" << '\n';
    cout << "  QCREATE <name> - Создать очередь" << '\n';
    cout << "  QPUSH <name> <value> - Добавить элемент" << '\n';
    cout << "  QPOP <name> - Удалить и вернуть первый элемент" << '\n';
    cout << "  QPEEK <name> - Посмотреть первый элемент" << '\n';

    cout << "Деревья:" << '\n';
    cout << "  TCREATE <name> <value> - Создать дерево" << '\n';
    cout << "  TINSERT <name> <value> - Добавить элемент" << '\n';
    cout << "  TINSERTAT <name> <parent> <value> <left/right> - Вставить в позицию" << '\n';
    cout << "  TREMOVE <name> <value> - Удалить элемент" << '\n';
    cout << "  TCLEAR <name> - Очистить дерево" << '\n';
    cout << "  TSEARCH <name> <value> - Поиск элемента" << '\n';
    cout << "  TPRINTBFS <name> - Вывести в ширину" << '\n';
    cout << "  TPRINTDFS <name> <pre/in/post> - Вывести в глубину" << '\n';
    cout << "  TPRINTTREE <name> - Красиво вывести дерево" << '\n';
    cout << "  TSIZE <name> - Размер дерева" << '\n';
    cout << "  THEIGHT <name> - Высота дерева" << '\n';
    cout << "  TISFULL <name> - Проверить полноту" << '\n';
    cout << "  TISBST <name> - Проверить BST" << '\n';

    cout << "Хэш-таблицы (метод цепочек):" << '\n';
    cout << "  HCREATE_CHAIN <name> [capacity] - Создать таблицу" << '\n';
    cout << "  HINSERT_CHAIN <name> <key> [value] - Добавить элемент" << '\n';
    cout << "  HREMOVE_CHAIN <name> <key> - Удалить элемент" << '\n';
    cout << "  HCONTAINS_CHAIN <name> <key> - Проверить наличие" << '\n';
    cout << "  HGET_CHAIN <name> <key> - Получить значение" << '\n';
    cout << "  HSIZE_CHAIN <name> - Получить размер" << '\n';
    cout << "  HPRINT_CHAIN <name> - Вывести таблицу" << '\n';

    cout << "Хэш-таблицы (открытая адресация):" << '\n';
    cout << "  HCREATE_OA <name> [capacity] - Создать таблицу" << '\n';
    cout << "  HINSERT_OA <name> <key> [value] - Добавить элемент" << '\n';
    cout << "  HREMOVE_OA <name> <key> - Удалить элемент" << '\n';
    cout << "  HCONTAINS_OA <name> <key> - Проверить наличие" << '\n';
    cout << "  HGET_OA <name> <key> - Получить значение" << '\n';
    cout << "  HSIZE_OA <name> - Получить размер" << '\n';
    cout << "  HPRINT_OA <name> - Вывести таблицу" << '\n';
    cout << "  HRESIZE_OA <name> <newCapacity> - Изменить размер" << '\n';

    cout << "Общие команды:" << '\n';
    cout << "  PRINT <name> - Вывести структуру" << '\n';
    cout << "  HELP - Справка" << '\n';
    cout << "  CLEAR - Очистить все данные" << '\n';
}
void CLEAR([[maybe_unused]] const vector<string>& param) {
    arrays.clear();
    forwardLists.clear();
    doubleLists.clear();
    stacks.clear();
    queues.clear();
    trees.clear();
    hashTablesChain.clear();
    hashTablesOA.clear();

    saveToFile();

    cout << "Все данные очищены" << '\n';
}
void initializeCommands() {
    commandHandlers["MCREATE"] = MCREATE;
    commandHandlers["MPUSH"] = MPUSH;
    commandHandlers["MINSERT"] = MINSERT;
    commandHandlers["MDEL"] = MDEL;
    commandHandlers["MGET"] = MGET;
    commandHandlers["MSET"] = MSET;
    commandHandlers["MSIZE"] = MSIZE;
    commandHandlers["FCREATE"] = FCREATE;
    commandHandlers["FPUSHHEAD"] = FPUSHHEAD;
    commandHandlers["FPUSHTAIL"] = FPUSHTAIL;
    commandHandlers["FINSERTBEFORE"] = FINSERTBEFORE;
    commandHandlers["FINSERTAFTER"] = FINSERTAFTER;
    commandHandlers["FDELHEAD"] = FDELHEAD;
    commandHandlers["FDELTAIL"] = FDELTAIL;
    commandHandlers["FDELBEFORE"] = FDELBEFORE;
    commandHandlers["FDELAFTER"] = FDELAFTER;
    commandHandlers["FSEARCH"] = FSEARCH;
    commandHandlers["LCREATE"] = LCREATE;
    commandHandlers["LPUSHHEAD"] = LPUSHHEAD;
    commandHandlers["LPUSHTAIL"] = LPUSHTAIL;
    commandHandlers["LINSERTBEFORE"] = LINSERTBEFORE;
    commandHandlers["LINSERTAFTER"] = LINSERTAFTER;
    commandHandlers["LDELHEAD"] = LDELHEAD;
    commandHandlers["LDELTAIL"] = LDELTAIL;
    commandHandlers["LDELBEFORE"] = LDELBEFORE;
    commandHandlers["LDELAFTER"] = LDELAFTER;
    commandHandlers["LSEARCH"] = LSEARCH;
    commandHandlers["SCREATE"] = SCREATE;
    commandHandlers["SPUSH"] = SPUSH;
    commandHandlers["SPOP"] = SPOP;
    commandHandlers["SPEEK"] = SPEEK;
    commandHandlers["QCREATE"] = QCREATE;
    commandHandlers["QPUSH"] = QPUSH;
    commandHandlers["QPOP"] = QPOP;
    commandHandlers["QPEEK"] = QPEEK;
    commandHandlers["TCREATE"] = TCREATE;
    commandHandlers["TINSERT"] = TINSERT;
    commandHandlers["TINSERTAT"] = TINSERTAT;
    commandHandlers["TREMOVE"] = TREMOVE;
    commandHandlers["TCLEAR"] = TCLEAR;
    commandHandlers["TSEARCH"] = TSEARCH;
    commandHandlers["TPRINTBFS"] = TPRINTBFS;
    commandHandlers["TPRINTDFS"] = TPRINTDFS;
    commandHandlers["TPRINTTREE"] = TPRINTTREE;
    commandHandlers["TSIZE"] = TSIZE;
    commandHandlers["THEIGHT"] = THEIGHT;
    commandHandlers["TISFULL"] = TISFULL;
    commandHandlers["TISBST"] = TISBST;
    commandHandlers["HCREATE_CHAIN"] = HCREATE_CHAIN;
    commandHandlers["HINSERT_CHAIN"] = HINSERT_CHAIN;
    commandHandlers["HREMOVE_CHAIN"] = HREMOVE_CHAIN;
    commandHandlers["HCONTAINS_CHAIN"] = HCONTAINS_CHAIN;
    commandHandlers["HGET_CHAIN"] = HGET_CHAIN;
    commandHandlers["HSIZE_CHAIN"] = HSIZE_CHAIN;
    commandHandlers["HPRINT_CHAIN"] = HPRINT_CHAIN;
    commandHandlers["HCREATE_OA"] = HCREATE_OA;
    commandHandlers["HINSERT_OA"] = HINSERT_OA;
    commandHandlers["HREMOVE_OA"] = HREMOVE_OA;
    commandHandlers["HCONTAINS_OA"] = HCONTAINS_OA;
    commandHandlers["HGET_OA"] = HGET_OA;
    commandHandlers["HSIZE_OA"] = HSIZE_OA;
    commandHandlers["HPRINT_OA"] = HPRINT_OA;
    commandHandlers["HRESIZE_OA"] = HRESIZE_OA;
    commandHandlers["PRINT"] = PRINT;
    commandHandlers["HELP"] = HELP;
    commandHandlers["CLEAR"] = CLEAR;
}
void processCommand(const string& command) {
    vector<string> param;
    stringstream sss(command);
    string tok;

    while (sss >> tok) {
        param.push_back(tok);
    }

    if (param.empty()) {
        return;
    }

    string cmd = param[0];

    try {
        auto handler = commandHandlers.find(cmd);
        if (handler != commandHandlers.end()) {
            handler->second(param);
        } else {
            cout << "Ошибка: неизвестная команда '" << cmd << "'" << '\n';
            cout << "Введите HELP для просмотра доступных команд" << '\n';
        }
    } catch (const exception& e) {
        cout << e.what() << '\n';
    }
}
int main(int argc, char* argv[]) {
    vector<string> queries;
    initializeCommands();

    for (int i = 1; i < argc; i++) {
        string arg = argv[i];
        if (arg == "--file" && i + 1 < argc) {
            currFilename = argv[++i];
        } else if (arg == "--query" && i + 1 < argc) {
            queries.emplace_back(argv[++i]);
        } else if (arg == "--binary") {
            fileFormat = BINARY;
        } else if (arg == "--txt") {
            fileFormat = TEXT;
        }
    }

    try {
        if (!currFilename.empty()) {
            if (fileFormat == BINARY) {
                loadFromBinaryFile();
            } else {
                loadFromTextFile();
            }
        }

        for (const auto& query : queries) {
            processCommand(query);
        }

    } catch (const exception& e) {
        cout << e.what() << '\n';
        return 1;
    }

    return 0;
}
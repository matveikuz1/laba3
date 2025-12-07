#ifndef HASH_T_H
#define HASH_T_H

#include <string>
#include <vector>

using namespace std;

// Метод цепочек

class HNode {
private:
    string key;
    int data;
    HNode* next;
public:
    explicit HNode(string  k, int d = 0);
    friend class HTable;
};

class HTable {
private:
    vector<HNode*> buckets;
    int capacity;
    int size;
    int hashFunction(const string& key) const;
public:
    explicit HTable(int capacity = 101);
    ~HTable();
    HTable(const HTable&) = delete;
    HTable& operator=(const HTable& other);
    HTable(HTable&&) = delete;

    bool contains(const string& key) const;
    bool insert(const string& key, int value = 0);
    bool remove(const string& key);
    void printTable() const;
    int getSize() const;
    int getValue(const string& key) const;
    void clear();
    void writeToBinaryFile(ofstream& file) const;
    void readFromBinaryFile(ifstream& file);
    vector<pair<string, int>> getAllElements() const;
    int getCapacity() const;
};

enum CellState {
    EMPTY,
    OCCUPIED,
    DELETED
};

class OACell {
public:
    string key;
    int value;
    CellState state;
    OACell() : value(0), state(EMPTY) {}
    friend class OATable;
};

class OATable {
private:
    vector<OACell> cells;
    int capacity;
    int size;
    int hashFunction(const string& key) const;
    int findSlot(const string& key) const;
public:
    vector<pair<string, int>> getAllOccupiedElements() const;
    int getCapacity() const { return capacity; }
    const vector<OACell>& getCells() const { return cells; }
    explicit OATable(int capacity = 101);
    ~OATable() = default;
    OATable(const OATable&) = delete;
    OATable& operator=(const OATable& other);
    OATable(OATable&&) = delete;

    OATable& resize(int newCapacity);
    bool containsOA(const string& key) const;
    bool insertOA(const string& key, int value = 0);
    bool removeOA(const string& key);
    void printOATable() const;
    int getSizeOA() const;
    int getValueOA(const string& key) const;
    void clear();
    void writeToBinaryFile(ofstream& file) const;
    void readFromBinaryFile(ifstream& file);
};

#endif
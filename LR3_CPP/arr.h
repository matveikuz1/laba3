#ifndef ARR_H
#define ARR_H
#include <string>
using namespace std;

class Array {
private:
    	string* data;
    	int capacity;
    	int size;
public:
    	Array();
    	explicit Array(int initialCapacity);
    	~Array();
    	Array(const Array& other);
    	Array& operator=(const Array& other);	
	void create(int initialCapacity = 0);
	void resize(int newCapacity);
	void appEnd(string value);
	void insert(int index, string value);
	string get(int index);
	void remove(int index);
	void set(int index, string value);
	int length() const;
	const string* read();
	void print();
	void printInfo();
    void writeToBinaryFile(ofstream& file);
    void readFromBinaryFile(ifstream& file);

};
#endif

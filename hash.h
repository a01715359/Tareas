#ifndef HASH_H
#define HASH_H

#include <string>
#include <sstream>

template <class Key, class Value>
class HashTable {
private:
	unsigned int (*func) (const Key);
	unsigned int size;
	unsigned int count;

	Key *keys;
	Key initialKeyContent;
	Value *values;

	long indexOf(const Key) const;

public:
	HashTable(unsigned int, Key, unsigned int (*) (const Key));
	~HashTable();
	bool full() const;
	bool put(Key, Value);
	bool contains(const Key) const;
	Value get(const Key) ;
	void clear();
	std::string toString() const;
};

template <class Key, class Value>
HashTable<Key, Value>::HashTable(unsigned int sze, Key init, unsigned int (*f) (const Key)) 
	: size(sze), count(0), initialKeyContent(init), func(f) {
	keys = new Key[size];
	values = new Value[size];
	for (unsigned int i = 0; i < size; i++) {
		keys[i] = initialKeyContent;
		values[i] = Value();
	}
}

template <class Key, class Value>
HashTable<Key, Value>::~HashTable() {
    delete [] keys;
	delete [] values;
    keys = 0;
	values = 0;
    size = 0;
    count = 0;
}

template <class Key, class Value>
bool HashTable<Key, Value>::full() const {
    return (count == size); 
}

template <class Key, class Value>
long HashTable<Key, Value>::indexOf(const Key k) const {
    unsigned int pos = func(k) % size; 
	for (unsigned int i = 0; i < size; i++) {
		unsigned int actual = (pos + i) % size;
		if (keys[actual] == k) {
			return actual;
		}
		else if (keys[actual] == initialKeyContent) {
			return -1;
		}	
	}
	return -1;
}

template <class Key, class Value>
bool HashTable<Key, Value>::put(Key k, Value v) {
    long pos = indexOf(k);
	if (pos != -1) {
		values[pos] = v;
		return true;
	}
	if (full() == true) {
		return false;
	}
	unsigned int initial = func(k) % size;
	for (unsigned int i = 0; i < size; i++) {
		unsigned int actual = (initial + i) % size;
		if (keys[actual] == initialKeyContent) {
			keys[actual] = k;
			values[actual] = v;
			count++;
			return true;
		}
	}
	return false;
}

template <class Key, class Value>
bool HashTable<Key, Value>::contains(const Key k) const {
	long pos = indexOf(k);
	if (pos != -1) {
		return true;
	}
	else {
		return false;
	}
}

template <class Key, class Value>
Value HashTable<Key, Value>::get(const Key k)  {
	long pos = indexOf(k);
	if (pos != -1) {
		return values[pos];
	}
	else {
		return Value();
	}
}

template <class Key, class Value>
void HashTable<Key, Value>::clear() {
	count = 0;
	for (unsigned int i = 0; i < size; i++) {
		keys[i] = initialKeyContent;
	}
}

template <class Key, class Value>
std::string HashTable<Key, Value>::toString() const {
	std::stringstream aux;

	for (unsigned int i = 0; i < size; i++) {
		aux << "[ " << i << ", " << keys[i] << ", " << values[i] << "]\n";
	}
	return aux.str();
}

#endif /* HASH_H */
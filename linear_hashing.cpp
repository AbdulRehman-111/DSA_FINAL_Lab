#include <iostream>
#include <string.h>
using namespace std;

class HashTableEntry
{
public:
    int key;
    int value;

    HashTableEntry(int k, int v) : key(k), value(v) {}
};

class HashMapTable
{
private:
    static const int TABLE_SIZE = 10;
    HashTableEntry **table;

public:
    HashMapTable()
    {
        table = new HashTableEntry *[TABLE_SIZE]();
    }

    int HashFunc(int k)
    {
        return k % TABLE_SIZE;
    }

    int insert(int k, int v)
    {
        int hash = HashFunc(k);
        // Jab tak collision resolve nahi hoti, linear probing use kiya jata hai.
        while (table[hash] != NULL && table[hash]->key != k)
        {
            hash = (hash + 1) % TABLE_SIZE; // Agle index par move karte hain.
        }

        // Agar existing key ke liye entry maujood hai to usse delete karke naye value ke saath replace karte hain.

        if (table[hash] != NULL)
        {
            delete table[hash]; // Purani entry free karte hain.
        }

        table[hash] = new HashTableEntry(k, v);
    }

    int searchKey(int k)
    {
        int hash = HashFunc(k);
        // Jab tak collision resolve nahi hoti, linear probing use kiya jata hai.
        while (table[hash] != NULL && table[hash]->key != k)
        {
            hash = (hash + 1) % TABLE_SIZE; // Agle index par move karte hain.
        }

        // Agar key milti hai to uska value return karte hain, warna -1 return karte hain.
        if (table[hash] == NULL)
        {
            return -1;
        }
        else
        {
            return table[hash]->value;
        }
    }

    void Remove(int k)
    {
        int hash = HashFunc(k);

        while (table[hash] != NULL)
        {
            if (table[hash]->key == k)
            {
                delete table[hash];
                table[hash] = NULL;
                return;
            }
            hash = (hash + 1) % TABLE_SIZE;
        }
    }

     void PrintTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            if (table[i] != NULL) {
                // Agar entry maujood ho to uska index, key aur value print karte hain.
                std::cout << "Index " << i << ": Key=" << table[i]->key << ", Value=" << table[i]->value << std::endl;
            } else {
                // Agar entry NULL ho to "Empty" print karte hain.
                std::cout << "Index " << i << ": Empty" << std::endl;
            }
        }
    }

    ~HashMapTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            if (table[i] != NULL) {
                delete table[i]; // Har non-NULL entry ko free karte hain.
            }
        }
        delete[] table;
    }
};

int main()
{
     HashMapTable hashTable; // Hash table ka object create kiya.

    // Values insert karte hain.
    hashTable.insert(0, 10); // Key 0 aur Value 10 insert kiya.
    hashTable.insert(2, 20); // Key 2 aur Value 20 insert kiya.
    hashTable.insert(11, 30); // Key 11 aur Value 30 insert kiya.

    // Hash table print karte hain insertions ke baad.
    std::cout << "Hash Table After Insertions:" << std::endl;
    hashTable.PrintTable();

    // Key 2 ko search karte hain.
    int value = hashTable.searchKey(2); // Key 2 ka value search kiya.
    if (value != -1) {
        std::cout << "Value for key 2: " << value << std::endl; // Agar key mili to value print kiya.
    } else {
        std::cout << "Key 2 not found." << std::endl; // Agar key nahi mili to error message diya.
    }

    // Key 2 ko remove karte hain.
    hashTable.Remove(2); // Key 2 delete kiya.

    // Hash table print karte hain removal ke baad.
    std::cout << "Hash Table After Removal:" << std::endl;
    hashTable.PrintTable();

    return 0; // Program successful termination.
}
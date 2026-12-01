#include <iostream>
#include <string.h>
using namespace std;

class HashTableEntry
{
public:
    int key;
    int value;
    HashTableEntry *next;

    HashTableEntry(int k, int v) : key(k), value(v), next(NULL) {}
};

class HashMapTable
{
    static const int INITIAL_TABLE_SIZE = 20;
    int TABLE_SIZE;
    HashTableEntry **table;
    int elementsCount;

public:
    HashMapTable() : TABLE_SIZE(INITIAL_TABLE_SIZE), elementsCount(0)
    {
        table = new HashTableEntry *[TABLE_SIZE]();
    }

    int HashFunc(int k)
    {
        return k % TABLE_SIZE;
    }

    double load_factor() const
    {
        return 1.0 * (elementsCount / TABLE_SIZE);
    }

    void Insert(int k, int v)
    {
        int hash = HashFunc(k);
        HashTableEntry *newEntry = new HashTableEntry(k, v);

        if (table[hash] == NULL)
        {
            table[hash] = newEntry;
            return;
        }
        else
        {
            HashTableEntry *current = table[hash];
            while (current->next != NULL)
            {
                current = current->next;
            }
            current->next = newEntry;
        }
        elementsCount++;
        if (load_factor() > 0.7) // this is where it is used
            ResizeTable(TABLE_SIZE * 2);
    }

    void ResizeTable(int newSize)
    {
        // Naya table array create karte hain.
        HashTableEntry **newTable = new HashTableEntry *[newSize]();

        // Purani table ke saare elements naye table me rehash karte hain.
        for (int i = 0; i < TABLE_SIZE; i++)
        {
            HashTableEntry *current = table[i];
            while (current->next != NULL)
            {
                int newHash = current->key % newSize;
                HashTableEntry *next = current->next;
                current->next = newTable[newHash];
                newTable[newHash] = current;
                current = next;
            }
        }
        delete[] table;
        table = newTable;
        TABLE_SIZE = newSize;
    }

    int SearchKey(int k)
    {
        int hash = HashFunc(k); // Key ka hash index calculate karte hain.

        // Linked list traverse karte hain jo us hash index pe hai.
        HashTableEntry *current = table[hash];
        while (current != nullptr)
        {
            if (current->key == k)
            { // Agar key mil jaye, uski value return karte hain.
                return current->value;
            }
            current = current->next; // Next node par move karte hain.
        }

        return -1; // Agar key na mile to -1 return karte hain.
    }

    void remove(int k)
    {

        int hash = HashFunc(k);
        HashTableEntry *current = table[hash];
        HashTableEntry *prev = NULL;

        while (current->next != NULL && current->key != k)
        {
            prev = current;
            current = current->next;
        }
        if (current != NULL)
        {
            if (prev != NULL)
            {
                prev->next = current->next;
            }
            else
            {
                table[hash] = current->next;
            }
            delete current;
            elementsCount--;
        }
    }
    // Hash table ke saare contents ko print karte hain.
    void PrintTable()
    {
        for (int i = 0; i < TABLE_SIZE; ++i)
        {
            std::cout << "Index " << i << ": "; // Har index ko print karte hain.
            HashTableEntry *current = table[i];
            while (current != nullptr)
            {
                // Linked list ke har node ka key aur value print karte hain.
                std::cout << "Key=" << current->key << ", Value=" << current->value << " -> ";
                current = current->next; // Next node par move karte hain.
            }
            std::cout << "Null" << std::endl; // Agar linked list khatam ho to Null print karte hain.
        }
    }

    // Destructor jo dynamically allocated memory ko free kare.
    ~HashMapTable()
    {
        for (int i = 0; i < TABLE_SIZE; ++i)
        {
            HashTableEntry *current = table[i];
            while (current != nullptr)
            {
                HashTableEntry *next = current->next; // Current ka next store karte hain.
                delete current;                       // Current node ko delete karte hain.
                current = next;                       // Next node par move karte hain.
            }
            table[i] = nullptr; // Table ke index ko null karte hain.
        }
        delete[] table; // Table array delete karte hain.
    }
};

int main()
{
    HashMapTable hashTable;

    // Hash table me values insert karte hain.
    hashTable.Insert(0, 10);  // Key=0 aur Value=10 insert kiya.
    hashTable.Insert(10, 20); // Key=10 aur Value=20 insert kiya.
    hashTable.Insert(20, 40); // Key=20 aur Value=40 insert kiya.
    hashTable.Insert(29, 30); // Key=29 aur Value=30 insert kiya.

    // Hash table ko print karte hain.
    std::cout << "Hash Table After Insertions:" << std::endl;
    hashTable.PrintTable();

    // Kisi key ko search karte hain aur uska result display karte hain.
    int value = hashTable.SearchKey(20); // Key=20 ka value dhoondhte hain.
    if (value != -1)
    {
        std::cout << "Value for searched key is: " << value << std::endl; // Agar value mile to print karte hain.
    }
    else
    {
        std::cout << "Key not found." << std::endl; // Agar key na mile to error message print karte hain.
    }
}
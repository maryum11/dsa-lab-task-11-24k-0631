#include <iostream>
#include <string>
#include <cstring>
using namespace std;
struct HashEntry{
    int key;
    string value;
    HashEntry* next;
    HashEntry(int k, const string& v) : key(k), value(v), next(nullptr) {}
};
class HashClass {
private:
    static const int TABLE_SIZE = 10;
    HashEntry* table[TABLE_SIZE];
    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }
public:
    HashClass() {
        memset(table, 0, sizeof(table));
    }
    void insert(int key, const string& value) {
        int index = hashFunction(key);
        HashEntry* current = table[index];
        while (current != nullptr) {
            if (current->key == key) {
                current->value = value;
                cout << "Updated key " << key << endl;
                return;
            }
            current = current->next;
        }
        HashEntry* newNode = new HashEntry(key, value);
        newNode->next = table[index];
        table[index] = newNode;
        cout << "Inserted key " << key << " at index " << index << endl;
    }
    void deleteKey(int key) {
        int index = hashFunction(key);
        HashEntry* current = table[index];
        HashEntry* prev = nullptr;
        while (current != nullptr) {
            if (current->key == key) {
                if (prev == nullptr) {
                    table[index] = current->next;
                } else {
                    prev->next = current->next;
                }
                delete current;
                cout << "Key " << key << " deleted successfully." << endl;
                return;
            }
            prev = current;
            current = current->next;
        }
        cout << "Error: Key " << key << " not found for deletion." << endl;
    }
    bool search(int key) {
        int index = hashFunction(key);
        HashEntry* current = table[index];
        while (current != nullptr) {
            if (current->key == key) {
                cout << "Found key " << key << " with value: " << current->value
                     << " at index " << index << endl;
                return true;
            }
            current = current->next;
        }
        cout << "Key " << key << " not found." << endl;
        return false;
    }
    void display() {
        cout << "\n-Hash Table Display" << endl;
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "Bucket " << i << ": ";
            HashEntry* current = table[i];
            if (current == nullptr) {
                cout << "Empty" << endl;
            } else {
                while (current != nullptr) {
                    cout << "(" << current->key << ", " << current->value << ") -> ";
                    current = current->next;
                }
                cout << "NULL" << endl;
            }
        }
    }
    ~HashClass() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            HashEntry* current = table[i];
            while (current != nullptr) {
                HashEntry* next = current->next;
                delete current;
                current = next;
            }
        }
    }
};
int main() {
    cout << "Task 3: Hash Class with Manual Linked List " << endl;
    HashClass hash;
    hash.insert(15, "Fifteen");         
    hash.insert(25, "Twenty-Five");     
    hash.insert(6, "Six");              
    hash.insert(106, "One Hundred Six");
    hash.display();
    hash.search(25);
    hash.search(7);
    hash.deleteKey(6);
    hash.display();
    return 0;
}

#include <iostream>
#include <string>
#include <cstring> 
namespace std {
    struct HashNode {
        string key;
        string value;
        HashNode* next;
        HashNode(const string& k, const string& v) : key(k), value(v), next(nullptr) {}
    };
    class HashTable {
    private:
        static const int TABLE_SIZE = 10;
        HashNode* table[TABLE_SIZE];
        int hashFunction(const string& s) {
            long long sum = 0;
            for (char c : s) {
                sum += c;
            }
            return sum % TABLE_SIZE;
        }
    public:
        HashTable() {
            memset(table, 0, sizeof(table));
        }
        void insert(const string& key, const string& value) {
            int index = hashFunction(key);
            HashNode* current = table[index];
            while (current != nullptr) {
                if (current->key == key) {
                    current->value = value;
                    cout << "Updated key '" << key << "' at index " << index << endl;
                    return;
                }
                current = current->next;
            }

            // Insert new node at the head of the list
            HashNode* newNode = new HashNode(key, value);
            newNode->next = table[index];
            table[index] = newNode;
            cout << "Inserted key '" << key << "' with value '" << value << "' at index " << index << endl;
        }

        void display() {
            cout << "\n--- Hash Table Contents ---" << endl;
            for (int i = 0; i < TABLE_SIZE; ++i) {
                cout << "Index " << i << ": ";
                HashNode* current = table[i];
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
        ~HashTable() {
            for (int i = 0; i < TABLE_SIZE; ++i) {
                HashNode* current = table[i];
                while (current != nullptr) {
                    HashNode* next = current->next;
                    delete current;
                    current = next;
                }
            }
        }
    };
}
int main(){
    using namespace std;
    cout << "--- Task 1: Chained Hashing ---" << endl;
    HashTable myhash;

    myhash.insert("A", "aaaaa");
    myhash.insert("B", "bbbbb");
    myhash.insert("C", "ccccc");
    myhash.insert("A", "zzzzz");
    myhash.display();
    return 0;
}
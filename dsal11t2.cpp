#include <iostream>
#include <string>
#include <cstring>
using namespace std;
struct DictionaryRecord {
    string key;
    string value;
    DictionaryRecord* next;
    DictionaryRecord(const string& k, const string& v) : key(k), value(v), next(nullptr) {}
};
class ASCDictionary {
private:
    static const int TABLE_SIZE = 100;
    DictionaryRecord* table[TABLE_SIZE];
    int hashFunction(const string& s) {
        long long sum = 0;
        for (char c : s) {
            sum += c;
        }
        return sum % TABLE_SIZE;
    }
public:
    ASCDictionary() {
        memset(table, 0, sizeof(table));
    }
    void Add_Record(const string& word, const string& value) {
        int index = hashFunction(word);
        DictionaryRecord* current = table[index];
        while (current != nullptr) {
            if (current->key == word) {
                cout << "Record with key '" << word << "' already exists." << endl;
                return;
            }
            current = current->next;
        }
        DictionaryRecord* newNode = new DictionaryRecord(word, value);
        newNode->next = table[index];
        table[index] = newNode;
        cout << "Added record (" << word << ", " << value << ") at index " << index << endl;
    }
    void Word_Search(const string& key) {
        int index = hashFunction(key);
        DictionaryRecord* current = table[index];
        while (current != nullptr) {
            if (current->key == key) {
                cout << "search key " << key << ": " << current->value << endl;
                return;
            }
            current = current->next;
        }
        cout << "Error: String '" << key << "' is not available." << endl;
    }
    void Delete_Record(const string& key) {
        int index = hashFunction(key);
        DictionaryRecord* current = table[index];
        DictionaryRecord* prev = nullptr;
        while (current != nullptr) {
            if (current->key == key) {
                if (prev == nullptr)
                    table[index] = current->next;
                else
                    prev->next = current->next;
                delete current;
                cout << "key " << key << " deleted successfully !" << endl;
                return;
            }
            prev = current;
            current = current->next;
        }
        cout << "Error: Key '" << key << "' not found for deletion." << endl;
    }
    void Print_Dictionary() {
        cout << "\n Complete Dictionary Contents " << endl;
        for (int i = 0; i < TABLE_SIZE; ++i) {
            if (table[i] != nullptr) {
                cout << "index " << i << ": ";
                DictionaryRecord* current = table[i];
                while (current != nullptr) {
                    cout << "(" << current->key << ", " << current->value << ") ";
                    current = current->next;
                }
                cout << endl;
            }
        }
    }
    ~ASCDictionary() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            DictionaryRecord* current = table[i];
            while (current != nullptr) {
                DictionaryRecord* next = current->next;
                delete current;
                current = next;
            }
        }
    }
};
int main(){
    cout << " Task 2: ASCII-based Dictionary App" << endl;
    ASCDictionary dict;
    dict.Add_Record("AB", "FASTNU"); 
    dict.Add_Record("CD", "CS");     
    dict.Add_Record("EF", "ExampleValue"); 
    cout << "\nSimulating Output\n";
    dict.Word_Search("AB");
    dict.Delete_Record("EF");
    cout << "\n";
    dict.Print_Dictionary();
    return 0;
}

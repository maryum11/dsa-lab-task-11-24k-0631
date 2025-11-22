#include <iostream>
using namespace std;
struct Pair{
    int first;
    int second;
    Pair():first(0), second(0) {}
    Pair(int f, int s) : first(f), second(s) {}
};
class SumHashTable {
private:
    static const int TABLE_SIZE = 1000;
    int sumKeys[TABLE_SIZE];     
    Pair pairValues[TABLE_SIZE];  
    bool isOccupied[TABLE_SIZE];  
    int hashFunction(int sum) {
        return sum % TABLE_SIZE;
    }
public:
    SumHashTable() {
        for (int i = 0; i < TABLE_SIZE; ++i)
            isOccupied[i] = false;
    }
    bool insert(int sum, int a, int b) {
        int index = hashFunction(sum);
        int start_index = index;
        do {
            if (!isOccupied[index]) {
                sumKeys[index] = sum;
                pairValues[index] = Pair(a, b);
                isOccupied[index] = true;
                return true;
            }
            index = (index + 1) % TABLE_SIZE;
        } while (index != start_index);
        return false; 
    }
    Pair search(int sum, int c, int d) {
        int index = hashFunction(sum);
        int start_index = index;
        do {
            if (isOccupied[index] && sumKeys[index] == sum) {
                Pair existingPair = pairValues[index];
                if (existingPair.first != c &&
                    existingPair.first != d &&
                    existingPair.second != c &&
                    existingPair.second != d) 
                {
                    return existingPair;
                }
            }
            index = (index + 1) % TABLE_SIZE;
        } while (index != start_index);
        return Pair(0, 0); 
    }
};
void find_pairs_equal_sum(int arr[], int n) {
    SumHashTable sum_map;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            int current_sum = arr[i] + arr[j];
            Pair existingPair = sum_map.search(current_sum, arr[i], arr[j]);
            if (existingPair.first != 0 || existingPair.second != 0) {
                int a = existingPair.first;
                int b = existingPair.second;
                int c = arr[i];
                int d = arr[j];
                cout << "Output: (" << a << ", " << b << ") and (" 
                     << c << ", " << d << ")" << endl;
                cout << "Explanation: " << a << "+" << b 
                     << " = " << c << "+" << d << endl;
                return;
            } else {
                sum_map.insert(current_sum, arr[i], arr[j]);
            }
        }
    }
    cout << "Output: No pairs found" << endl;
}
int main(){
    cout << "--- Task 4: Find Two Pairs with Equal Sum (Manual Hashing) ---" << endl;

    int input1[] = {3, 4, 7, 1, 2, 9, 8};
    cout << "Input: {3, 4, 7, 1, 2, 9, 8}" << endl;
    find_pairs_equal_sum(input1, 7);
    cout << "\n";
    int input2[] = {3, 4, 7, 1, 12, 9};
    cout << "Input: {3, 4, 7, 1, 12, 9}" << endl;
    find_pairs_equal_sum(input2, 6);
    cout << "\n";
    int input3[] = {65, 30, 7, 90, 1, 9, 8};
    cout << "Input: {65, 30, 7, 90, 1, 9, 8}" << endl;
    find_pairs_equal_sum(input3, 7);
    return 0;
}

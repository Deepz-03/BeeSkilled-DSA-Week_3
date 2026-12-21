#include <iostream>
using namespace std;

const int SIZE = 10;
int table[SIZE];

// Initialize hash table
void initialize() {
    for (int i = 0; i < SIZE; i++) {
        table[i] = -1;
    }
}

// Hash function
int hashFunction(int key) {
    return key % SIZE;
}

// Insert key using Linear Probing
bool insertKey(int key) {
    int index = hashFunction(key);

    for (int i = 0; i < SIZE; i++) {
        int position = (index + i) % SIZE;

        if (table[position] == -1) {
            table[position] = key;
            return true;
        }
    }

    return false;
}

// Display hash table
void display() {
    cout << "\nHash Table\n";
    cout << "Index\tValue\n";

    for (int i = 0; i < SIZE; i++) {
        cout << i << "\t";

        if (table[i] == -1) {
            cout << "Empty";
        }
        else {
            cout << table[i];
        }

        cout << endl;
    }
}

int main() {
    initialize();

    int n, key;

    cout << "Enter number of keys: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "Enter key: ";
        cin >> key;

        if (insertKey(key)) {
            cout << "Key inserted successfully." << endl;
        }
        else {
            cout << "Hash table is full." << endl;
        }
    }

    display();

    return 0;
}

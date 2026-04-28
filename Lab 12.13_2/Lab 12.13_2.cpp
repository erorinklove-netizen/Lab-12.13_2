#include <iostream>
#include <string>
#include <list>
#include <vector>
#include <limits>

using namespace std;

struct Product {
    string name, store, unit;
    double price = 0.0;
    int qty = 0;
};

static void clearBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static int getHash(string key, int size) {
    int h = 0;
    for (char c : key) h += (unsigned char)c;
    return h % size;
}

static void insert(vector<list<Product>>& table, const Product& p, int size) {
    int idx = getHash(p.name, size);
    for (auto& item : table[idx]) {
        if (item.name == p.name) {
            item = p; // Редагування існуючого
            return;
        }
    }
    table[idx].push_back(p);
}

void displayProduct(const Product& p) {
    cout << p.name << " (" << p.store << ") - " << p.price << " UAH" << endl;
}

int main() {
    int size = 10;
    vector<list<Product>> table(size);
    int choice;

    while (true) {
        cout << "\n--- CHAIN HASHING MENU ---\n1. Add/Edit Product\n2. Search by Name\n3. Show All\n4. Filter by Store\n5. Delete Product\n0. Exit\nChoice: ";
        if (!(cin >> choice)) { clearBuffer(); continue; }
        if (choice == 0) break;

        if (choice == 1) {
            Product p;
            cout << "Name: "; cin >> p.name;
            cout << "Store: "; cin >> p.store;
            cout << "Price: "; cin >> p.price;
            cout << "Qty: "; cin >> p.qty;
            cout << "Unit: "; cin >> p.unit;
            insert(table, p, size);
        }
        else if (choice == 2) {
            string n; cout << "Enter name to search: "; cin >> n;
            int idx = getHash(n, size);
            bool found = false;
            for (auto& p : table[idx]) {
                if (p.name == n) {
                    cout << "Found: Store: " << p.store << " | Price: " << p.price << " UAH" << endl;
                    found = true; break;
                }
            }
            if (!found) cout << "Not found." << endl;
        }
        else if (choice == 3) {
            for (auto& chain : table)
                for (auto& p : chain) displayProduct(p);
        }
        else if (choice == 4) {
            string s; cout << "Store: "; cin >> s;
            for (auto& chain : table)
                for (auto& p : chain) if (p.store == s) displayProduct(p);
        }
        else if (choice == 5) {
            string n; cout << "Name to delete: "; cin >> n;
            table[getHash(n, size)].remove_if([&](const Product& p) { return p.name == n; });
            cout << "Deleted." << endl;
        }
    }
    return 0;
}
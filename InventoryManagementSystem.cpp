#include <iostream>
#include <fstream>
#include <cstring>
#include <cctype>
#include <cstdlib>
using namespace std;

struct Item {
    int id;
    char name[50];
    int quantity;
    float price;
};

Item* items = nullptr;
int totalItems = 0;

void clearInput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

int safeReadInt(const char* prompt) {
    int v;
    while (true) {
        cout << prompt;
        if (cin >> v) {
            clearInput();
            return v;
        } else {
            cout << "Invalid input. Try again.\n";
            cin.clear();
            clearInput();
        }
    }
}

float safeReadFloat(const char* prompt) {
    float v;
    while (true) {
        cout << prompt;
        if (cin >> v) {
            clearInput();
            return v;
        } else {
            cout << "Invalid input. Try again.\n";
            cin.clear();
            clearInput();
        }
    }
}

void toLowerCopy(char* dest, const char* src) {
    int i = 0;
    while (src[i] != '\0' && i < 49) {
        dest[i] = (char)tolower((unsigned char)src[i]);
        i++;
    }
    dest[i] = '\0';
}

void loadInventoryBinary(Item*& itemsRef, int& totalRef) {
    ifstream fin("inventory.dat", ios::binary);
    if (!fin.is_open()) {
        totalRef = 0;
        itemsRef = nullptr;
        return;
    }
    fin.read((char*)&totalRef, sizeof(totalRef));
    if (totalRef > 0) {
        itemsRef = new Item[totalRef];
        fin.read((char*)itemsRef, sizeof(Item) * totalRef);
    } else {
        itemsRef = nullptr;
    }
    fin.close();
}

#include <iomanip> // add this at the top

void exportInventoryText() {
    ofstream fout("inventory.txt");
    if (!fout.is_open()) { cout << "Failed to create inventory.txt\n"; return; }

    fout << "===== INVENTORY LIST =====\n";
    fout << left << setw(5) << "ID" 
         << left << setw(25) << "Name" 
         << left << setw(10) << "Quantity" 
         << left << setw(10) << "Price" << "\n";

    for (int i = 0; i < totalItems; ++i) {
        fout << left << setw(5) << items[i].id
             << left << setw(25) << items[i].name
             << left << setw(10) << items[i].quantity
             << left << setw(10) << items[i].price << "\n";
    }

    fout.close();
    cout << "inventory.txt exported.\n";
}

void saveInventoryBinary(Item* itemsRef, int totalRef) {
    exportInventoryText();
    ofstream fout("inventory.dat", ios::binary);
    if (!fout.is_open()) return;
    fout.write((char*)&totalRef, sizeof(totalRef));
    if (totalRef > 0) fout.write((char*)itemsRef, sizeof(Item) * totalRef);
    fout.close();
}

int findIndexByID(Item* itemsRef, int totalRef, int id) {
    for (int i = 0; i < totalRef; ++i) if (itemsRef[i].id == id) return i;
    return -1;
}

int findIndexByName(Item* itemsRef, int totalRef, const char* name) {
    char lowerName[50];
    toLowerCopy(lowerName, name);
    for (int i = 0; i < totalRef; ++i) {
        char lowerItem[50];
        toLowerCopy(lowerItem, itemsRef[i].name);
        if (strstr(lowerItem, lowerName) != nullptr) return i;
    }
    return -1;
}

void resizeArray(Item*& itemsRef, int& totalRef, int newSize) {
    if (newSize <= 0) {
        delete[] itemsRef;
        itemsRef = nullptr;
        totalRef = 0;
        return;
    }
    Item* temp = new Item[newSize];
    int copyCount = (totalRef < newSize) ? totalRef : newSize;
    for (int i = 0; i < copyCount; ++i) temp[i] = itemsRef[i];
    delete[] itemsRef;
    itemsRef = temp;
}

void inputNewItem(Item& it) {
    while (true) {
        it.id = safeReadInt("Enter ID: ");
        if (findIndexByID(items, totalItems, it.id) == -1) break;
        cout << "ID already exists. Enter a unique ID.\n";
    }
    clearInput();
    cout << "Enter Name: ";
    cin.getline(it.name, 50);
    it.quantity = safeReadInt("Enter Quantity: ");
    it.price = safeReadFloat("Enter Price: ");
}

void addItem() {
    resizeArray(items, totalItems, totalItems + 1);
    inputNewItem(items[totalItems]);
    totalItems++;
    cout << "Item added.\n";
}

void deleteItem() {
    int id = safeReadInt("Enter ID to delete: ");
    int idx = findIndexByID(items, totalItems, id);
    if (idx == -1) { cout << "Item not found.\n"; return; }
    for (int i = idx; i < totalItems - 1; ++i) items[i] = items[i + 1];
    resizeArray(items, totalItems, totalItems - 1);
    totalItems--;
    cout << "Item deleted.\n";
}

void updateItem() {
    int id = safeReadInt("Enter ID to update: ");
    int idx = findIndexByID(items, totalItems, id);
    if (idx == -1) { cout << "Item not found.\n"; return; }

    cout << "Enter new values (leave name blank to keep current):\n";
    cout << "Current Name: " << items[idx].name << "\n";

    clearInput(); 
    char newName[50];
    cout << "New Name: ";
    cin.getline(newName, 50);
    if (newName[0] != '\0') strcpy(items[idx].name, newName);

    cout << "Current Quantity: " << items[idx].quantity << "\n";
    int q = safeReadInt("New Quantity: ");
    items[idx].quantity = q;

    cout << "Current Price: " << items[idx].price << "\n";
    float p = safeReadFloat("New Price: ");
    items[idx].price = p;

    cout << "Item updated.\n";
}

void printItem(const Item& it) {
    cout << "ID: " << it.id << " | Name: " << it.name << " | Qty: " << it.quantity << " | Price: " << it.price << "\n";
}

void viewAllItems() {
    if (totalItems == 0) { cout << "No items.\n"; return; }
    for (int i = 0; i < totalItems; ++i) printItem(items[i]);
}

void searchByID() {
    int id = safeReadInt("Enter ID to search: ");
    int idx = findIndexByID(items, totalItems, id);
    if (idx == -1) { cout << "Item not found.\n"; return; }
    printItem(items[idx]);
}

void searchByName() {
    char key[50];
    cout << "Enter name keyword: ";
    cin.ignore(); 
    cin.getline(key, 50);
    bool found = false;
    for (int i = 0; i < totalItems; ++i) {
        char lowItem[50], lowKey[50];
        toLowerCopy(lowItem, items[i].name);
        toLowerCopy(lowKey, key);
        if (strstr(lowItem, lowKey) != nullptr) { printItem(items[i]); found = true; }
    }
    if (!found) cout << "No matching items.\n";
}

void sortByPrice() {
    for (int i = 0; i < totalItems - 1; ++i)
        for (int j = i + 1; j < totalItems; ++j)
            if (items[i].price > items[j].price) {
                Item t = items[i];
                items[i] = items[j];
                items[j] = t;
            }
    cout << "Sorted by price.\n";
}

void sortByQuantity() {
    for (int i = 0; i < totalItems - 1; ++i)
        for (int j = i + 1; j < totalItems; ++j)
            if (items[i].quantity > items[j].quantity) {
                Item t = items[i];
                items[i] = items[j];
                items[j] = t;
            }
    cout << "Sorted by quantity.\n";
}

void saveReceiptToFile(const Item& it, int qty) {
    ofstream fout("receipt.txt");
    if (!fout.is_open()) return;
    fout << "===== RECEIPT =====\n";
    fout << "Item: " << it.name << "\n";
    fout << "Quantity: " << qty << "\n";
    fout << "Price: " << it.price << "\n";
    fout << "Total: " << (it.price * qty) << "\n";
    fout.close();
}

void sellItem() {
    int id = safeReadInt("Enter ID to sell: ");
    int idx = findIndexByID(items, totalItems, id);
    if (idx == -1) { cout << "Item not found.\n"; return; }
    int qty = safeReadInt("Enter quantity to sell: ");
    if (qty <= 0) { cout << "Invalid quantity.\n"; return; }
    if (items[idx].quantity < qty) { cout << "Not enough stock.\n"; return; }
    items[idx].quantity -= qty;
    saveReceiptToFile(items[idx], qty);
    cout << "Sale completed. receipt.txt saved.\n";
}

void pauseScreen() {
    cout << "Press Enter to continue...";
    clearInput();
}

int menu() {
    cout << "\n====== INVENTORY MENU ======\n";
    cout << "1. Add Item\n2. Delete Item\n3. Update Item\n4. Sell Item\n5. Search by ID\n6. Search by Name\n7. Sort by Price\n8. Sort by Quantity\n9. View All Items\n10. Save & Exit\n";
    int c = safeReadInt("Enter choice: ");
    return c;
}

int main() {
    loadInventoryBinary(items, totalItems);
    while (true) {
        int choice = menu();
        switch (choice) {
            case 1: addItem(); break;
            case 2: deleteItem(); break;
            case 3: updateItem(); break;
            case 4: sellItem(); break;
            case 5: searchByID(); break;
            case 6: searchByName(); break;
            case 7: sortByPrice(); break;
            case 8: sortByQuantity(); break;
            case 9: viewAllItems(); break;
            case 10: saveInventoryBinary(items, totalItems); delete[] items; return 0;
            default: cout << "Invalid choice.\n"; break;
        }
        pauseScreen();
    }
    return 0;
}

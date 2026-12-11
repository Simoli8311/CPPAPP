#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

struct Item {
    string name;
    int quantity;
};

int getNumber(string prompt, int minimum, int maximum) {
    string input;
    int number;
    char extra;

    while (true) {
        cout << prompt;
        if (!getline(cin, input)) {
            return -1;
        }

        stringstream ss(input);
        if (ss >> number && !(ss >> extra) && number >= minimum && number <= maximum) {
            return number;
        }

        cout << "Enter a whole number between " << minimum << " and " << maximum << ".\n";
    }
}

string getName() {
    string name;

    while (true) {
        cout << "Enter product name: ";
        if (!getline(cin, name)) {
            return "";
        }
        if (name.find_first_not_of(" \t") != string::npos) {
            return name;
        }
        cout << "Product name cannot be empty.\n";
    }
}

int findItem(const vector<Item>& inventory, string name) {
    for (int i = 0; i < static_cast<int>(inventory.size()); i++) {
        if (inventory[i].name == name) {
            return i;
        }
    }
    return -1;
}

void loadInventory(vector<Item>& inventory) {
    ifstream file("inventory.txt");
    Item item;

    while (file >> quoted(item.name) >> item.quantity) {
        inventory.push_back(item);
    }
}

void saveInventory(const vector<Item>& inventory) {
    ofstream file("inventory.txt");

    if (!file) {
        cout << "Error saving inventory.\n";
        return;
    }

    for (const Item& item : inventory) {
        file << quoted(item.name) << " " << item.quantity << endl;
    }
}

void viewInventory(const vector<Item>& inventory) {
    if (inventory.empty()) {
        cout << "Inventory is empty.\n";
        return;
    }

    cout << left << setw(25) << "Product" << "Quantity\n";
    cout << string(35, '-') << endl;
    for (const Item& item : inventory) {
        cout << left << setw(25) << item.name << item.quantity << endl;
    }
}

void addItem(vector<Item>& inventory) {
    Item item;
    item.name = getName();
    if (item.name.empty()) {
        return;
    }

    if (findItem(inventory, item.name) != -1) {
        cout << "Product already exists. Use Update Quantity instead.\n";
        return;
    }

    item.quantity = getNumber("Enter quantity: ", 0, 1000000);
    if (item.quantity == -1) {
        return;
    }

    inventory.push_back(item);
    saveInventory(inventory);
    cout << "Product added.\n";
}

void searchItem(const vector<Item>& inventory) {
    string name = getName();
    int index = findItem(inventory, name);

    if (index == -1) {
        cout << "Product not found.\n";
    } else {
        cout << "Product: " << inventory[index].name << endl;
        cout << "Quantity: " << inventory[index].quantity << endl;
    }
}

void updateItem(vector<Item>& inventory) {
    string name = getName();
    int index = findItem(inventory, name);

    if (index == -1) {
        cout << "Product not found.\n";
        return;
    }

    cout << "Current quantity: " << inventory[index].quantity << endl;
    int quantity = getNumber("Enter new quantity: ", 0, 1000000);
    if (quantity == -1) {
        return;
    }

    inventory[index].quantity = quantity;
    saveInventory(inventory);
    cout << "Quantity updated.\n";
}

int main() {
    vector<Item> inventory;
    loadInventory(inventory);
    int choice;

    do {
        cout << "\nInventory management system\n";
        cout << "1. View Inventory\n";
        cout << "2. Add Product\n";
        cout << "3. Search Product\n";
        cout << "4. Update Quantity\n";
        cout << "5. Exit\n";
        choice = getNumber("Enter choice: ", 1, 5);

        switch (choice) {
            case 1:
                viewInventory(inventory);
                break;
            case 2:
                addItem(inventory);
                break;
            case 3:
                searchItem(inventory);
                break;
            case 4:
                updateItem(inventory);
                break;
            case 5:
                cout << "Goodbye!\n";
                break;
        }
    } while (choice != 5 && choice != -1);

    return 0;
}

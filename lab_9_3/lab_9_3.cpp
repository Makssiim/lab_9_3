#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>

using namespace std;

struct Product {
    string name;
    string shop;
    double price;
    int quantity;
    string unit;
};

// ===== ƒÀﬂ UNIT TEST =====

// ‰Ó‰‡‚‡ÌÌˇ ·ÂÁ cin
void addManual(Product*& p, int& n, Product newP) {
    Product* temp = new Product[n + 1];

    for (int i = 0; i < n; i++)
        temp[i] = p[i];

    temp[n] = newP;

    delete[] p;
    p = temp;
    n++;
}

// ÔÓ¯ÛÍ (Í≥Î¸Í≥ÒÚ¸)
int countByShop(Product* p, int n, string shop) {
    int count = 0;
    for (int i = 0; i < n; i++)
        if (p[i].shop == shop)
            count++;
    return count;
}

int countByPrice(Product* p, int n, double minP, double maxP) {
    int count = 0;
    for (int i = 0; i < n; i++)
        if (p[i].price >= minP && p[i].price <= maxP)
            count++;
    return count;
}

// ===== Œ—ÕŒ¬Õ≤ ‘”Õ ÷≤Ø =====

void print(Product* p, int n) {
    cout << "\n-------------------------------------------------------------\n";
    cout << "| # | Name | Shop | Price | Qty | Unit |\n";
    cout << "-------------------------------------------------------------\n";

    for (int i = 0; i < n; i++) {
        cout << "| " << setw(2) << i + 1
            << " | " << setw(6) << p[i].name
            << " | " << setw(6) << p[i].shop
            << " | " << setw(5) << p[i].price
            << " | " << setw(3) << p[i].quantity
            << " | " << setw(6) << p[i].unit << " |\n";
    }

    cout << "-------------------------------------------------------------\n";
}

void add(Product*& p, int& n) {
    Product newP;

    cout << "Name: ";
    cin >> newP.name;

    cout << "Shop: ";
    cin >> newP.shop;

    cout << "Price: ";
    cin >> newP.price;

    cout << "Quantity: ";
    cin >> newP.quantity;

    cout << "Unit: ";
    cin >> newP.unit;

    addManual(p, n, newP);
}

void remove(Product*& p, int& n, int index) {
    if (index < 0 || index >= n) return;

    Product* temp = new Product[n - 1];

    for (int i = 0, j = 0; i < n; i++) {
        if (i != index)
            temp[j++] = p[i];
    }

    delete[] p;
    p = temp;
    n--;
}

void edit(Product* p, int n, int index) {
    if (index < 0 || index >= n) return;

    cout << "New name: ";
    cin >> p[index].name;

    cout << "New shop: ";
    cin >> p[index].shop;

    cout << "New price: ";
    cin >> p[index].price;

    cout << "New quantity: ";
    cin >> p[index].quantity;

    cout << "New unit: ";
    cin >> p[index].unit;
}

void sortByShop(Product* p, int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (p[j].shop > p[j + 1].shop)
                swap(p[j], p[j + 1]);
}

void sortByPrice(Product* p, int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (p[j].price > p[j + 1].price)
                swap(p[j], p[j + 1]);
}

void findByShop(Product* p, int n, string shop) {
    for (int i = 0; i < n; i++)
        if (p[i].shop == shop)
            cout << p[i].name << " " << p[i].price << endl;
}

void findByPrice(Product* p, int n, double minP, double maxP) {
    for (int i = 0; i < n; i++)
        if (p[i].price >= minP && p[i].price <= maxP)
            cout << p[i].name << " " << p[i].price << endl;
}

void saveToFile(Product* p, int n, string filename) {
    ofstream f(filename);

    for (int i = 0; i < n; i++)
        f << p[i].name << " " << p[i].shop << " "
        << p[i].price << " " << p[i].quantity << " "
        << p[i].unit << endl;

    f.close();
}

void loadFromFile(Product*& p, int& n, string filename) {
    ifstream f(filename);

    n = 0;
    Product temp[100];

    while (f >> temp[n].name >> temp[n].shop >>
        temp[n].price >> temp[n].quantity >> temp[n].unit)
        n++;

    delete[] p;
    p = new Product[n];

    for (int i = 0; i < n; i++)
        p[i] = temp[i];

    f.close();
}

void menu(Product*& p, int& n) {
    int choice;

    do {
        cout << "\n1-Show\n2-Add\n3-Delete\n4-Edit\n5-Sort shop\n6-Sort price\n7-Find shop\n8-Find price\n9-Save\n10-Load\n0-Exit\n";
        cin >> choice;

        if (choice == 1) print(p, n);
        else if (choice == 2) add(p, n);
        else if (choice == 3) {
            int i; cin >> i;
            remove(p, n, i - 1);
        }
        else if (choice == 4) {
            int i; cin >> i;
            edit(p, n, i - 1);
        }
        else if (choice == 5) sortByShop(p, n);
        else if (choice == 6) sortByPrice(p, n);
        else if (choice == 7) {
            string s; cin >> s;
            findByShop(p, n, s);
        }
        else if (choice == 8) {
            double a, b; cin >> a >> b;
            findByPrice(p, n, a, b);
        }
        else if (choice == 9) {
            string f; cin >> f;
            saveToFile(p, n, f);
        }
        else if (choice == 10) {
            string f; cin >> f;
            loadFromFile(p, n, f);
        }

    } while (choice != 0);
}


int main() {
    int n = 0;
    Product* p = nullptr;

    menu(p, n);

    delete[] p;
    return 0;
}

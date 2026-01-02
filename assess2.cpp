#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

// Product class
class Product {
public:
    int code;
    string name;
    string category;
    double price;
    int stock;

    Product(int c, string n, string cat, double p, int s) {
        code = c;
        name = n;
        category = cat;
        price = p;
        stock = s;
    }
};

// Display menu
void displayMenu(const vector<Product>& products) {
    cout << "\n====== VENDING MACHINE ======\n";

    string currentCategory = "";
    for (const auto& p : products) {
        if (p.category != currentCategory) {
            currentCategory = p.category;
            cout << "\n[" << currentCategory << "]\n";
        }

        cout << p.code << ". " << p.name
             << " (£" << fixed << setprecision(2) << p.price << ")"
             << " | Stock: " << p.stock << endl;
    }
}

// Find product by code
int findProduct(const vector<Product>& products, int code) {
    for (size_t i = 0; i < products.size(); i++) {
        if (products[i].code == code) {
            return i;
        }
    }
    return -1;
}

int main() {
    vector<Product> products = {
        Product(1, "Cola", "Drinks", 1.50, 5),
        Product(2, "Water", "Drinks", 1.00, 5),
        Product(3, "Coffee", "Hot Drinks", 2.00, 3),
        Product(4, "Chocolate Bar", "Snacks", 1.20, 4),
        Product(5, "Crisps", "Snacks", 1.00, 2)
    };

    char continueShopping = 'y';

    while (continueShopping == 'y') {
        displayMenu(products);

        int choice;
        cout << "\nEnter product code: ";
        cin >> choice;

        int index = findProduct(products, choice);
        if (index == -1) {
            cout << "Invalid selection.\n";
            continue;
        }

        if (products[index].stock <= 0) {
            cout << "Sorry, this item is out of stock.\n";
            continue;
        }

        double money;
        cout << "Insert money (£): ";
        cin >> money;

        if (money < products[index].price) {
            cout << "Not enough money inserted.\n";
            continue;
        }

        double change = money - products[index].price;
        products[index].stock--;

        cout << "\nDispensing: " << products[index].name << endl;
        cout << "Change returned: £" << fixed << setprecision(2) << change << endl;

        // Simple recommendation
        if (products[index].category == "Drinks") {
            cout << "Suggestion: Would you like a snack with your drink?\n";
        }

        cout << "\nWould you like to buy another item? (y/n): ";
        cin >> continueShopping;
    }

    cout << "\nThank you for using the vending machine.\n";
    return 0;
}
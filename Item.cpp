#include "Item.h"

Item::Item(std::string n, int q, double p){
    name = n;
    quantity = q;
    price = p;
}

void Item::print() const {
    std::cout << name << " | Qty: " << quantity << " | R " << price << std::endl;
}

void addItem(std::vector<Item>& stock){
    std::string name;
    int quantity;
    double price;

    std::cout << "Enter item name: ";
    std::getline(std::cin, name);

    if (findItem(stock, name) != -1){
        std::cout << "Item already exists. Use restock instead." << std::endl;
        return;
    }

    std::cout << "Enter quantity: ";
    std::cin >> quantity;

    std::cout << "Enter price: ";
    std::cin >> price;
    std::cin.ignore();

    stock.push_back(Item(name, quantity, price));
    std::cout << "Item added!" << std::endl;
}

void listItem(const std::vector<Item>& stock){
    if (stock.empty()){
        std::cout << "No items in stock yet." << std::endl;
        return;
    }

    for (size_t i = 0; i < stock.size(); i++){
        stock[i].print();
    }
}

std::string Item::getName() const {
    return name;
}

int Item::getQuantity() const {
    return quantity;
}

double Item::getPrice() const {
    return price;
}

bool Item::sell(int amount){
    if (amount <= 0 || amount > quantity) return false;

    quantity -= amount;

    return true;
}

void sellItem(std::vector<Item>& stock){
    std::string name;
    int quantity;

    std::cout << "Enter item name: ";
    std::getline(std::cin, name);

    std::cout << "Enter quantity: ";
    std::cin >> quantity;
    std::cin.ignore();

    int index = findItem(stock, name);

    if (index == -1){
        std::cout << "Item not found." << std::endl;
        return;
    }

    if (stock[index].sell(quantity)){
        std::cout << "Sold!" << std::endl;
    } else {
        std::cout << "Not enough stock." << std::endl;
    }
}

bool Item::restock(int amount){
    if (amount <= 0) return false;

    quantity += amount;
    return true;
}

void restockItem(std::vector<Item>& stock){
    std::string name;
    int amount;

    std::cout << "Enter item name: ";
    std::getline(std::cin, name);

    std::cout << "Enter amount to add: ";
    std::cin >> amount;
    std::cin.ignore();

    int index = findItem(stock, name);

    if (index == -1){
        std::cout << "Item not found." << std::endl;
        return;
    }

    if (stock[index].restock(amount)){
        std::cout << "Restocked! New quantity: " << stock[index].getQuantity() << std::endl;
    } else {
        std::cout << "Amount must be more than zero." << std::endl;
    }
}

int findItem(const std::vector<Item>& stock, const std::string& name){
    for (size_t i = 0; i < stock.size(); i++){
        if (stock[i].getName() == name){
            return (int)i;
        }
    }
    return -1;
}

void saveFromFile(const std::vector<Item>& stock, const std::string& filename){
    std::ofstream file(filename.c_str());

    if (!file){
        std::cout << "Could not save from file." << std::endl;
        return;
    }

    for (size_t i = 0; i < stock.size(); i++){
    file << stock[i].getName() << std::endl;
    file << stock[i].getQuantity() << std::endl;
    file << stock[i].getPrice() << std::endl;
    }
}

void loadFromFile(std::vector<Item>& stock, const std::string& filename){
    std::ifstream file(filename.c_str());

    if (!file) return;

    std::string name;
    int quantity;
    double price;

    while (std::getline(file, name)){
        file >> quantity;
        file >> price;
        file.ignore();
        stock.push_back(Item(name, quantity, price));
    }
}
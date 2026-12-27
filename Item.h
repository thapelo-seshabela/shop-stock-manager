#ifndef ITEM_H
#define ITEM_H
#include <string>
#include <iostream>
#include <vector>
#include <fstream>

class Item {
    private:
        std::string name;
        int quantity;
        double price;
    public:
        Item(std::string, int, double);
        void print() const;
        std::string getName() const;
        int getQuantity() const;
        double getPrice() const;
        bool sell(int);
        bool restock(int);
};

void addItem(std::vector<Item>&);
void listItem(const std::vector<Item>&);
void sellItem(std::vector<Item>&);
void restockItem(std::vector<Item>&);
int findItem(const std::vector<Item>&, const std::string&);
void saveFromFile(const std::vector<Item>&, const std::string&);
void loadFromFile(std::vector<Item>&, const std::string&);

#endif 
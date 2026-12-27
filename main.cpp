#include <iostream>
#include "Item.h"

int main(){
    std::vector<Item> stock;
    loadFromFile(stock, "stock.txt");
    int choice;

    while (choice != 5){
        std::cout << "--- Shop Manager ---" << std::endl;
        std::cout << "1. Add item:" << std::endl;
        std::cout << "2. Show item" << std::endl;
        std::cout << "3. Sell item" << std::endl;
        std::cout << "4. Restock item" << std::endl;
        std::cout << "5. Exit." << std::endl;
        std::cout << "Choose an option: ";
        std::cin >> choice;
        std::cin.ignore();

        switch (choice){
            case 1:
                addItem(stock);
                break;
            case 2:
                listItem(stock);
                break;
            case 3:
                sellItem(stock);
                break;
            case 4:
                restockItem(stock);
                break;
            case 5: 
                saveFromFile(stock, "stock.txt");
                std::cout << "Good bye!" << std::endl;
                break;
            default:
                std::cout << "Invalid option, try again." << std::endl;
        }
    }

    return 0;
}
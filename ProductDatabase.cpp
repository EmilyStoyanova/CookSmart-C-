#include "ProductDatabase.h"
#include <iostream>


void ProductDatabase::addProduct(const Product& product) {
    products.push_back(product);
}


void ProductDatabase::showAllProducts() const {

    if (products.empty()) {
        std::cout << "No products available." << std::endl;
        return;
    }

    for (const Product& product : products) {
        product.print();
        std::cout << "-------------------" << std::endl;
    }
}

Product* ProductDatabase::findProductByName(const std::string& name) {

    for (Product& product : products) {

        if (product.getName() == name) {
            return &product;
        }
    }

    return nullptr;
}

void ProductDatabase::saveToFile(
    const std::string& filename) const {

    std::ofstream outFile(filename);

    if (!outFile.is_open()) {
        std::cout << "Error opening file."
            << std::endl;
        return;
    }

    for (const Product& product : products) {

        outFile
            << product.getName() << " "
            << product.getCaloriesPer100g() << " "
            << product.getProtein() << " "
            << product.getCarbs() << " "
            << product.getFat()
            << std::endl;
    }

    outFile.close();

    std::cout << "Products saved successfully."
        << std::endl;
    std::cout << std::endl;
}

void ProductDatabase::loadFromFile(
    const std::string& filename) {

    std::ifstream inFile(filename);

    if (!inFile.is_open()) {
        std::cout << "Error opening file."
            << std::endl;
        return;
    }

    products.clear();

    std::string name;
    double calories;
    double protein;
    double carbs;
    double fat;

    while (inFile >> name
        >> calories
        >> protein
        >> carbs
        >> fat) {

        Product product(name,
            calories,
            protein,
            carbs,
            fat);

        products.push_back(product);
    }

    inFile.close();

    std::cout << "Products loaded successfully."
        << std::endl;
    std::cout << std::endl;
}
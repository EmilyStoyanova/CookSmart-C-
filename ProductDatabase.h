#pragma once
#include <vector>
#include <fstream>
#include "Product.h"

class ProductDatabase {
private:
    std::vector<Product> products;

public:
    void addProduct(const Product& product);

    void showAllProducts() const;

    Product* findProductByName(const std::string& name);

    void saveToFile(const std::string& filename) const;

    void loadFromFile(const std::string& filename);
};

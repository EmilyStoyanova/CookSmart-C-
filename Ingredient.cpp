#include "Ingredient.h"
#include <iostream>

Ingredient::Ingredient() {
    product = nullptr;
    grams = 0;
}

Ingredient::Ingredient(Product* product, double grams) {
    this->product = product;
    this->grams = grams;
}

Product* Ingredient::getProduct() const {
    return product;
}

double Ingredient::getGrams() const {
    return grams;
}

void Ingredient::print() const {

    if (product != nullptr) {
        std::cout << product->getName()
            << " - "
            << grams
            << " g"
            << std::endl;
    }
}
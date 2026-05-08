#pragma once
#include "Product.h"

class Ingredient {
private:
    Product* product;
    double grams;

public:
    Ingredient();

    Ingredient(Product* product, double grams);

    Product* getProduct() const;

    double getGrams() const;

    void print() const;
};
#pragma once
#include<iostream>
#include <string>

class Product {
private:
    std::string name;
    double caloriesPer100g;
    double protein;
    double carbs;
    double fat;

public:
    Product();
    Product(std::string name, double calories, double protein, double carbs, double fat);

    std::string getName() const;
    double getCaloriesPer100g() const;
    double getProtein() const;
    double getCarbs() const;
    double getFat() const;

    void print() const;
};
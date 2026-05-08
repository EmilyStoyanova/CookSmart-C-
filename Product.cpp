#include "Product.h"


Product::Product() {
    name = "";
    caloriesPer100g = 0;
    protein = 0;
    carbs = 0;
    fat = 0;
}


Product::Product(std::string name,
    double caloriesPer100g,
    double protein,
    double carbs,
    double fat) {

    this->name = name;
    this->caloriesPer100g = caloriesPer100g;
    this->protein = protein;
    this->carbs = carbs;
    this->fat = fat;
}


std::string Product::getName() const {
    return name;
}

double Product::getCaloriesPer100g() const {
    return caloriesPer100g;
}

double Product::getProtein() const {
    return protein;
}

double Product::getCarbs() const {
    return carbs;
}

double Product::getFat() const {
    return fat;
}


void Product::print() const {
    std::cout << "Product: " << name << std::endl;
    std::cout << "Calories: " << caloriesPer100g << " kcal" << std::endl;
    std::cout << "Protein: " << protein << " g" << std::endl;
    std::cout << "Carbs: " << carbs << " g" << std::endl;
    std::cout << "Fat: " << fat << " g" << std::endl;
}

#include "Recipe.h"
#include <iostream>

Recipe::Recipe() {
    name = "";
}

Recipe::Recipe(const std::string& name) {
    this->name = name;
}

std::string Recipe::getName() const {
    return name;
}

std::vector<Ingredient> Recipe::getIngredients() const {
    return ingredients;
}

void Recipe::addIngredient(const Ingredient& ingredient) {
    ingredients.push_back(ingredient);
}

void Recipe::print() const {

    std::cout << "Recipe: " << name << std::endl;

    std::cout << "Ingredients:" << std::endl;

    for (const Ingredient& ingredient : ingredients) {
        ingredient.print();
    }
}

double Recipe::calculateTotalCalories() const
{
    double totalCalories = 0;

    for (const Ingredient& ingredient : ingredients) {

        Product* product = ingredient.getProduct();

        double calories =
            (product->getCaloriesPer100g() *
                ingredient.getGrams()) / 100.0;

        totalCalories += calories;
    }

    return totalCalories;
}

double Recipe::calculateTotalProtein() const {

    double totalProtein = 0;

    for (const Ingredient& ingredient : ingredients) {

        Product* product = ingredient.getProduct();

        double protein =
            (product->getProtein() *
                ingredient.getGrams()) / 100.0;

        totalProtein += protein;
    }

    return totalProtein;
}

double Recipe::calculateTotalCarbs() const {

    double totalCarbs = 0;

    for (const Ingredient& ingredient : ingredients) {

        Product* product = ingredient.getProduct();

        double carbs =
            (product->getCarbs() *
                ingredient.getGrams()) / 100.0;

        totalCarbs += carbs;
    }

    return totalCarbs;
}

double Recipe::calculateTotalFat() const {

    double totalFat = 0;

    for (const Ingredient& ingredient : ingredients) {

        Product* product = ingredient.getProduct();

        double fat =
            (product->getFat() *
                ingredient.getGrams()) / 100.0;

        totalFat += fat;
    }

    return totalFat;
}

void Recipe::printNutrition() const {

    std::cout
        << "\n===== Nutrition Information ====="
        << std::endl;

    std::cout
        << "Total calories: "
        << calculateTotalCalories()
        << " kcal"
        << std::endl;

    std::cout
        << "Total weight: "
        << calculateTotalWeight()
        << " g"
        << std::endl;

    std::cout
        << "Calories per 100g: "
        << calculateCaloriesPer100g()
        << " kcal"
        << std::endl;

    std::cout
        << "Total protein: "
        << calculateTotalProtein()
        << " g"
        << std::endl;

    std::cout
        << "Total carbs: "
        << calculateTotalCarbs()
        << " g"
        << std::endl;

    std::cout
        << "Total fat: "
        << calculateTotalFat()
        << " g"
        << std::endl;
}

double Recipe::calculateTotalWeight() const {

    double totalWeight = 0;

    for (const Ingredient& ingredient : ingredients) {
        totalWeight += ingredient.getGrams();
    }

    return totalWeight;
}

double Recipe::calculateCaloriesPer100g() const {

    double totalWeight = calculateTotalWeight();

    if (totalWeight == 0) {
        return 0;
    }

    return calculateTotalCalories() * 100 / totalWeight;
}

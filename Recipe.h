#pragma once
#include <vector>
#include <string>
#include "Ingredient.h"

class Recipe {
private:
    std::string name;
    std::vector<Ingredient> ingredients;

public:
    Recipe();

    Recipe(const std::string& name);

    std::string getName() const;

    std::vector<Ingredient> getIngredients() const;

    void addIngredient(const Ingredient& ingredient);

    void print() const;

    double calculateTotalCalories() const;

    double calculateTotalProtein() const;

    double calculateTotalCarbs() const;

    double calculateTotalFat() const;

    void printNutrition() const;

    double calculateTotalWeight() const;

    double calculateCaloriesPer100g() const;
};

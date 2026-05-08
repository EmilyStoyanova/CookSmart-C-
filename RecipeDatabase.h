#pragma once
#include "Recipe.h"
#include "ProductDatabase.h"

struct RecipeMatch {
    std::string recipeName;
    double matchPercentage;
    std::vector<std::string> missingIngredients;
};

class RecipeDatabase {
private:
    std::vector<Recipe> recipes;

private:
    bool hasProduct(
        const std::vector<std::string>& availableProducts,
        const std::string& productName) const;

    RecipeMatch calculateMatch(
        const Recipe& recipe,
        const std::vector<std::string>& availableProducts) const;

    void sortMatches(
        std::vector<RecipeMatch>& matches) const;

    void printMatches(
        const std::vector<RecipeMatch>& matches) const;

public:
    void addRecipe(const Recipe& recipe);

    void showAllRecipes() const;

    Recipe* findRecipeByName(const std::string& name);

    void saveToFile(const std::string& filename) const;

    void loadFromFile(
        const std::string& filename,
        ProductDatabase& productDb);

    void findRecipesByIngredients(
        const std::vector<std::string>& availableProducts) const;

    void suggestRecipesByIngredients(
        const std::vector<std::string>& availableProducts) const;
};
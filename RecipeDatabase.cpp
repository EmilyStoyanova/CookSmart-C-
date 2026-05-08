#include "RecipeDatabase.h"
#include <iostream>
#include<fstream>

std::string toLowerCase(std::string text) {

    for (int i = 0; i < text.length(); i++) {

        if (text[i] >= 'A' && text[i] <= 'Z') {

            text[i] = text[i] + 32;
        }
    }

    return text;
}
bool RecipeDatabase::hasProduct(
    const std::vector<std::string>& availableProducts,
    const std::string& productName) const {

    for (const std::string& available :
        availableProducts) {

        if (toLowerCase(available) ==
            toLowerCase(productName)) {

            return true;
        }
    }

    return false;
}
RecipeMatch RecipeDatabase::calculateMatch(
    const Recipe& recipe,
    const std::vector<std::string>& availableProducts) const {

    RecipeMatch match;

    match.recipeName = recipe.getName();

    int matchedIngredients = 0;

    std::vector<Ingredient> ingredients =
        recipe.getIngredients();

    for (const Ingredient& ingredient : ingredients) {

        std::string productName =
            ingredient.getProduct()->getName();

        if (hasProduct(availableProducts,
            productName)) {

            matchedIngredients++;
        }
        else {

            match.missingIngredients
                .push_back(productName);
        }
    }

    match.matchPercentage =
        (double)matchedIngredients /
        ingredients.size() * 100;

    return match;
}
void RecipeDatabase::sortMatches(
    std::vector<RecipeMatch>& matches) const {

    for (int i = 0; i < matches.size(); i++) {

        for (int j = i + 1;
            j < matches.size();
            j++) {

            if (matches[j].matchPercentage >
                matches[i].matchPercentage) {

                RecipeMatch temp = matches[i];
                matches[i] = matches[j];
                matches[j] = temp;
            }
        }
    }
}
void RecipeDatabase::printMatches(
    const std::vector<RecipeMatch>& matches) const {

    for (const RecipeMatch& match : matches) {

        std::cout << "\nRecipe: "
            << match.recipeName
            << std::endl;

        std::cout << "Match: "
            << match.matchPercentage
            << "%"
            << std::endl;

        if (match.missingIngredients.empty()) {

            std::cout
                << "You can cook this recipe!"
                << std::endl;
        }
        else {

            std::cout
                << "Missing ingredients:"
                << std::endl;

            for (const std::string& missing :
                match.missingIngredients) {

                std::cout << "- "
                    << missing
                    << std::endl;
            }
        }

        std::cout
            << "----------------------"
            << std::endl;
    }
}

void RecipeDatabase::addRecipe(const Recipe& recipe) {
    recipes.push_back(recipe);
}


void RecipeDatabase::showAllRecipes() const {

    if (recipes.empty()) {
        std::cout << "No recipes available."
            << std::endl;
        return;
    }

    for (const Recipe& recipe : recipes) {

        recipe.print();

        std::cout << std::endl;

        recipe.printNutrition();

        std::cout << "\n----------------------\n"
            << std::endl;
    }
}


Recipe* RecipeDatabase::findRecipeByName(
    const std::string& name) {

    for (Recipe& recipe : recipes) {

        if (recipe.getName() == name) {
            return &recipe;
        }
    }

    return nullptr;
}

void RecipeDatabase::saveToFile(
    const std::string& filename) const {

    std::ofstream outFile(filename);

    if (!outFile.is_open()) {
        std::cout << "Error opening file."
            << std::endl;
        return;
    }

    for (const Recipe& recipe : recipes) {

        outFile << recipe.getName() << std::endl;

        std::vector<Ingredient> ingredients =
            recipe.getIngredients();

        outFile << ingredients.size()
            << std::endl;

        for (const Ingredient& ingredient : ingredients) {

            Product* product =
                ingredient.getProduct();

            outFile
                << product->getName() << " "
                << ingredient.getGrams()
                << std::endl;
        }

        outFile << std::endl;
    }

    outFile.close();

    std::cout << "Recipes saved successfully."
        << std::endl;
    std::cout << std::endl;
}

void RecipeDatabase::loadFromFile(
    const std::string& filename,
    ProductDatabase& productDb) {

    std::ifstream inFile(filename);

    if (!inFile.is_open()) {
        std::cout << "Error opening file."
            << std::endl;
        return;
    }

    recipes.clear();

    std::string recipeName;

    while (getline(inFile, recipeName)) {

        if (recipeName.empty()) {
            continue;
        }

        int ingredientCount;

        inFile >> ingredientCount;
        inFile.ignore();

        Recipe recipe(recipeName);

        for (int i = 0; i < ingredientCount; i++) {

            std::string productName;
            double grams;

            inFile >> productName >> grams;

            Product* product =
                productDb.findProductByName(productName);

            if (product != nullptr) {

                recipe.addIngredient(
                    Ingredient(product, grams));
            }
        }

        inFile.ignore();

        recipes.push_back(recipe);
    }

    inFile.close();

    std::cout << "Recipes loaded successfully."
        << std::endl;
    std::cout << std::endl;
}

void RecipeDatabase::findRecipesByIngredients(
    const std::vector<std::string>& availableProducts) const {

    bool foundRecipe = false;

    for (const Recipe& recipe : recipes) {

        bool canCook = true;

        std::vector<Ingredient> ingredients =
            recipe.getIngredients();

        for (const Ingredient& ingredient : ingredients) {

            std::string productName =
                ingredient.getProduct()->getName();

            bool hasIngredient = false;

            for (const std::string& available :
                availableProducts) {

                if (available == productName) {
                    hasIngredient = true;
                    break;
                }
            }

            if (!hasIngredient) {
                canCook = false;
                break;
            }
        }

        if (canCook) {

            std::cout << recipe.getName()
                << std::endl;

            foundRecipe = true;
        }
    }

    if (!foundRecipe) {

        std::cout << "No matching recipes found."
            << std::endl;
    }
}

void RecipeDatabase::suggestRecipesByIngredients(
    const std::vector<std::string>& availableProducts) const {

    std::vector<RecipeMatch> matches;

    for (const Recipe& recipe : recipes) {

        matches.push_back(
            calculateMatch(recipe,
                availableProducts));
    }

    sortMatches(matches);

    printMatches(matches);
}
#include <iostream>
#include <vector>
#include <string>

#include "ProductDatabase.h"
#include "RecipeDatabase.h"

int main() {

    ProductDatabase productDb;

    productDb.addProduct(
        Product("Milk", 42, 3.4, 5.0, 1.0));

    productDb.addProduct(
        Product("Egg", 155, 13, 1.1, 11));

    productDb.addProduct(
        Product("Flour", 364, 10, 76, 1));

    productDb.addProduct(
        Product("Cheese", 402, 25, 1.3, 33));

    productDb.saveToFile("products.txt");

    Product* milk =
        productDb.findProductByName("Milk");

    Product* egg =
        productDb.findProductByName("Egg");

    Product* flour =
        productDb.findProductByName("Flour");

    Product* cheese =
        productDb.findProductByName("Cheese");

    Recipe pancakes("Pancakes");

    pancakes.addIngredient(
        Ingredient(milk, 200));

    pancakes.addIngredient(
        Ingredient(egg, 100));

    pancakes.addIngredient(
        Ingredient(flour, 150));

    Recipe omelette("Omelette");

    omelette.addIngredient(
        Ingredient(egg, 150));

    omelette.addIngredient(
        Ingredient(milk, 50));

    omelette.addIngredient(
        Ingredient(cheese, 80));

    RecipeDatabase recipeDb;

    recipeDb.addRecipe(pancakes);
    recipeDb.addRecipe(omelette);

    recipeDb.saveToFile("recipes.txt");

    ProductDatabase loadedProducts;

    loadedProducts.loadFromFile(
        "products.txt");

    RecipeDatabase loadedRecipes;

    loadedRecipes.loadFromFile(
        "recipes.txt",
        loadedProducts);

    std::cout
        << "\n===== ALL RECIPES =====\n";

    loadedRecipes.showAllRecipes();

    std::vector<std::string> availableProducts;

    availableProducts.push_back("milk");
    availableProducts.push_back("EGG");

    std::cout
        << "\n===== SUGGESTED RECIPES =====\n";

    loadedRecipes.suggestRecipesByIngredients(
        availableProducts);

    return 0;
}
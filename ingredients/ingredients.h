#ifndef INGREDIENTS_H
#define INGREDIENTS_H

#include <string>
#include <vector>

const std::string INGREDIENTS_DIR = "ingredients";
const std::string INGREDIENTS_FILE = INGREDIENTS_DIR + "/ingredients.txt";

struct Ingredient
{
    int id;
    std::string name, unit;
    double stock;
    double minimum;
};

void ensureIngredientsFile();
std::vector<Ingredient> loadIngredients();
void saveIngredients(const std::vector<Ingredient> &data);
void showIngredients();
void ingredientMenu();

#endif

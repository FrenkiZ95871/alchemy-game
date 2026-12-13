#include "AlchemySystem.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <ctime>

AlchemySystem::AlchemySystem()
    : gold(60), level(1), xp(0), xpNeededForNextLevel(100),
    critChancePercent(5), buyDiscountPercent(0), sellBonusPercent(0),
    isCrit(false) {}

int AlchemySystem::findIngredientIndex(const std::string& name) {
    for (size_t i = 0; i < ingredients.size(); ++i) {
        if (ingredients[i].name == name) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void AlchemySystem::addIngredient(const Ingredient& ing) {
    int idx = findIngredientIndex(ing.name);
    if (idx != -1) {
        ingredients[idx].amount += ing.amount;
    }
    else {
        ingredients.push_back(ing);
    }
}

std::vector<Ingredient> AlchemySystem::listIngredients() const {
    return ingredients;
}

void AlchemySystem::addRecipe(const Recipe& r) {
    recipes.push_back(r);
}

std::vector<Recipe> AlchemySystem::listRecipes() const {
    return recipes;
}

bool AlchemySystem::hasEnoughIngredients(const Recipe& r) {
    for (const auto& req : r.ingredients) {
        int idx = findIngredientIndex(req.name);
        if (idx == -1 || ingredients[idx].amount < req.amount) {
            return false;
        }
    }
    return true;
}

void AlchemySystem::consumeIngredients(const Recipe& r) {
    for (const auto& req : r.ingredients) {
        int idx = findIngredientIndex(req.name);
        if (idx != -1) {
            ingredients[idx].amount -= req.amount;
        }
    }
}

bool AlchemySystem::tryCraft(const std::string& potionName) {
    const Recipe* targetRecipe = nullptr;
    for (const auto& r : recipes) {
        if (r.potionName == potionName) {
            targetRecipe = &r;
            break;
        }
    }

    if (!targetRecipe) return false;

    if (!hasEnoughIngredients(*targetRecipe)) {
        isCrit = false;
        return false;
    }

    int chance = critChancePercent + (level * 2);
    isCrit = (rand() % 100) < chance;

    consumeIngredients(*targetRecipe);
    craftedPotions.push_back(potionName);

    return true;
}

bool AlchemySystem::sellPotion(const std::string& potionName) {
    auto it = std::find(craftedPotions.begin(), craftedPotions.end(), potionName);
    if (it != craftedPotions.end()) {
        int price = 0;
        for (const auto& r : recipes) {
            if (r.potionName == potionName) {
                price = r.price;
                break;
            }
        }

        int finalPrice = static_cast<int>(price * (1.0 + (sellBonusPercent / 100.0)));
        gold += finalPrice;
        craftedPotions.erase(it);
        return true;
    }
    return false;
}

std::vector<std::string> AlchemySystem::listCraftedPotions() const {
    return craftedPotions;
}

bool AlchemySystem::buyIngredient(const std::string& name, int amount, int cost) {
    if (gold < cost) return false;
    gold -= cost;
    addIngredient(Ingredient(name, amount));
    return true;
}

void AlchemySystem::giveXp(int amount) {
    xp += amount;
    if (xp >= xpNeededForNextLevel) {
        levelUp();
    }
}

void AlchemySystem::levelUp() {
    level++;
    xp -= xpNeededForNextLevel;
    xpNeededForNextLevel = static_cast<int>(xpNeededForNextLevel * 1.5);

    critChancePercent += 2;
    buyDiscountPercent += 1;
    sellBonusPercent += 1;
}

void AlchemySystem::saveGame(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error saving game!" << std::endl;
        return;
    }

    file << "Gold:" << gold << "\n";
    file << "Level:" << level << "\n";
    file << "XP:" << xp << "\n";
    file << "XPNext:" << xpNeededForNextLevel << "\n";

    file << "Ingredients:" << ingredients.size() << "\n";
    for (const auto& ing : ingredients) {
        file << ing.name << ":" << ing.amount << "\n";
    }

    file << "Potions:" << craftedPotions.size() << "\n";
    for (const auto& p : craftedPotions) {
        file << p << "\n";
    }

    file.close();
}

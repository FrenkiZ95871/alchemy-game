#pragma once
#include <string>
#include <vector>
#include <map>

struct Ingredient {
    std::string name;
    int amount;

    Ingredient() : amount(0) {}
    Ingredient(const std::string& n, int a) : name(n), amount(a) {}
};

struct RecipeIngredient {
    std::string name;
    int amount;
};

struct Recipe {
    std::string potionName;
    std::vector<RecipeIngredient> ingredients;
    int price;
    int bonusPrice;
};

class AlchemySystem {
private:
    std::vector<Ingredient> ingredients;
    std::vector<Recipe> recipes;
    std::vector<std::string> craftedPotions;

    int gold;
    int level;
    int xp;
    int xpNeededForNextLevel;

    int critChancePercent;
    int buyDiscountPercent;
    int sellBonusPercent;

    bool isCrit;

    int findIngredientIndex(const std::string& name);

public:
    AlchemySystem();

    // --- Управление ингредиентами ---
    void addIngredient(const Ingredient& ing);
    std::vector<Ingredient> listIngredients() const;
    bool hasEnoughIngredients(const Recipe& r);
    void consumeIngredients(const Recipe& r);

    // --- Управление рецептами ---
    void addRecipe(const Recipe& r);
    std::vector<Recipe> listRecipes() const;

    // --- Игровые действия ---
    bool tryCraft(const std::string& potionName);
    bool sellPotion(const std::string& potionName);
    std::vector<std::string> listCraftedPotions() const;
    bool buyIngredient(const std::string& name, int amount, int cost);

    // --- Прокачка и статистика ---
    void giveXp(int amount);
    void levelUp(); // <--- ВОТ ЭТОГО НЕ ХВАТАЛО!

    int getGold() const { return gold; }
    int getLevel() const { return level; }
    int getXp() const { return xp; }
    int getXpNeededForNextLevel() const { return xpNeededForNextLevel; }

    int getCritChance() const { return critChancePercent; }
    int getBuyDiscount() const { return buyDiscountPercent; }
    int getSellBonus() const { return sellBonusPercent; }

    void saveGame(const std::string& filename);
    bool getIsCrit() const { return isCrit; }
};

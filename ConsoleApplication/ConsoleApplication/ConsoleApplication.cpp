#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <vector>
#include <windows.h>
#include <sstream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include "AlchemySystem.h"

// Конвертер UTF-8 -> sf::String для const char*
sf::String ru(const char* s) {
    std::string str(s);
    return sf::String::fromUtf8(str.begin(), str.end());
}

// Перегрузка для std::string
sf::String ru(const std::string& s) {
    return sf::String::fromUtf8(s.begin(), s.end());
}

const sf::Color COLOR_BG(40, 40, 50);
const sf::Color COLOR_TEXT(230, 230, 240);
const sf::Color COLOR_GOLD(255, 215, 0);
const sf::Color COLOR_GRAY(180, 180, 190);
const sf::Color COLOR_BTN(60, 60, 80);
const sf::Color COLOR_BTN_HOVER(80, 80, 95);

const int WIN_W = 1024;
const int WIN_H = 768;

enum Screen { SCR_MAIN, SCR_CRAFT, SCR_SELL, SCR_BUY, SCR_SKILLS, SCR_INVENTORY };

// --- Игровой лог ---
std::vector<sf::String> logMessages;
const size_t MAX_LOG_LINES = 4;

void addLog(const sf::String& msg) {
    logMessages.push_back(msg);
    if (logMessages.size() > MAX_LOG_LINES) {
        logMessages.erase(logMessages.begin());
    }
}

// --- Отрисовка кнопки ---
void drawButton(sf::RenderWindow& window, const sf::FloatRect& rect,
    const sf::String& label, bool isHovered, const sf::Font& font) {
    sf::RectangleShape shape(rect.getSize());
    shape.setPosition(rect.left, rect.top);
    shape.setFillColor(isHovered ? COLOR_BTN_HOVER : COLOR_BTN);
    shape.setOutlineColor(sf::Color(100, 100, 120));
    shape.setOutlineThickness(1.f);
    window.draw(shape);

    sf::Text text(label, font, 18);
    text.setFillColor(COLOR_TEXT);
    float tw = text.getLocalBounds().width;
    float th = text.getLocalBounds().height;
    text.setPosition(
        rect.left + (rect.width - tw) / 2.f,
        rect.top + (rect.height - th) / 2.f - 2.f
    );
    window.draw(text);
}

// --- Константы лаборатории ---
const float LAB_X = 550.f;      // Лаборатория справа
const float LAB_Y = 180.f;
const float TABLE_W = 380.f;    // Ширина стола
const float TABLE_H = 160.f;    // Высота стола

// Цвета лаборатории
const sf::Color COLOR_TABLE(50, 50, 60);
const sf::Color COLOR_GLASS(180, 200, 210, 180);   // Полупрозрачное стекло
const sf::Color COLOR_FLAME(255, 120, 0);          // Оранжевое пламя
const sf::Color COLOR_ROBE(80, 40, 30);            // Тёмно-коричневый плащ
const sf::Color COLOR_SKIN(240, 220, 200);         // Цвет кожи

// --- Отрисовка лаборатории ---
void drawLab(sf::RenderWindow& window) {
    // 1. Стол
    sf::RectangleShape table(sf::Vector2f(TABLE_W, TABLE_H));
    table.setPosition(LAB_X, LAB_Y);
    table.setFillColor(COLOR_TABLE);
    table.setOutlineColor(sf::Color(70, 70, 80));
    table.setOutlineThickness(2.f);
    window.draw(table);

    // 2. Ножки стола
    float legW = 20.f, legH = 80.f;
    sf::RectangleShape legLeft(sf::Vector2f(legW, legH));
    legLeft.setPosition(LAB_X + 20.f, LAB_Y + TABLE_H);
    legLeft.setFillColor(sf::Color(60, 60, 70));
    window.draw(legLeft);

    sf::RectangleShape legRight(sf::Vector2f(legW, legH));
    legRight.setPosition(LAB_X + TABLE_W - 20.f - legW, LAB_Y + TABLE_H);
    legRight.setFillColor(sf::Color(60, 60, 70));
    window.draw(legRight);

    // 3. Котёл
    sf::CircleShape cauldron(45.f);
    cauldron.setPosition(LAB_X + 140.f, LAB_Y - 10.f);
    cauldron.setFillColor(sf::Color(90, 90, 100));
    cauldron.setOutlineColor(sf::Color(120, 120, 130));
    cauldron.setOutlineThickness(2.f);
    window.draw(cauldron);

    // Ручки котла
    sf::CircleShape handleL(12.f);
    handleL.setPosition(cauldron.getPosition().x - 15.f, cauldron.getPosition().y + 15.f);
    handleL.setFillColor(sf::Color(80, 80, 90));
    window.draw(handleL);

    sf::CircleShape handleR(12.f);
    handleR.setPosition(cauldron.getPosition().x + 75.f, cauldron.getPosition().y + 15.f);
    handleR.setFillColor(sf::Color(80, 80, 90));
    window.draw(handleR);

    // 4. Пламя под котлом (трапеция, остриём вверх)
    float flameX = LAB_X + 170.f;
    float flameY = LAB_Y + TABLE_H + 10.f;
    sf::ConvexShape flame;
    flame.setPointCount(4);
    flame.setPoint(0, sf::Vector2f(0.f, 0.f));
    flame.setPoint(1, sf::Vector2f(60.f, 0.f));
    flame.setPoint(2, sf::Vector2f(30.f, -60.f));
    flame.setPoint(3, sf::Vector2f(15.f, -20.f));
    flame.setPosition(flameX, flameY);
    flame.setFillColor(COLOR_FLAME);
    window.draw(flame);

    // 5. Колбы (у каждой свой постоянный цвет жидкости — без мерцания)
    const sf::Color liquidColors[3] = {
        sf::Color(60, 180, 90, 200),    // зелёная
        sf::Color(150, 80, 200, 200),   // фиолетовая
        sf::Color(80, 120, 220, 200)    // синяя
    };

    for (int i = 0; i < 3; ++i) {
        float offsetX = (i - 1) * 80.f;
        sf::CircleShape flaskTop(20.f);
        flaskTop.setPosition(LAB_X + 260.f + offsetX, LAB_Y + 30.f);
        flaskTop.setFillColor(COLOR_GLASS);
        window.draw(flaskTop);

        sf::CircleShape liquid(16.f);
        liquid.setPosition(LAB_X + 264.f + offsetX, LAB_Y + 34.f);
        liquid.setFillColor(liquidColors[i]);
        window.draw(liquid);
    }
}

// --- Отрисовка алхимика ---
void drawAlchemist(sf::RenderWindow& window) {
    float ax = LAB_X - 160.f; // Слева от стола
    float ay = LAB_Y + 20.f;

    // Плащ (прямоугольник)
    sf::RectangleShape robe(sf::Vector2f(70.f, 110.f));
    robe.setPosition(ax + 10.f, ay + 35.f);
    robe.setFillColor(COLOR_ROBE);
    robe.setOutlineColor(sf::Color(40, 25, 20));
    robe.setOutlineThickness(1.f);
    window.draw(robe);

    // Голова (круг)
    sf::CircleShape head(35.f);
    head.setPosition(ax, ay);
    head.setFillColor(COLOR_SKIN);
    head.setOutlineColor(sf::Color(50, 40, 30));
    head.setOutlineThickness(1.5f);
    window.draw(head);

    // Капюшон (треугольник над головой)
    sf::ConvexShape hood;
    hood.setPointCount(3);
    hood.setPoint(0, sf::Vector2f(-10.f, -10.f));
    hood.setPoint(1, sf::Vector2f(40.f, -10.f));
    hood.setPoint(2, sf::Vector2f(15.f, -40.f));
    hood.setPosition(head.getPosition().x, head.getPosition().y - 5.f);
    hood.setFillColor(sf::Color(60, 35, 25));
    window.draw(hood);

    // Руки (линии)
    sf::Vertex leftArm[] = {
        sf::Vertex(sf::Vector2f(ax + 5.f, ay + 60.f), sf::Color::Black),
        sf::Vertex(sf::Vector2f(ax - 30.f, ay + 90.f), sf::Color::Black)
    };
    window.draw(leftArm, 2, sf::Lines);

    sf::Vertex rightArm[] = {
        sf::Vertex(sf::Vector2f(ax + 70.f, ay + 70.f), sf::Color::Black),
        sf::Vertex(sf::Vector2f(ax + 110.f, ay + 80.f), sf::Color::Black)
    };
    window.draw(rightArm, 2, sf::Lines);
}

int main() {
    SetConsoleOutputCP(65001);
    srand(static_cast<unsigned int>(time(nullptr)));

    sf::RenderWindow window(sf::VideoMode(WIN_W, WIN_H), "Alchemy Lab (SFML)");
    window.setFramerateLimit(60);

    AlchemySystem alchemy;

    // Ингредиенты
    alchemy.addIngredient(Ingredient("Трава А", 5));
    alchemy.addIngredient(Ingredient("Минерал Б", 3));
    alchemy.addIngredient(Ingredient("Корень В", 10));
    alchemy.addIngredient(Ingredient("Пыль фей", 2));

    // Рецепты
    Recipe healing;
    healing.potionName = "Зелье лечения";
    healing.ingredients = { {"Трава А", 2}, {"Минерал Б", 1} };
    healing.price = 15;
    healing.bonusPrice = 30;
    alchemy.addRecipe(healing);

    Recipe strength;
    strength.potionName = "Зелье силы";
    strength.ingredients = { {"Корень В", 4}, {"Минерал Б", 2} };
    strength.price = 25;
    strength.bonusPrice = 50;
    alchemy.addRecipe(strength);

    addLog(ru("Добро пожаловать в лабораторию алхимика!"));

    Screen currentScreen = SCR_MAIN;

    sf::Font font;
    if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cout << "[Warning] Font not found. Text may not render.\n";
    }

    struct ShopItem {
        std::string name;
        int amount;
        int cost;
    };
    const std::vector<ShopItem> shop = {
        {"Трава А", 3, 10},
        {"Минерал Б", 2, 15},
        {"Корень В", 5, 8},
        {"Пыль фей", 1, 25}
    };

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2f mpos(
                    static_cast<float>(event.mouseButton.x),
                    static_cast<float>(event.mouseButton.y)
                );
                auto checkBtn = [&](const sf::FloatRect& r) {
                    return r.contains(mpos);
                };

                if (currentScreen == SCR_MAIN) {
                    if (checkBtn(sf::FloatRect(50.f, 150.f, 200.f, 50.f))) {
                        currentScreen = SCR_CRAFT;
                    }
                    else if (checkBtn(sf::FloatRect(50.f, 220.f, 200.f, 50.f))) {
                        currentScreen = SCR_SELL;
                    }
                    else if (checkBtn(sf::FloatRect(50.f, 290.f, 200.f, 50.f))) {
                        currentScreen = SCR_BUY;
                    }
                    else if (checkBtn(sf::FloatRect(50.f, 360.f, 200.f, 50.f))) {
                        currentScreen = SCR_INVENTORY;
                    }
                    else if (checkBtn(sf::FloatRect(50.f, 430.f, 200.f, 50.f))) {
                        currentScreen = SCR_SKILLS;
                    }
                    else if (checkBtn(sf::FloatRect(50.f, 500.f, 200.f, 50.f))) {
                        alchemy.saveGame("save.txt");
                        addLog(ru("Игра сохранена."));
                    }
                }
                else if (currentScreen == SCR_CRAFT) {
                    float y = 180.f;
                    for (const auto& r : alchemy.listRecipes()) {
                        sf::FloatRect rect(50.f, y, 300.f, 45.f);
                        if (checkBtn(rect)) {
                            if (alchemy.tryCraft(r.potionName)) {
                                int xpGain = 20;
                                if (alchemy.getIsCrit()) {
                                    xpGain = 40; // двойной опыт за крит
                                }
                                alchemy.giveXp(xpGain);

                                sf::String msg = ru("Сварено: ") + ru(r.potionName)
                                    + ru(" (+") + sf::String(std::to_string(xpGain))
                                    + ru(" XP)");
                                if (alchemy.getIsCrit()) {
                                    msg += ru(" — КРИТИЧЕСКИЙ УСПЕХ!");
                                }
                                addLog(msg);
                            }
                            else {
                                addLog(ru("Не хватает ингредиентов для: ") + ru(r.potionName));
                            }
                        }
                        y += 55.f;
                    }
                    if (checkBtn(sf::FloatRect(50.f, 650.f, 150.f, 45.f))) {
                        currentScreen = SCR_MAIN;
                    }
                }
                else if (currentScreen == SCR_SELL) {
                    const std::vector<std::string> potions = alchemy.listCraftedPotions();
                    float y = 180.f;
                    for (const auto& p : potions) {
                        sf::FloatRect rect(50.f, y, 300.f, 45.f);
                        if (checkBtn(rect)) {
                            if (alchemy.sellPotion(p)) {
                                addLog(ru("Продано: ") + ru(p));
                                break;
                            }
                        }
                        y += 55.f;
                    }
                    if (checkBtn(sf::FloatRect(50.f, 650.f, 150.f, 45.f))) {
                        currentScreen = SCR_MAIN;
                    }
                }
                else if (currentScreen == SCR_BUY) {
                    float y = 180.f;
                    for (const auto& item : shop) {
                        sf::FloatRect rect(50.f, y, 300.f, 45.f);
                        if (checkBtn(rect)) {
                            if (alchemy.buyIngredient(item.name, item.amount, item.cost)) {
                                sf::String label = ru("Куплено: ") + ru(item.name) + ru(" x")
                                    + sf::String(std::to_string(item.amount));
                                addLog(label);
                            }
                            else {
                                addLog(ru("Недостаточно золота."));
                            }
                        }
                        y += 55.f;
                    }
                    if (checkBtn(sf::FloatRect(50.f, 650.f, 150.f, 45.f))) {
                        currentScreen = SCR_MAIN;
                    }
                }
                else if (currentScreen == SCR_SKILLS) {
                    if (checkBtn(sf::FloatRect(50.f, 650.f, 150.f, 45.f))) {
                        currentScreen = SCR_MAIN;
                    }
                }
                else if (currentScreen == SCR_INVENTORY) {
                    if (checkBtn(sf::FloatRect(50.f, 650.f, 150.f, 45.f))) {
                        currentScreen = SCR_MAIN;
                    }
                }
            }
        }

        window.clear(COLOR_BG);

        // --- ОТРИСОВКА МИРА: лаборатория и алхимик (фон) ---
        drawLab(window);
        drawAlchemist(window);
        // ---------------------------------------------------

        // Заголовок
        sf::Text title(ru("Лаборатория Алхимика"), font, 32);
        title.setFillColor(COLOR_TEXT);
        title.setPosition(50.f, 30.f);
        window.draw(title);

        // Статус-строка
        std::ostringstream statusStream;
        statusStream << "Золото: " << alchemy.getGold()
            << " | Ур. " << alchemy.getLevel();

        sf::Text statusText(ru(statusStream.str()), font, 18);
        statusText.setFillColor(COLOR_GOLD);
        statusText.setPosition(50.f, 90.f);
        window.draw(statusText);

        // --- Полоска опыта ---
        {
            float barX = 50.f;
            float barY = 128.f;
            float barWidth = 300.f;
            float barHeight = 14.f;

            sf::RectangleShape barBg(sf::Vector2f(barWidth, barHeight));
            barBg.setPosition(barX, barY);
            barBg.setFillColor(sf::Color(60, 60, 70));
            barBg.setOutlineColor(sf::Color(80, 80, 90));
            barBg.setOutlineThickness(1.f);
            window.draw(barBg);

            float xpPercent = static_cast<float>(alchemy.getXp())
                / static_cast<float>(alchemy.getXpNeededForNextLevel());
            xpPercent = std::max(0.f, std::min(1.f, xpPercent));
            float fillWidth = barWidth * xpPercent;

            sf::RectangleShape barFill(sf::Vector2f(fillWidth, barHeight));
            barFill.setPosition(barX, barY);
            barFill.setFillColor(sf::Color(0, 200, 150));
            window.draw(barFill);
        }

        // --- Экраны ---
        if (currentScreen == SCR_MAIN) {
            drawButton(window, sf::FloatRect(50.f, 150.f, 200.f, 50.f),
                ru("Сварить зелье"), false, font);
            drawButton(window, sf::FloatRect(50.f, 220.f, 200.f, 50.f),
                ru("Продать"), false, font);
            drawButton(window, sf::FloatRect(50.f, 290.f, 200.f, 50.f),
                ru("Купить ингредиенты"), false, font);
            drawButton(window, sf::FloatRect(50.f, 360.f, 200.f, 50.f),
                ru("Инвентарь"), false, font);
            drawButton(window, sf::FloatRect(50.f, 430.f, 200.f, 50.f),
                ru("Навыки"), false, font);
            drawButton(window, sf::FloatRect(50.f, 500.f, 200.f, 50.f),
                ru("Сохранить"), false, font);
        }
        else if (currentScreen == SCR_CRAFT) {
            sf::Text hdr(ru("Выберите зелье для варки:"), font, 20);
            hdr.setFillColor(COLOR_TEXT);
            hdr.setPosition(50.f, 140.f);
            window.draw(hdr);

            float y = 180.f;
            for (const auto& r : alchemy.listRecipes()) {
                sf::String btnLabel = ru(r.potionName) + ru(" (")
                    + sf::String(std::to_string(r.price))
                    + ru(" зол.") + ru(")");

                // Зелёная кнопка — сварить можно, красная — не хватает ингредиентов
                bool canCraft = alchemy.hasEnoughIngredients(r);
                sf::FloatRect rect(50.f, y, 300.f, 45.f);

                sf::RectangleShape shape(rect.getSize());
                shape.setPosition(rect.left, rect.top);
                shape.setOutlineColor(sf::Color(100, 100, 120));
                shape.setOutlineThickness(1.f);
                shape.setFillColor(canCraft ? sf::Color(40, 180, 60)
                    : sf::Color(180, 40, 40));
                window.draw(shape);

                sf::Text text(btnLabel, font, 18);
                text.setFillColor(sf::Color::White);
                float tw = text.getLocalBounds().width;
                float th = text.getLocalBounds().height;
                text.setPosition(
                    rect.left + (rect.width - tw) / 2.f,
                    rect.top + (rect.height - th) / 2.f - 2.f
                );
                window.draw(text);

                y += 55.f;
            }
            drawButton(window, sf::FloatRect(50.f, 650.f, 150.f, 45.f),
                ru("Назад"), false, font);
        }
        else if (currentScreen == SCR_SELL) {
            sf::Text hdr(ru("Выберите зелье для продажи:"), font, 20);
            hdr.setFillColor(COLOR_TEXT);
            hdr.setPosition(50.f, 140.f);
            window.draw(hdr);

            const std::vector<std::string> potions = alchemy.listCraftedPotions();
            if (potions.empty()) {
                sf::Text none(ru("Нет зелий для продажи"), font, 16);
                none.setFillColor(COLOR_GRAY);
                none.setPosition(50.f, 185.f);
                window.draw(none);
            }
            else {
                float y = 180.f;
                for (const auto& p : potions) {
                    drawButton(window, sf::FloatRect(50.f, y, 300.f, 45.f),
                        ru(p), false, font);
                    y += 55.f;
                }
            }
            drawButton(window, sf::FloatRect(50.f, 650.f, 150.f, 45.f),
                ru("Назад"), false, font);
        }
        else if (currentScreen == SCR_BUY) {
            sf::Text hdr(ru("Магазин ингредиентов:"), font, 20);
            hdr.setFillColor(COLOR_TEXT);
            hdr.setPosition(50.f, 140.f);
            window.draw(hdr);

            float y = 180.f;
            for (const auto& item : shop) {
                sf::String btnLabel = ru(item.name) + ru(" x")
                    + sf::String(std::to_string(item.amount))
                    + ru(" (") + sf::String(std::to_string(item.cost))
                    + ru(" зол.") + ru(")");
                drawButton(window, sf::FloatRect(50.f, y, 300.f, 45.f),
                    btnLabel, false, font);
                y += 55.f;
            }
            drawButton(window, sf::FloatRect(50.f, 650.f, 150.f, 45.f),
                ru("Назад"), false, font);
        }
        else if (currentScreen == SCR_SKILLS) {
            sf::Text hdr(ru("Навыки алхимика:"), font, 24);
            hdr.setFillColor(COLOR_TEXT);
            hdr.setPosition(50.f, 140.f);
            window.draw(hdr);

            float y = 190.f;
            auto line = [&](const sf::String& s) {
                sf::Text t(s, font, 18);
                t.setFillColor(COLOR_TEXT);
                t.setPosition(50.f, y);
                window.draw(t);
                y += 32.f;
            };

            line(ru("Уровень: ") + sf::String(std::to_string(alchemy.getLevel())));
            line(ru("Опыт: ") + sf::String(std::to_string(alchemy.getXp()))
                + ru(" / ") + sf::String(std::to_string(alchemy.getXpNeededForNextLevel())));
            line(ru("Шанс крита: ")
                + sf::String(std::to_string(alchemy.getCritChance())) + ru("%"));
            line(ru("Скидка покупки: ")
                + sf::String(std::to_string(alchemy.getBuyDiscount())) + ru("%"));
            line(ru("Бонус продажи: ")
                + sf::String(std::to_string(alchemy.getSellBonus())) + ru("%"));

            drawButton(window, sf::FloatRect(50.f, 650.f, 150.f, 45.f),
                ru("Назад"), false, font);
        }
        else if (currentScreen == SCR_INVENTORY) {
            sf::Text hdr(ru("Инвентарь алхимика:"), font, 24);
            hdr.setFillColor(COLOR_TEXT);
            hdr.setPosition(50.f, 140.f);
            window.draw(hdr);

            const std::vector<Ingredient> inventory = alchemy.listIngredients();
            if (inventory.empty()) {
                sf::Text none(ru("Инвентарь пуст"), font, 16);
                none.setFillColor(COLOR_GRAY);
                none.setPosition(50.f, 195.f);
                window.draw(none);
            }
            else {
                float y = 190.f;
                for (const auto& ing : inventory) {
                    sf::String lineStr = ru(ing.name) + ru(" x")
                        + sf::String(std::to_string(ing.amount));
                    sf::Text t(lineStr, font, 18);
                    t.setFillColor(COLOR_TEXT);
                    t.setPosition(50.f, y);
                    window.draw(t);
                    y += 32.f;
                }
            }

            drawButton(window, sf::FloatRect(50.f, 650.f, 150.f, 45.f),
                ru("Назад"), false, font);
        }

        // --- Лог сообщений (рисуется последним, ниже кнопки "Назад") ---
        {
            float logY = 700.f;
            for (const auto& msg : logMessages) {
                sf::Text logLine(msg, font, 16);
                if (msg.find(ru("КРИТ")) != sf::String::InvalidPos) {
                    logLine.setFillColor(COLOR_GOLD);
                }
                else {
                    logLine.setFillColor(COLOR_GRAY);
                }
                logLine.setPosition(50.f, logY);
                window.draw(logLine);
                logY += 24.f;
            }
        }

        window.display();
    }

    return 0;
}

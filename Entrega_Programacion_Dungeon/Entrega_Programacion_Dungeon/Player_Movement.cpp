#include "Map_Data.h"
#include "Player_Data.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <ctime>
#include <cstdlib>


static bool rng_initialized = false;
struct Item {
    std::string name;
    double battlebonus;
};

static std::vector<Item> items;
void RNGgen() {
    if (!rng_initialized) {
        srand((unsigned)time(nullptr));
        rng_initialized = true;
    }
}


void LoadItems(const std::string& filename) {
    items.clear();
    std::ifstream f(filename);
    std::string name;
    double battlebonus;

    while (f >> name >> battlebonus)
        items.push_back({ name, battlebonus });
}

int RandomGold() {
    RNGgen();
    return 10 + rand() % 91;   // 10–100
}


Item RandomItem() {
    RNGgen();
    if (items.empty()) return { "Nada", 0.0 };
    int index = rand() % items.size();
    return items[index];
}



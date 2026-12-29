#include "Combat.h"
#include <iostream>
#include <cstdlib>

int resolveAttack(const Entity& attacker, Entity& defender) {
    constexpr int C = 15;
    float lf = 1.0f + static_cast<float>(attacker.level - defender.level) /
                         (attacker.level + defender.level + C);

    int skill = 20;                 // placeholder
    constexpr float k = 0.35f;

    float eOff = (attacker.str - defender.str + skill * k) * lf;
    float eDef = (defender.str - attacker.str + skill * k) * lf;
    float deltaE = eOff - eDef;

    float hitChance = 50.0f + deltaE * 0.5f;
    if (hitChance < 5.0f)  hitChance = 5.0f;
    if (hitChance > 95.0f) hitChance = 95.0f;

    int roll = rand() % 100;
    bool hit = roll < static_cast<int>(hitChance);

    int damage = 0;
    if (hit) {
        float mult = 1.0f + deltaE / 80.0f;
        if (mult < 0.2f) mult = 0.2f;
        damage = static_cast<int>(12 * mult);
        defender.hp -= damage;
        if (defender.hp < 0) defender.hp = 0;
    }

    std::cout << attacker.name << " -> " << defender.name
              << " | dE=" << deltaE
              << " | Hit%=" << hitChance
              << " | Roll=" << roll
              << " | " << (hit ? "HIT" : "MISS")
              << " | Dmg=" << damage
              << " | HP=" << defender.hp << "\n";

    return damage;
}
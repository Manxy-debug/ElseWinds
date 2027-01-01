#pragma once
#include <string>

struct Entity {
    float x = 0.0f;
    float y = 0.0f;
    float facing = 0.0f;   // radians, 0 = right
    int str = 10;
    int dex = 10;
    int intel = 10;
    int presence = 0;
    int hp = 100;
    int level = 1;
    int animFrame = 0;
    int animTimer = 0;
    std::string name = "Entity";
};

void updatePresence(Entity& e);
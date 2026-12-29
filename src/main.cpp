#include <SDL3/SDL.h>
#include <iostream>
#include <chrono>
#include <cmath>
#include <string>
#include <cstdlib>
#include <ctime>

struct Entity {
    float x = 0.0f;
    float y = 0.0f;
    int str = 10;
    int dex = 10;
    int intel = 10;
    int presence = 0;
    int hp = 100;
    int level = 1;
    std::string name = "Entity";
};

void updatePresence(Entity& e) {
    e.presence = (e.str + e.dex + e.intel) / 6;
}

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

int main(int argc, char* argv[]) {
    srand(static_cast<unsigned>(time(nullptr)));

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << "\n";
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "Project ElseWinds - Presence Bridge Engine",
        1280, 720,
        SDL_WINDOW_RESIZABLE
    );
    if (!window) {
        std::cerr << "SDL_CreateWindow failed: " << SDL_GetError() << "\n";
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);
    if (!renderer) {
        std::cerr << "SDL_CreateRenderer failed: " << SDL_GetError() << "\n";
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    constexpr double FIXED_DT = 1.0 / 60.0;
    double accumulator = 0.0;
    auto previous = std::chrono::steady_clock::now();

    Entity player;
    player.name = "Player";
    player.x = 200.0f;
    player.y = 300.0f;
    player.str = 18;
    player.dex = 12;
    player.intel = 8;
    updatePresence(player);

    Entity dummy;
    dummy.name = "Dummy";
    dummy.x = 400.0f;
    dummy.y = 300.0f;
    dummy.str = 14;
    dummy.dex = 10;
    dummy.intel = 10;
    updatePresence(dummy);

    std::cout << "Press SPACE to attack. ESC to quit.\n\n";

    bool running = true;
    SDL_Event event;

    while (running) {
        auto current = std::chrono::steady_clock::now();
        double frameTime = std::chrono::duration<double>(current - previous).count();
        previous = current;
        if (frameTime > 0.25) frameTime = 0.25;
        accumulator += frameTime;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) running = false;
            if (event.type == SDL_EVENT_KEY_DOWN) {
                if (event.key.key == SDLK_ESCAPE) running = false;
                if (event.key.key == SDLK_SPACE) {
                    resolveAttack(player, dummy);
                }
            }
        }

        while (accumulator >= FIXED_DT) {
            accumulator -= FIXED_DT;
        }

        SDL_SetRenderDrawColor(renderer, 30, 30, 40, 255);
        SDL_RenderClear(renderer);

        SDL_FRect playerRect{ player.x, player.y, 32.0f, 32.0f };
        SDL_SetRenderDrawColor(renderer, 220, 80, 80, 255);
        SDL_RenderFillRect(renderer, &playerRect);

        SDL_FRect dummyRect{ dummy.x, dummy.y, 32.0f, 32.0f };
        SDL_SetRenderDrawColor(renderer, 80, 120, 220, 255);
        SDL_RenderFillRect(renderer, &dummyRect);

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
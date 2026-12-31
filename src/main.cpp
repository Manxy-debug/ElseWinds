#include <SDL3/SDL.h>
#include <iostream>
#include <chrono>
#include <cstdlib>
#include <ctime>

#include "Entity.h"
#include "Combat.h"
#include "Event.h"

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

    EventQueue events;
    int currentTick = 0;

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
                    int fireTick = currentTick + 30;
                    events.schedule(fireTick, [&player, &dummy]() {
                        resolveAttack(player, dummy);
                    });
                    std::cout << "Attack scheduled for tick " << fireTick << "\n";
                }
            }
        }

        while (accumulator >= FIXED_DT) {
            currentTick++;
            events.processUpTo(currentTick);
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
#include <SDL3/SDL.h>
#include <iostream>
#include <chrono>

int main(int argc, char* argv[]) {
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

    // Fixed timestep setup (classic accumulator)
    constexpr double FIXED_DT = 1.0 / 60.0;
    double accumulator = 0.0;
    auto previous = std::chrono::steady_clock::now();

    bool running = true;
    SDL_Event event;

    while (running) {
        auto current = std::chrono::steady_clock::now();
        double frameTime = std::chrono::duration<double>(current - previous).count();
        previous = current;

        // Clamp to avoid spiral of death
        if (frameTime > 0.25) frameTime = 0.25;
        accumulator += frameTime;

        // Process events
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
            if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE) {
                running = false;
            }
        }

        // Fixed simulation steps
        while (accumulator >= FIXED_DT) {
            // TODO: update simulation here (empty for Day 1)
            accumulator -= FIXED_DT;
        }

        // Render
        SDL_SetRenderDrawColor(renderer, 30, 30, 40, 255);
        SDL_RenderClear(renderer);

        // Draw a simple colored rectangle so we know rendering works
        SDL_FRect rect{ 100.0f, 100.0f, 64.0f, 64.0f };
        SDL_SetRenderDrawColor(renderer, 220, 80, 80, 255);
        SDL_RenderFillRect(renderer, &rect);

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}

#include <SDL3/SDL.h>
#include <iostream>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <ctime>

#include "Entity.h"
#include "Combat.h"
#include "Event.h"

struct Input {
    bool up = false;
    bool down = false;
    bool left = false;
    bool right = false;
};

bool isFacing(const Entity& from, const Entity& to, float halfAngleDeg) {
    float dx = to.x - from.x;
    float dy = to.y - from.y;
    float dist = std::sqrt(dx * dx + dy * dy);
    if (dist < 1.0f) return true;

    float targetAngle = std::atan2(dy, dx);
    float diff = targetAngle - from.facing;
    while (diff > 3.14159265f)  diff -= 2.0f * 3.14159265f;
    while (diff < -3.14159265f) diff += 2.0f * 3.14159265f;
    float halfAngleRad = halfAngleDeg * 3.14159265f / 180.0f;
    return std::abs(diff) <= halfAngleRad;
}

int main(int, char*[]) {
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

    // Optional sprite (BMP)
    SDL_Texture* texture = nullptr;
    SDL_Surface* surface = SDL_LoadBMP("assets/placeholder.bmp");
    if (surface) {
        texture = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_DestroySurface(surface);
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

    Input input;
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

            if (event.type == SDL_EVENT_KEY_DOWN || event.type == SDL_EVENT_KEY_UP) {
                bool pressed = (event.type == SDL_EVENT_KEY_DOWN);

                switch (event.key.key) {
                    case SDLK_ESCAPE:
                        if (pressed) running = false;
                        break;

                    case SDLK_SPACE:
                        if (pressed) {
                            if (isFacing(player, dummy, 40.0f)) {
                                int fireTick = currentTick + 30;
                                events.schedule(fireTick, [&player, &dummy]() {
                                    resolveAttack(player, dummy);
                                });
                                std::cout << "Attack scheduled for tick " << fireTick << "\n";
                            } else {
                                std::cout << "Not facing target — attack ignored\n";
                            }
                        }
                        break;

                    case SDLK_W: case SDLK_UP:    input.up    = pressed; break;
                    case SDLK_S: case SDLK_DOWN:  input.down  = pressed; break;
                    case SDLK_A: case SDLK_LEFT:  input.left  = pressed; break;
                    case SDLK_D: case SDLK_RIGHT: input.right = pressed; break;
                }
            }
        }

        while (accumulator >= FIXED_DT) {
            currentTick++;

            constexpr float SPEED = 120.0f;
            float dt = static_cast<float>(FIXED_DT);
            float dx = 0.0f, dy = 0.0f;
            if (input.up)    dy -= 1.0f;
            if (input.down)  dy += 1.0f;
            if (input.left)  dx -= 1.0f;
            if (input.right) dx += 1.0f;

            if (dx != 0.0f || dy != 0.0f) {
                float len = std::sqrt(dx * dx + dy * dy);
                dx /= len;
                dy /= len;
                player.facing = std::atan2(dy, dx);
            }

            // Simple animation tick
            player.animTimer++;
            if (player.animTimer >= 10) {          // change frame every 10 ticks (~6 fps)
                player.animTimer = 0;
                player.animFrame = (player.animFrame + 1) % 4;  // 4-frame cycle
            }

            player.x += dx * SPEED * dt;
            player.y += dy * SPEED * dt;

            events.processUpTo(currentTick);
            accumulator -= FIXED_DT;
        }

            SDL_SetRenderDrawColor(renderer, 30, 30, 40, 255);
            SDL_RenderClear(renderer);

            // Destination rectangles
            SDL_FRect playerRect{ player.x, player.y, 32.0f, 32.0f };
            SDL_FRect dummyRect{ dummy.x, dummy.y, 32.0f, 32.0f };

            // Source rectangle for animation (32×32 frames in a horizontal strip)
            SDL_FRect srcRect{
                static_cast<float>(player.animFrame * 32),
                0.0f,
                32.0f,
                32.0f
            };

            if (texture) {
                SDL_RenderTexture(renderer, texture, &srcRect, &playerRect);
                SDL_RenderTexture(renderer, texture, nullptr, &dummyRect);
            } else {
                SDL_SetRenderDrawColor(renderer, 220, 80, 80, 255);
                SDL_RenderFillRect(renderer, &playerRect);
                SDL_SetRenderDrawColor(renderer, 80, 120, 220, 255);
                SDL_RenderFillRect(renderer, &dummyRect);
            }

            // Facing indicator
            float indicatorLength = 24.0f;
            float ix = player.x + 16.0f + std::cos(player.facing) * indicatorLength;
            float iy = player.y + 16.0f + std::sin(player.facing) * indicatorLength;
            SDL_SetRenderDrawColor(renderer, 255, 220, 80, 255);
            SDL_RenderLine(renderer,
                player.x + 16.0f, player.y + 16.0f,
                ix, iy);

            SDL_RenderPresent(renderer);
    }

    if (texture) SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
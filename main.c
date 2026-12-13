#include <stdio.h>

#include "engine/input.h"
#include "SDL3/SDL.h"
#include "entities/player.h"

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600


int main() {

    Input input = {0};

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;


    if (!SDL_CreateWindowAndRenderer("Platformer", SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_HIGH_PIXEL_DENSITY | SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        SDL_Log("Window could not be created! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }

    SDL_SetRenderVSync(renderer, 1);

    bool running = true;
    Uint64 last_ticks = SDL_GetTicks();

    Player player;

    init_player(&player, renderer);

    while (running) {
        SDL_Event event;
        Uint64 current_ticks = SDL_GetTicks();
        float delta_time = (current_ticks - last_ticks) / 1000.0f;
        last_ticks = current_ticks;


        input_begin_frame(&input);

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
            input_handle_event(&input,&event);

        }

        input_end_events(&input, delta_time);

        // Update code goes here

        update_player(&player, delta_time, &input);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderClear(renderer);

        // Draw here
        draw_player(&player, renderer);
        SDL_RenderPresent(renderer);
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}

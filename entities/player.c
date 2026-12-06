//
// Created by Jason Evans on 04/12/2026.
//

#include "player.h"
#include "../engine/texture_loading.h"

void init_player(Player *player, SDL_Renderer *renderer) {
    player->idle_texture = IMG_LoadTexture(renderer, "assets/characters/green/character_green_idle.png");
    player->jump_texture = IMG_LoadTexture(renderer, "assets/characters/green/character_green_jump.png");
    player->current_texture = player->idle_texture;
    player->is_jumping = false;

    check_texture_is_loaded(player->idle_texture);
    check_texture_is_loaded(player->jump_texture);

    player->src_rect = (SDL_FRect){0,0,128,128};
    player->dest_rect = (SDL_FRect){50,300,64,64};

    player->speed = 50.0f;
    player->jump_velocity = 1000.0f;

    player->gravity = 200.0f;
}

void update_player(Player *player, float delta_time) {
    const bool *key_state = SDL_GetKeyboardState(nullptr);

    if (key_state[SDL_SCANCODE_A]) {
        player->dest_rect.x -= player->speed * delta_time;
    }
    if (key_state[SDL_SCANCODE_D]) {
        player->dest_rect.x += player->speed * delta_time;
    }

    // Need to refactor for key pressed instead of held down
    if (key_state[SDL_SCANCODE_SPACE]) {
        player_jump(player, delta_time);
    }

    handle_gravity(player, delta_time);
    handle_player_jump_animation(player);
}
void draw_player(Player *player, SDL_Renderer *renderer) {

    if (player->is_jumping) {
        player->current_texture = player->jump_texture;
    }
    else {
        player->current_texture = player->idle_texture;
    }

    SDL_RenderTexture(renderer, player->current_texture,&player->src_rect, &player->dest_rect);
}

void player_jump(Player *player, float delta_time) {
    player->dest_rect.y -= player->jump_velocity * delta_time;
}

void handle_gravity(Player *player, float delta_time) {

    float floor = 500.0f;

    if (player->dest_rect.y <= floor ) {
        player->dest_rect.y += player->gravity * delta_time;
    }

}

void handle_player_jump_animation(Player *player) {
    if (player->dest_rect.y <= 500.0f) {
        player->is_jumping = true;
    }
    else {
        player->is_jumping = false;
    }

    printf("player pos x: %f \n", player->dest_rect.y);
}

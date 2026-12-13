//
// Created by Jason Evans on 04/12/2026.
//

#include "player.h"

#include "../engine/input.h"
#include "../engine/texture_loading.h"

void init_player(Player *player, SDL_Renderer *renderer) {
    player->idle_texture = IMG_LoadTexture(renderer, "assets/characters/green/character_green_idle.png");
    player->jump_texture = IMG_LoadTexture(renderer, "assets/characters/green/character_green_jump.png");
    player->current_texture = player->idle_texture;
    player->is_jumping = false;
    player->is_grounded = false;
    player->velocity_y = 0.0f;

    check_texture_is_loaded(player->idle_texture);
    check_texture_is_loaded(player->jump_texture);

    player->src_rect = (SDL_FRect){0,0,128,128};
    player->dest_rect = (SDL_FRect){50,300,64,64};

    player->speed = 50.0f;
    player->jump_velocity = 800.0f;

    player->gravity = 2000.0f;
}

void update_player(Player *player, float delta_time, Input* input) {

    if (key_held(input, SDL_SCANCODE_D)) {
        player->dest_rect.x += player->speed * delta_time;
    }
    if (key_held(input, SDL_SCANCODE_A)) {
        player->dest_rect.x -= player->speed * delta_time;
    }
    if (key_pressed(input, SDL_SCANCODE_SPACE)) {
        player_jump(player);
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

void player_jump(Player *player) {
    if (player->is_grounded) {
        player->velocity_y = -player->jump_velocity;
        player->is_grounded = false;
    }
}

void handle_gravity(Player *player, float delta_time) {
    const float floor_y = 500.0f;

    player->velocity_y += player->gravity * delta_time;
    player->dest_rect.y += player->velocity_y * delta_time;

    if (player->dest_rect.y >= floor_y) {
        player->dest_rect.y = floor_y;
        player->velocity_y = 0.0f;
        player->is_grounded = true;
    }
}

void handle_player_jump_animation(Player *player) {
    player->is_jumping = !player->is_grounded;
    player->current_texture = player->is_jumping ? player->jump_texture : player->idle_texture;
}



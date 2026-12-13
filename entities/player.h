//
// Created by Jason Evans on 04/12/2026.
//

#ifndef PLATFORMERSDL_PLAYER_H
#define PLATFORMERSDL_PLAYER_H
#include "SDL3/SDL.h"
#include "SDL3_image/SDL_image.h"
#include "../engine/input.h"
typedef struct {
    SDL_Texture *idle_texture;
    SDL_Texture *jump_texture;
    SDL_Texture *current_texture;
    SDL_FRect src_rect;
    SDL_FRect dest_rect;
    float speed;
    float jump_velocity;
    float gravity;
    float velocity_y;
    bool is_jumping;
    bool is_grounded;
}Player;

void init_player(Player *player, SDL_Renderer *renderer);
void update_player(Player *player, float delta_time, Input *input);
void draw_player(Player *player, SDL_Renderer *renderer);

void player_jump(Player *player);
void handle_gravity(Player *player, float delta_time);
void handle_player_jump_animation(Player *player);
#endif //PLATFORMERSDL_PLAYER_H

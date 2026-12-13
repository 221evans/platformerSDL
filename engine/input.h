//
// Created by Jason Evans on 13/12/2026.
//

#ifndef PLATFORMERSDL_INPUT_H
#define PLATFORMERSDL_INPUT_H
#include "SDL3/SDL.h"

typedef struct {
    bool key_down[SDL_SCANCODE_COUNT];
    bool key_pressed[SDL_SCANCODE_COUNT];
    bool key_released[SDL_SCANCODE_COUNT];
    float hold_time[SDL_SCANCODE_COUNT];
}Input;

void input_begin_frame(Input* input);
void input_handle_event(Input* input, const SDL_Event* event);
void input_end_events(Input* input, float delta_time);
bool key_pressed(const Input* input, SDL_Scancode scancode);
bool key_held(const Input* input, SDL_Scancode scancode);
bool key_released(const Input* input, SDL_Scancode scancode);
bool key_repeat(const Input* input, SDL_Scancode scancode, float delta_time, float delay, float interval);

#endif //PLATFORMERSDL_INPUT_H

//
// Created by Jason Evans on 13/12/2026.
//

#include "input.h"


void input_begin_frame(Input* input) {
    memset(input->key_pressed, 0, sizeof(input->key_pressed));
    memset(input->key_released, 0, sizeof(input->key_released));
}

void input_handle_event(Input* input, const SDL_Event* event) {
    switch (event->type) {
        case SDL_EVENT_KEY_DOWN:
            if (!event->key.repeat && event->key.scancode < SDL_SCANCODE_COUNT) {
                input->key_down[event->key.scancode] = true;
                input->key_pressed[event->key.scancode] = true;
                input->hold_time[event->key.scancode] = 0.0f;
            }
            break;

        case SDL_EVENT_KEY_UP:
            if (event->key.scancode < SDL_SCANCODE_COUNT) {
                input->key_down[event->key.scancode] = false;
                input->key_released[event->key.scancode] = true;
            }
            break;
        case SDL_EVENT_WINDOW_FOCUS_LOST:
            memset(input->key_down, 0, sizeof(input->key_down)); // avoid stuck keys on alt-tab
            break;
    }
}

void input_end_events(Input *input, float delta_time) {
    for (int i = 0; i < SDL_SCANCODE_COUNT; i++) {
        if (input->key_down[i]) input->hold_time[i] += delta_time;
    }
}

bool key_pressed(const Input *input, SDL_Scancode scancode) {
    return input->key_pressed[scancode];
}

bool key_held(const Input *input, SDL_Scancode scancode) {
    return input->key_down[scancode];
}

bool key_released(const Input *input, SDL_Scancode scancode) {
    return input->key_released[scancode];
}

bool key_repeat(const Input *input, SDL_Scancode scancode, float delta_time, float delay, float interval) {
    if (input->key_pressed[scancode]) {
        return true;
    }
    if (!input->key_down[scancode] || input->hold_time[scancode] < delay) {
        return false;
    }

    float t = input->hold_time[scancode] - delay;
    return (int) (t / interval) != (int) ((t - delta_time) / interval);
}

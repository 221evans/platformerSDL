//
// Created by Jason Evans on 04/12/2026.
//

#include "texture_loading.h"

#include "SDL3/SDL_log.h"

bool check_texture_is_loaded(SDL_Texture *texture) {
    if (texture == NULL) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, SDL_GetError(), "Texture is NULL");
        return 1;
    }
    return 0;
}

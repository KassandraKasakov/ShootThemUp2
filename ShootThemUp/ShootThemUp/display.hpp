#pragma once

#include "levelManager.hpp"

SDL_Texture* LoadTexture(SDL_Renderer* renderer, const char* name);

bool Display(SDL_Renderer* renderer, LevelManager levels, std::vector<Enemy*>& enemies, std::vector<Enemy*>& current_enemies, float time);


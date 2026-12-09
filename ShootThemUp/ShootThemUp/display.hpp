#pragma once

#include "levelManager.hpp"

SDL_Texture* LoadTexture(SDL_Renderer* renderer, const char* name);

bool Display(SDL_Renderer* renderer, LevelManager levels);

void UpdateCurrentEnemies(LevelManager& levels, float time);
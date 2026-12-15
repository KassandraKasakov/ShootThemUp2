#pragma once

#include "levelManager.hpp"
#include "game.hpp"

SDL_Texture* LoadTexture(SDL_Renderer* renderer, const char* name);

bool Display(SDL_Renderer* renderer, LevelManager& levels, Game& game, int score);


#pragma once

#include "levelManager.hpp"
#include "pause.hpp"
#include "projectile.h"


SDL_Texture* LoadTexture(SDL_Renderer* renderer, const char* name);

bool Display(SDL_Renderer* renderer, LevelManager& levels, Pause pause, std::vector<Enemy*> current_enemies, std::vector<SDL_FRect> bombs_zone, Player player, std::vector<Projectile*> projectiles, int score, bool game_over);
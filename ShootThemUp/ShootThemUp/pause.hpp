#pragma once

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <vector>

#include "projectile.h"
#include "levelManager.hpp"
#include "player.h"
#include "game.hpp"

class Pause {
	int nb_level = 1;

	Player player;

	std::vector<Decors*> decors_elmts;

	std::vector<Enemy*> level_enemies;
	std::vector<Enemy*> current_enemies;

	std::vector<Projectile*> projectiles;

	//void UpdateVectorCurrentEnemies(LevelManager& levels, float time);

	std::vector<Enemy*>& GetCurrentEnemies();
	void AddCurrentEnemy(Enemy* enemy);
	void ClearCurrentEnemy();

	std::vector<Enemy*>& GetLevelEnemies();
	void AddLevelEnemy(Enemy* enemy);
	void ClearLevelEnemy();

	std::vector<Projectile*>& GetProjectiles();
	void AddProjectile(Projectile* projectile);
	void ClearProjectile();

	void SetPlayer();

public:

	void SaveAll(Game& game, LevelManager& level, Player player);

	void ReturnAll(Game& game, LevelManager& level, Player& player);
};
#pragma once

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include "projectile.h"
#include "levelManager.hpp"
#include "player.h"

class Game {

	Game()
	{
		std::cout << "Created Instance" << std::endl;
	}
	Game(const Game&) = delete;
	Game& operator=(const Game&) = delete;

public : 
	static Game& GetInstance();

	Player player;

	std::vector<Enemy*> current_enemies;
	std::vector<Projectile*> projectiles;

	void UpdateVectorCurrentEnemies(LevelManager& levels, float time);

	std::vector<Enemy*>& GetCurrentEnemies();
	void AddCurrentEnemy(Enemy* enemy);
	void ClearCurrentEnemy();

	void DestroyProjectile(std::vector<Projectile*>& projectiles, int index);
	void ClearProjectiles(std::vector<Projectile*>& projectiles);

	void MoveCurrentEnnemies(LevelManager& levels, float dt, float now, bool& shoot);
	void EndLevel(LevelManager& levels, bool& victory);
};
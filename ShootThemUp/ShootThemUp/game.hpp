#pragma once

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include "projectile.h"
#include "levelManager.hpp"
#include "player.h"
#include "pause.hpp"


class Game {

	Game()
	{
		std::cout << "Created Instance" << std::endl;
	}
	Game(const Game&) = delete;
	Game& operator=(const Game&) = delete;


	std::vector<Enemy*> current_enemies;
	std::vector<Projectile*> projectiles;


public : 
	static Game& GetInstance();

	std::vector<SDL_FRect> bomb_zone;

	Player player;
	Pause pause;


	void EndLevel(LevelManager& levels, bool& victory);
	void EndGame(bool& ongoing);

	void UpdateVectorCurrentEnemies(LevelManager& levels, float time);
	std::vector<Enemy*>& GetCurrentEnemies();
	void AddCurrentEnemy(Enemy* enemy);
	void ClearCurrentEnemy();
	void MoveCurrentEnnemies(LevelManager& levels, float dt, float now, bool& shoot);

	std::vector<Projectile*>& GetProjectiles();
	void DestroyProjectile(std::vector<Projectile*>& projectiles, int index);
	void ClearProjectiles();
	//void ClearProjectiles(std::vector<Projectile*>& projectiles);
	void MoveProjectiles(int sDx, int sDy, float dt, float now, bool shoot);

	int Run();

};
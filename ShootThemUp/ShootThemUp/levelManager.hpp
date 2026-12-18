#pragma once
#include <vector>
#include <iostream>

#include "decors.hpp"
#include "enemy.h"
#include "player.h"
#include "projectile.h"

class LevelManager
{
	LevelManager()
	{
		std::cout << "Created Level Instance" << std::endl;
	}
	LevelManager(const LevelManager&) = delete;
	LevelManager& operator=(const LevelManager&) = delete;

	int level = 0;
	int max_level = 2;

	SDL_FRect pos_player;

	std::vector<Decors*> decors_elmts;
	std::vector<Enemy*> level_enemies;

public :
	static LevelManager& GetInstance()
	{
		static LevelManager level_instance;
		return level_instance;
	}

	int GetLevel();
	void SetLevel(int value);

	int GetMaxLevel();
	void SetMaxLevel(int value);

	SDL_FRect GetPosPlayer();

	void AddElmtDecor(Decors* element);
	std::vector<Decors*>& GetElementsDecors();
	void ClearElementsDecor();

	std::vector<Enemy*>& GetEnemies();
	void AddEnemy(Enemy* enemy);
	void EraseEnemy(int indice);
	void ClearEnemies();

	bool SetTextureMrMoneypoly(SDL_Window* window, SDL_Renderer* renderer, int state);
	void SetTexturesProjectiles(SDL_Window* window, SDL_Renderer* renderer, std::vector<Projectile*> projectiles);

	bool GetLevelFile(SDL_Window* window, SDL_Renderer* renderer);
	bool ReadFile(SDL_Window* window, SDL_Renderer* renderer, std::ifstream& file);
};


#pragma once
#include <vector>
#include <iostream>

#include "decors.hpp"
#include "enemy.h"
#include "player.h"

class LevelManager
{
	LevelManager()
	{
		std::cout << "Created Level Instance" << std::endl;
	}
	LevelManager(const LevelManager&) = delete;
	LevelManager& operator=(const LevelManager&) = delete;

	SDL_FRect pos_player;

	std::vector<Decors*> decors_elmts;

	std::vector<Enemy*> level_enemies;

	int level = 0;

public :
	static LevelManager& GetInstance()
	{
		static LevelManager level_instance;
		return level_instance;
	}

	int GetLevel();
	void SetLevel(int value);
	void Pause();

	void AddElmtDecor(Decors* element);
	std::vector<Decors*>& GetElementsDecors();
	void ClearElementsDecor();

	std::vector<Enemy*>& GetEnemies();
	void AddEnemy(Enemy* enemy);
	void EraseEnemy(int indice);
	void ClearEnemies();

	bool ReadFile(SDL_Window* window, SDL_Renderer* renderer, std::ifstream& file);

	bool GetLevelFile(SDL_Window* window, SDL_Renderer* renderer);

	SDL_FRect GetPosPlayer();
};


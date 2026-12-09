#pragma once
#include <vector>
#include <iostream>

#include "decors.hpp"
#include "enemy.h"

class LevelManager
{
	LevelManager()
	{
		std::cout << "Created Instance" << std::endl;
	}
	//LevelManager(const LevelManager&) = delete;
	//LevelManager& operator=(const LevelManager&) = delete;

	std::vector<Decors> elements;
	std::vector<Enemy*> level_enemies;

	std::vector<Enemy*> current_enemies;

	int level = 0;

public :
	static LevelManager& GetInstance()
	{
		static LevelManager instance;
		return instance;
	}

	void NextLevel();

	void AddElementDecor(Decors element);
	std::vector<Decors>& GetElementsDecors();
	void ClearElementsDecor();

	std::vector<Enemy*>& GetEnemies();
	std::vector<Enemy*>& GetCurrentEnemies();
	void AddEnemy(Enemy* enemy);
	void AddCurrentEnemy(Enemy* enemy);
	void EraseEnemy(int indice);

	int GetLevel();

	int GetLevelFile(SDL_Window* window, SDL_Renderer* renderer);
};


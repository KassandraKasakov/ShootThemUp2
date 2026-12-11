#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <iostream>
#include <vector>

#include "decors.hpp"
#include "display.hpp"
#include "levelManager.hpp"
#include "utilities.h"
#include "bullet_player.h"
#include "game.hpp"

void Game::UpdateVectorCurrentEnemies(LevelManager& levels, float time)
{
	for (int i = levels.GetEnemies().size(); i > 0; i--)
	{
		if (levels.GetEnemies()[i - 1]->GetTime() <= time)
		{
			AddCurrentEnemy(levels.GetEnemies()[i - 1]);
			levels.EraseEnemy(i - 1);
		}
	}
}

std::vector<Enemy*>& Game::GetCurrentEnemies()
{
	return current_enemies;
}

void Game::AddCurrentEnemy(Enemy* enemy)
{
	current_enemies.push_back(enemy);
}

void Game::MoveCurrentEnnemies(LevelManager& levels, float dt, float now, SDL_FRect player, bool& shoot)
{
	if (GetCurrentEnemies().size() >= 1)
	{
		for (int i = 0; i < GetCurrentEnemies().size() - 1; i++)
		{
			GetCurrentEnemies()[i]->Move(dt, now, player, shoot);
		}
	}
}

Game& Game::GetInstance()
{
	static Game instance;

	SDL_Window* window;
	SDL_Renderer* renderer;

	int score = 0;

	if (!SDL_CreateWindowAndRenderer("Mr. Moneypoly", WINDOW_WIDTH, WINDOW_HEIGHT, NULL, &window, &renderer))//SDL_WINDOW_FULLSCREEN
	{
		return instance;
	}

	LevelManager& levels = LevelManager::GetInstance();
	if (!levels.GetLevelFile(window, renderer))
	{
		std::cout << "Error in GetLevelFile" << std::endl;
		return instance;
	}

	SDL_Texture* texture = LoadTexture(renderer, "player.png");
	if (!texture) {
		SDL_DestroyRenderer(renderer);
		SDL_DestroyWindow(window);
		SDL_Quit();
		return instance;
	}
	instance.player.SetTexture(texture);
	instance.player.SetPos(20.0f, 350.0f);
	instance.player.SetSize(180.0f, 210.0f);

	Uint64 before = SDL_GetTicksNS();

	bool victory = false;
	bool ongoing = true;
	//bool menu = true;
	bool shoot = false;
	float time = 0.0f;
	int sDx = 0;
	int sDy = 0;
	while (ongoing)
	{
		SDL_Event event;


		// Évènements joueur
		while (SDL_PollEvent(&event))
		{
			if (event.type == SDL_EVENT_QUIT)
			{
				ongoing = false;
			}
			if (event.type == SDL_EVENT_KEY_DOWN && event.key.scancode == SDL_SCANCODE_0)
			{
				std::cout << "victory" << std::endl;
				victory = true;
			}
			if (event.type == SDL_EVENT_KEY_DOWN)
			{
				if (event.key.scancode == SDL_SCANCODE_RIGHT)
				{
					sDx = 1;
				}
				else if (event.key.scancode == SDL_SCANCODE_DOWN)
				{
					sDy = 1;
				}
				
				else if (event.key.scancode == SDL_SCANCODE_UP)
				{
					sDy = -1;
				}
				else if (event.key.scancode == SDL_SCANCODE_LEFT)
				{
					sDx = -1;
				}
				instance.player.Shoot(sDx, sDy);
			}
		}


		const Uint64 now = SDL_GetTicksNS();
		const float dt = std::min((now - before) / 1.0e9f, 0.05f);
		before = now;

		time += dt;

		// Conditions à vérifier à chaque itération

		/*if (menu == true)
		//{

		//}*/

		if ((sDx and sDy) or (sDx xor sDy))
		{
			instance.projectiles.push_back(new Bullet_player(sDx, sDy, instance.player.GetForm()));
		}

		if (instance.projectiles.size() != 0)
		{
			for (int i = instance.projectiles.size()-1; i >=0 ; --i)
			{
				instance.projectiles[i]->Move(dt, now, instance.player.GetForm(), shoot);
				if (instance.projectiles[i]->IsOutsideMap())
				{
					instance.projectiles.erase(instance.projectiles.begin() + i);
				}

				instance.projectiles[i]->Contact(instance.current_enemies);
			}
		}

		if (victory == true)
		{
			levels.NextLevel();

			if (levels.GetLevel() > 3)
			{
				return instance;
			}
			levels.ClearElementsDecor();
			levels.GetLevelFile(window, renderer);
			time = 0.0f;
			victory = false;
		}


		// Mouvements player and render

		instance.player.Move(dt, now, instance.player.GetForm(), shoot);

		for (int i = 0; i < levels.GetElementsDecors().size(); i++)
		{
			levels.GetElementsDecors()[i].Move(dt);
		}

		instance.UpdateVectorCurrentEnemies(levels, time);
		instance.MoveCurrentEnnemies(levels, dt, now, instance.player.GetForm(), shoot);
		Display(renderer, levels, instance);


		sDx = 0;
		sDy = 0;
		shoot = false;

	}

	for (int i = 0; i < levels.GetElementsDecors().size(); i++)
	{
		SDL_DestroyTexture(levels.GetElementsDecors()[i].texture);
	}

	/*
	//for (int i = 0; i < levels.GetEnemies().size(); i++)
	//{
	//	SDL_DestroyTexture(levels.GetEnemies()[i].texture);
	//}*/

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);

	SDL_Quit();
	return instance;
}

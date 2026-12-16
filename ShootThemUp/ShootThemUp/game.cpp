#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <iostream>
#include <vector>

#include "decors.hpp"
#include "display.hpp"
#include "levelManager.hpp"
#include "utilities.h"
#include "bullet_player.h"
#include "bullet_enemy.h"
#include "game.hpp"
#include "bomb.h"
#include "coin.h"
#include "pause.hpp"

// fuite de mémoire
// améliorer levelManager pour clean la récup des textures

// bonus : barre de vie dynamique (image * vie, l'image étant des coeurs, donc le côté gauche diminue)

void Game::EndLevel(LevelManager& levels, bool& victory)
{
	if (current_enemies.size() == 0 && levels.GetEnemies().size() == 0 && levels.GetLevel() != 0 && levels.GetLevel() != 3)
	{
		victory = true;
	}
	return;
}

void Game::EndGame(bool& ongoing)
{
	if (player.GetHealth() == 0)
	{
		ongoing = false;
	}
	return;
}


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

void Game::ClearCurrentEnemy()
{
	if (GetCurrentEnemies().size() >= 1)
	{
		for (int i = current_enemies.size() -1; i >= 0; i--)
		{
			delete current_enemies[i];
			current_enemies.erase(current_enemies.begin() + i);
		}
	}
}

void Game::MoveCurrentEnnemies(LevelManager& levels, float dt, float now, bool& shoot)
{
	if (GetCurrentEnemies().size() >= 1)
	{
		for (int i = GetCurrentEnemies().size() - 1; i >= 0; i--)
		{
			shoot = false;

			if (current_enemies[i]->GetType() == "Moneypoly")
			{
				float edx = 0;
				float edy = 0;
				current_enemies[i]->GetRelativeDir(player, edx, edy);
				current_enemies[i]->SetDxDy(edx, edy);
			}

			current_enemies[i]->Move(dt, now, player.GetForm(), shoot, i);

			// Crawler attack
			if (current_enemies[i]->GetType() == "Crawler" || current_enemies[i]->GetType() == "Moneypoly")
			{
				current_enemies[i]->Attack(player);
			}

			// Shooting system (create a proper projectile)

			if (shoot)
			{
				if (current_enemies[i]->GetType() == "Balloon")
				{
					projectiles.push_back(new Bomb(0, 1, current_enemies[i]->GetForm()));
				}
				else if (current_enemies[i]->GetType() == "Window")
				{
					float eDx = 0;
					float eDy = 0;
					current_enemies[i]->GetRelativeDir(player, eDx, eDy);

					projectiles.push_back(new Bullet_enemy(eDx, eDy, current_enemies[i]->GetForm()));
				}
				else if (current_enemies[i]->GetType() == "Moneypoly")
				{
					projectiles.push_back(new Coin(1, 0, current_enemies[i]->GetForm()));
				}
			}

			if (GetCurrentEnemies()[i]->IsOutsideMap())
			{
				delete current_enemies[i];
				current_enemies.erase(current_enemies.begin() + i);
			}
		}
	}
}


std::vector<Projectile*>& Game::GetProjectiles()
{
	return projectiles;
}

void Game::DestroyProjectile(std::vector<Projectile*>& projectiles, int index)
{
	delete projectiles[index];
	projectiles.erase(projectiles.begin() + index);
	return;
}

void Game::ClearProjectiles(std::vector<Projectile*>& projectiles)
{
	if (projectiles.size() >= 1)
	{
		for (int i = projectiles.size() - 1; i >= 0; i--)
		{
			delete projectiles[i];
			projectiles.erase(projectiles.begin() + i);
		}
	}
}

void Game::MoveProjectiles(int sDx, int sDy, float dt, float now, bool shoot)
{
	if ((sDx and sDy) or (sDx xor sDy))
	{
		projectiles.push_back(new Bullet_player(sDx, sDy, player.GetForm()));
	}

	if (projectiles.size() != 0)
	{
		for (int i = projectiles.size() - 1; i >= 0; --i)
		{
			projectiles[i]->Move(dt, now, player.GetForm(), shoot, 0);

			if (projectiles[i]->Contact(current_enemies, player) || projectiles[i]->IsOutsideMap())
			{
				DestroyProjectile(projectiles, i);
			}

			else if (projectiles[i]->GetBomb())
			{
				bomb_zone.push_back({ 0, 0, 0, 0 });
				if (projectiles[i]->BombExplode(dt, player, bomb_zone.back()))
				{
					DestroyProjectile(projectiles, i);
				}
			}
		}
	}
}

int Game::Run()
{
	SDL_Window* window;
	SDL_Renderer* renderer;


	if (!SDL_CreateWindowAndRenderer("Mr. Moneypoly", WINDOW_WIDTH, WINDOW_HEIGHT, NULL, &window, &renderer))
	{
		return 1;
	}

	LevelManager& levels = LevelManager::GetInstance();
	if (!levels.GetLevelFile(window, renderer))
	{
		std::cout << "Error in GetLevelFile" << std::endl;
		return 1;
	}

	SDL_Texture* texture = LoadTexture(renderer, "player.png");
	if (!texture) {
		SDL_DestroyRenderer(renderer);
		SDL_DestroyWindow(window);
		SDL_Quit();
		return 1;
	}
	player.SetTexture(texture);
	player.SetSize(50.0f, 130.0f);

	Uint64 before = SDL_GetTicksNS();

	int score = 0;
	bool ongoing = true;
	bool victory = false;
	bool shoot = false;
	float time = 0.0f;
	int sDx = 0;
	int sDy = 0;

	pause.SetPaused(false);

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
			if (event.type == SDL_EVENT_KEY_DOWN && event.key.scancode == SDL_SCANCODE_SPACE)
			{
				if (levels.GetLevel() == 0)
				{
					victory = true;
				}
				else
				{
					pause.SetPaused(!pause.IsPaused());
				}
			}
			if (event.type == SDL_EVENT_KEY_DOWN && levels.GetLevel() == 3)
			{
				ongoing = false;
				return 1;
			}
		}

		if (!pause.IsPaused())
		{
			player.Shoot(sDx, sDy);

			const Uint64 now = SDL_GetTicksNS();
			const float dt = std::min((now - before) / 1.0e9f, 0.05f);
			before = now;

			std::cout << time << std::endl;
			time += dt;

			MoveProjectiles(sDx, sDy, dt, now, shoot);

			EndGame(ongoing);

			EndLevel(levels, victory);
			if (victory)
			{
				victory = false;
				levels.SetLevel(levels.GetLevel() + 1);

				levels.ClearElementsDecor();
				levels.ClearEnemies();
				levels.GetLevelFile(window, renderer);
				//std::cout << "X : " << levels.GetPosPlayer().x << std::endl;
				//std::cout << "Y : " << levels.GetPosPlayer().y << std::endl;
				player.SetPos(levels.GetPosPlayer().x, levels.GetPosPlayer().y);
				time = 0.0f;
			}


			player.Move(dt, now, player.GetForm(), shoot, 0);

			for (int i = 0; i < levels.GetElementsDecors().size(); i++)
			{
				if (typeid(*levels.GetElementsDecors()[i]) == typeid(Moving_Decors))
				{
					dynamic_cast<Moving_Decors*>(levels.GetElementsDecors()[i])->Move(dt);
				}
			}

			UpdateVectorCurrentEnemies(levels, time);
			MoveCurrentEnnemies(levels, dt, now, shoot);
		}

		Display(renderer, levels, pause, GetCurrentEnemies(), bomb_zone, player, projectiles, score);

		bomb_zone.clear();

		sDx = 0;
		sDy = 0;
		shoot = false;

		SDL_Delay(12);
	}

	for (int i = 0; i < levels.GetElementsDecors().size(); i++)
	{
		SDL_DestroyTexture(levels.GetElementsDecors()[i]->GetTexture());
		delete levels.GetElementsDecors()[i];
	}

	SDL_DestroyTexture(player.GetTexture());

	/*
	//for (int i = 0; i < levels.GetEnemies().size(); i++)
	//{
	//	SDL_DestroyTexture(levels.GetEnemies()[i].texture);
	//}*/

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);

	SDL_Quit();
	return 0;
}

Game& Game::GetInstance()
{
	static Game instance;

	/*
	SDL_Window* window;
	SDL_Renderer* renderer;


	if (!SDL_CreateWindowAndRenderer("Mr. Moneypoly", WINDOW_WIDTH, WINDOW_HEIGHT, NULL, &window, &renderer))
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
	instance.player.SetSize(50.0f, 130.0f);

	Uint64 before = SDL_GetTicksNS();

	int score = 0;
	bool ongoing = true;
	bool victory = false;
	bool shoot = false;
	float time = 0.0f;
	int sDx = 0;
	int sDy = 0;

	instance.pause.SetPaused(false);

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
			if (event.type == SDL_EVENT_KEY_DOWN && event.key.scancode == SDL_SCANCODE_SPACE)
			{
				if (levels.GetLevel() == 0)
				{
					victory = true;
				}
				else
				{
					instance.pause.SetPaused(!instance.pause.IsPaused());
				}
			}
			if (event.type == SDL_EVENT_KEY_DOWN && levels.GetLevel() == 3)
			{
				ongoing = false;
				return instance;
			}
		}

		if (!instance.pause.IsPaused())
		{
			instance.player.Shoot(sDx, sDy);

			const Uint64 now = SDL_GetTicksNS();
			const float dt = std::min((now - before) / 1.0e9f, 0.05f);
			before = now;

			std::cout << time << std::endl;
			time += dt;

			instance.MoveProjectiles(sDx, sDy, dt, now, shoot);

			instance.EndGame(ongoing);

			instance.EndLevel(levels, victory);
			if (victory)
			{
				victory = false;
				levels.SetLevel(levels.GetLevel() + 1);

				levels.ClearElementsDecor();
				levels.ClearEnemies();
				levels.GetLevelFile(window, renderer);
				//std::cout << "X : " << levels.GetPosPlayer().x << std::endl;
				//std::cout << "Y : " << levels.GetPosPlayer().y << std::endl;
				instance.player.SetPos(levels.GetPosPlayer().x, levels.GetPosPlayer().y);
				time = 0.0f;
			}


			instance.player.Move(dt, now, instance.player.GetForm(), shoot, 0);

			for (int i = 0; i < levels.GetElementsDecors().size(); i++)
			{
				if (typeid(*levels.GetElementsDecors()[i]) == typeid(Moving_Decors))
				{
					dynamic_cast<Moving_Decors*>(levels.GetElementsDecors()[i])->Move(dt);
				}
			}

			instance.UpdateVectorCurrentEnemies(levels, time);
			instance.MoveCurrentEnnemies(levels, dt, now, shoot);
		}

		Display(renderer, levels, instance, score);

		instance.bomb_zone.clear();

		sDx = 0;
		sDy = 0;
		shoot = false;

		SDL_Delay(12);
	}

	for (int i = 0; i < levels.GetElementsDecors().size(); i++)
	{
		SDL_DestroyTexture(levels.GetElementsDecors()[i]->GetTexture());
		delete levels.GetElementsDecors()[i];
	}

	SDL_DestroyTexture(instance.player.GetTexture());

	
	//for (int i = 0; i < levels.GetEnemies().size(); i++)
	//{
	//	SDL_DestroyTexture(levels.GetEnemies()[i].texture);
	//}

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);

	SDL_Quit();*/
	return instance;
}



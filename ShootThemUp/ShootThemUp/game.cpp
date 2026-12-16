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
// améliorer levelManager pour clea la récup des textures
// menu pause
// faire du menu principal de vrais boutons
// transition levels

// bonus : barre de vie dynamique (image * vie, l'image étant des coeurs, donc le côté gauche diminue)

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
		for (int i = current_enemies.size(); i >= 0; i--)
		{
			delete current_enemies[i];
			current_enemies.erase(current_enemies.begin() + i);
		}
	}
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

void Game::MoveCurrentEnnemies(LevelManager& levels, float dt, float now, bool& shoot)
{
	if (GetCurrentEnemies().size() >= 1)
	{
		for (int i = GetCurrentEnemies().size()-1; i >= 0 ; i--)
		{
			shoot = false;

			if (current_enemies[i]->GetType() == "Moneypoly")
			{
				float edx = 0;
				float edy = 0;
				current_enemies[i]->GetRelativeDir(player, edx, edy);
				current_enemies[i]->SetDxDy(edx, edy);
			}

			current_enemies[i]->Move(dt, now, player.GetForm(), shoot);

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

void Game::EndLevel(LevelManager& levels, bool& victory)
{
	if (current_enemies.size() == 0 && levels.GetEnemies().size() == 0 && levels.GetLevel() != 0 && levels.GetLevel() != 3)
	{
		victory = true;
	}
	return;
}

Game& Game::GetInstance()
{
	static Game instance;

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
	bool victory = false;
	bool ongoing = true;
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
			if ((event.type == SDL_EVENT_KEY_DOWN && event.key.scancode == SDL_SCANCODE_0) || (event.type == SDL_EVENT_KEY_DOWN && event.key.scancode == SDL_SCANCODE_SPACE && levels.GetLevel() == 0))
			{
				//std::cout << "victory" << std::endl;
				victory = true;
			}
			if (event.type == SDL_EVENT_KEY_DOWN && event.key.scancode == SDL_SCANCODE_SPACE && (levels.GetLevel() == 1 || levels.GetLevel() == 2))
			{
				levels.Pause();
			}
			if (event.type == SDL_EVENT_KEY_DOWN && levels.GetLevel() == 3)
			{
				ongoing = false;
				return instance;
			}
		}
		instance.player.Shoot(sDx, sDy);

		

		const Uint64 now = SDL_GetTicksNS();
		const float dt = std::min((now - before) / 1.0e9f, 0.05f);
		before = now;

		//std::cout << time << std::endl;
		time += dt;


		/*
		if (levels.GetLevel() == -1)
		{
			float pause_time = time;

			levels.Pause();
			Display(renderer, levels, instance, score);

			while (SDL_PollEvent(&event) && levels.GetLevel() != -1)
			{
				if (event.type == SDL_EVENT_QUIT)
				{
					ongoing = false;
				}
				if (event.type == SDL_EVENT_KEY_DOWN && event.key.scancode == SDL_SCANCODE_SPACE)
				{
					levels.SetLevel(pause_level);
					time = pause_time;
					Display(renderer, levels, instance, score);
				}
			}
		}*/

		if ((sDx and sDy) or (sDx xor sDy))
		{
			instance.projectiles.push_back(new Bullet_player(sDx, sDy, instance.player.GetForm()));
		}

		if (instance.projectiles.size() != 0)
		{
			for (int i = instance.projectiles.size() - 1; i >= 0; --i)
			{
				instance.projectiles[i]->Move(dt, now, instance.player.GetForm(), shoot);

				if (instance.projectiles[i]->Contact(instance.current_enemies, instance.player) || instance.projectiles[i]->IsOutsideMap())
				{
					instance.DestroyProjectile(instance.projectiles, i);
				}

				else if (instance.projectiles[i]->GetBomb())
				{
					if (instance.projectiles[i]->BombExplode(dt, instance.player))
					{
						instance.DestroyProjectile(instance.projectiles, i);
					}
				}
			}
		}

		instance.EndLevel(levels, victory);

		if (victory == true)
		{
			levels.SetLevel(levels.GetLevel() + 1);

			victory = false;
			levels.ClearElementsDecor();
			levels.ClearEnemies();
			levels.GetLevelFile(window, renderer);
			std::cout << "X : " << levels.GetPosPlayer().x << std::endl;
			std::cout << "Y : " << levels.GetPosPlayer().y << std::endl;
			instance.player.SetPos(levels.GetPosPlayer().x, levels.GetPosPlayer().y);
			time = 0.0f;
		}

		if (instance.player.GetHealth() == 0)
		{
			ongoing = false;
		}

		// Mouvements player and render

		instance.player.Move(dt, now, instance.player.GetForm(), shoot);

		for (int i = 0; i < levels.GetElementsDecors().size(); i++)
		{
			if (typeid(*levels.GetElementsDecors()[i]) == typeid(Moving_Decors))
			{
				dynamic_cast<Moving_Decors*>(levels.GetElementsDecors()[i])->Move(dt);
			}
		}

		instance.UpdateVectorCurrentEnemies(levels, time);
		instance.MoveCurrentEnnemies(levels, dt, now, shoot);
		Display(renderer, levels, instance, score);


		sDx = 0;
		sDy = 0;
		shoot = false;
	}

	for (int i = 0; i < levels.GetElementsDecors().size(); i++)
	{
		SDL_DestroyTexture(levels.GetElementsDecors()[i]->GetTexture());
		delete levels.GetElementsDecors()[i];
	}

	SDL_DestroyTexture(instance.player.GetTexture());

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



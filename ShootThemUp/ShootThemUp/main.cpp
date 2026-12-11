#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "decors.hpp"
#include "display.hpp"
#include "levelManager.hpp"
#include "utilities.h"
#include "player.h"
#include "bullet_player.h"
#include "bullet_enemy.h"
#include "bomb.h"
#include "crawler.h"
#include "balloon.h"
#include "window.h"
#include "game.hpp"

// mettre const float SPEED pour la vitesse, ne changer que le facteur

int main(int argc, char** argv)
{
	int score = 0;

	SDL_Window* window;
	SDL_Renderer* renderer;
	SDL_CreateWindowAndRenderer("Mr. Moneypoly", WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_RESIZABLE, &window, &renderer);

	Player player;

	std::vector<Projectile*> projectiles;

	std::vector<Enemy*> enemies;
	enemies.push_back(new Balloon());
	enemies.push_back(new Crawler());
	enemies.push_back(new Window());

	Uint64 lastTick = SDL_GetTicksNS();

	Uint64 precedent = SDL_GetTicksNS();

	bool victoire = false;
	bool ongoing = true;
	bool shoot = false;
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
				victoire = true;
			}
		}

		// Death
		if (player.GetHealth() == 0)
		{
			ongoing = false;
		}




		/* Projectile part */
		if (projectiles.size() != 0)
		{
			levels.NextLevel();

			if (levels.GetLevel() > 3)
			{
				projectiles[i]->Move(dt, now, playerRect, shoot);

				// Despawn when out of map
				if (projectiles[i]->IsOutsideMap())
				{
					projectiles.erase(projectiles.begin() + i);
				}

				// Contact system (Damage an entity, and kill it if necessary)
				else if (projectiles[i]->Contact(enemies, player))
				{
					projectiles.erase(projectiles.begin() + i);
				}

				// Bomb control
				else if (projectiles[i]->GetBomb())
				{
					if (projectiles[i]->BombExplode(dt, player))
					{
						projectiles.erase(projectiles.begin() + i);
					}
				}
			}
			levels.ClearElementsDecor();
			levels.GetLevelFile(window, renderer);
			victoire = false;
		}

		/* Enemies part */
		if (enemies.size() != 0)
		{
			for (int i = 0;i < enemies.size();++i)
			{
				shoot = false;
				enemies[i]->Move(dt, now, playerRect, shoot);

				// Attack
				if (enemies[i]->GetType() == "Crawler")
				{
					enemies[i]->CrawlerAttack(player);
				}

				// Shooting system (create a proper projectile)
				if (shoot)
				{
					if (enemies[i]->GetType() == "Balloon")
					{
						projectiles.push_back(new Bomb(0, 1, enemies[i]->GetForm()));
					}
					else if (enemies[i]->GetType() == "Window")
					{
						float eDx = 0;
						float eDy = 0;
						enemies[i]->GetRelativeDir(player, eDx, eDy);

						projectiles.push_back(new Bullet_enemy(eDx, eDy, enemies[i]->GetForm()));
					}
				}

				// Despawn when out of map
				if (enemies[i]->IsOutsideMap())
				{
					enemies.erase(enemies.begin() + i);
				}

			}
		}

		lastTick = now;

		for (int i = 0; i < levels.GetElementsDecors().size(); i++)
		{
			levels.GetElementsDecors()[i].Move(dt);
		}
		if (enemies.size() != 0)
		{
			for (int i = 0;i < enemies.size();++i)
			{
				SDL_FRect currentEnemy = enemies[i]->GetForm();
				SDL_SetRenderDrawColor(renderer, 126, 31, 53, 255);
				SDL_RenderFillRect(renderer, &currentEnemy);
			}
		}

		Display(renderer, levels);

	}

	for (int i = 0; i < levels.GetElementsDecors().size(); i++)
	{
		SDL_DestroyTexture(levels.GetElementsDecors()[i].texture);
	}

	/*
	for (int i = 0; i < levels.GetEnemies().size(); i++)
	{
		SDL_DestroyTexture(levels.GetEnemies()[i].texture);
	}*/

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);

	SDL_Quit();

	Game& game = Game::GetInstance();
	return 0;
}
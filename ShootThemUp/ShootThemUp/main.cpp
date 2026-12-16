#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <algorithm>
#include <cmath>
#include <vector>

#include "utilities.h"
#include "player.h"
#include "bullet_player.h"
#include "bullet_enemy.h"
#include "bomb.h"
#include "coin.h"
#include "crawler.h"
#include "balloon.h"
#include "window.h"
#include "m_moneypoly.h"
#include <iostream>


int main(int argc, char** argv)
{
	int score = 0;

	SDL_Window* window;
	SDL_Renderer* renderer;
	SDL_CreateWindowAndRenderer("Mr. Moneypoly", WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_RESIZABLE, &window, &renderer);

	Player player;

	std::vector<Projectile*> projectiles;

	std::vector<SDL_FRect> vfx;

	std::vector<Enemy*> enemies;
	enemies.push_back(new Balloon());
	enemies.push_back(new Balloon());
	enemies.push_back(new Balloon());
	enemies.push_back(new Balloon());


	Uint64 lastTick = SDL_GetTicksNS();


	bool victoire = false;
	bool ongoing = true;
	bool shoot = false;
	while (ongoing)
	{
		SDL_Event event;

		while (SDL_PollEvent(&event))
		{
			if (event.type == SDL_EVENT_QUIT)
			{
				ongoing = false;
			}
		}
		const Uint64 now = SDL_GetTicksNS();
		const float dt = std::min((now - lastTick) / 1.0e9f, 0.05f);

		/* Player part */
		player.Move(dt, now, {0, 0, 0, 0}, shoot, 0);
		SDL_FRect playerRect = player.GetForm();

		// Shooting system (create a projectile )
		int sDx = 0;
		int sDy = 0;
		player.Shoot(sDx, sDy);
		if ((sDx and sDy) or (sDx xor sDy))
		{
			projectiles.push_back(new Bullet_player(sDx, sDy, playerRect));
		}

		// Death
		if (player.GetHealth() == 0)
		{
			ongoing = false;
		}




		/* Projectile part */
		if (projectiles.size() != 0)
		{
			for (int i = 0;i < projectiles.size();++i)
			{
				projectiles[i]->Move(dt, now, playerRect, shoot, 0);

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
					vfx.push_back({ 0,0,0,0 });
					if (projectiles[i]->BombExplode(dt, player, vfx.back()))
					{
						projectiles.erase(projectiles.begin() + i);
					}
				}
			}
		}

		/* Enemies part */
		if (enemies.size() != 0)
		{
			for (int i = 0;i < enemies.size();++i)
			{
				shoot = false;
				if (enemies[i]->GetType() == "Moneypoly")
				{
					float eDx = 0;
					float eDy = 0;
					enemies[i]->GetRelativeDir(player, eDx, eDy);
					enemies[i]->SetDxDy(eDx, eDy);
				}

				enemies[i]->Move(dt, now, playerRect, shoot, i);

				// Attack
				if (enemies[i]->GetType() == "Crawler" or enemies[i]->GetType() == "Moneypoly")
				{
					enemies[i]->Attack(player);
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
					else if (enemies[i]->GetType() == "Moneypoly")
					{
						projectiles.push_back(new Coin(1, 0, enemies[i]->GetForm()));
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

		SDL_SetRenderDrawColor(renderer, 162, 158, 105, 255);
		SDL_RenderClear(renderer);
		// VFX
		if (vfx.size() != 0)
		{
			for (int i = 0;i < vfx.size();++i)
			{
				SDL_FRect currentVFX = vfx[i];
				SDL_SetRenderDrawColor(renderer, 255, 191, 107, 255);
				SDL_RenderFillRect(renderer, &currentVFX);
			}
			vfx.clear();
		}
		// Player
		SDL_SetRenderDrawColor(renderer, 155, 108, 94, 255);
		SDL_RenderFillRect(renderer, &playerRect);
		// Projectiles
		if (projectiles.size() != 0)
		{
			for (int i = 0;i < projectiles.size();++i)
			{
				SDL_FRect currentProjectile = projectiles[i]->GetForm();
				SDL_SetRenderDrawColor(renderer, 56, 78, 151, 255);
				SDL_RenderFillRect(renderer, &currentProjectile);
			}
		}
		// Enemies
		if (enemies.size() != 0)
		{
			for (int i = 0;i < enemies.size();++i)
			{
				SDL_FRect currentEnemy = enemies[i]->GetForm();
				SDL_SetRenderDrawColor(renderer, 126, 31, 53, 255);
				SDL_RenderFillRect(renderer, &currentEnemy);
			}
			std::cout << enemies[0]->GetForm().x << std::endl;
		}


		SDL_RenderPresent(renderer);
		SDL_Delay(12);

	}
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);

	SDL_Quit();

	return 0;
}
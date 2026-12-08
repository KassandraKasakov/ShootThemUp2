#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <algorithm>
#include <cmath>
#include <vector>

#include "player.h"
#include "bullet_player.h"
#include "crawler.h"
#include "balloon.h"


int main(int argc, char** argv)
{
	int score = 0;

	SDL_Window* window;
	SDL_Renderer* renderer;
	SDL_CreateWindowAndRenderer("Mr. Moneypoly", 1000, 700, SDL_WINDOW_RESIZABLE, &window, &renderer);

	Player player;

	std::vector<Projectile*> projectiles;

	std::vector<Enemy*> enemies;
	enemies.push_back(new Balloon());
	enemies.push_back(new Crawler());

	Uint64 lastTick = SDL_GetTicksNS();


	bool victoire = false;
	bool ongoing = true;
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

		player.Move(dt, now, {0, 0, 0, 0});
		SDL_FRect playerRect = player.GetForm();

		int sDx = 0;
		int sDy = 0;
		player.Shoot(sDx, sDy);
		if ((sDx and sDy) or (sDx xor sDy))
		{
			projectiles.push_back(new Bullet_player(sDx, sDy, playerRect));
		}

		if (projectiles.size() != 0)
		{
			for (int i = 0;i < projectiles.size();++i)
			{
				projectiles[i]->Move(dt, now, playerRect);
				if (projectiles[i]->IsOutsideMap())
				{
					projectiles.erase(projectiles.begin() + i);
				}
				else if (projectiles[i]->Contact(enemies))
				{


					projectiles.erase(projectiles.begin() + i);
				}

			}
		}
		if (enemies.size() != 0)
		{
			for (int i = 0;i < enemies.size();++i)
			{
				enemies[i]->Move(dt, now, playerRect);


			}
		}

		lastTick = now;

		SDL_SetRenderDrawColor(renderer, 162, 158, 105, 255);
		SDL_RenderClear(renderer);

		SDL_SetRenderDrawColor(renderer, 155, 108, 94, 255);
		SDL_RenderFillRect(renderer, &playerRect);

		if (projectiles.size() != 0)
		{
			for (int i = 0;i < projectiles.size();++i)
			{
				SDL_FRect currentProjectile = projectiles[i]->GetForm();
				SDL_SetRenderDrawColor(renderer, 56, 78, 151, 255);
				SDL_RenderFillRect(renderer, &currentProjectile);
			}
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


		SDL_RenderPresent(renderer);
		SDL_Delay(12);

	}
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);

	SDL_Quit();

	return 0;
}
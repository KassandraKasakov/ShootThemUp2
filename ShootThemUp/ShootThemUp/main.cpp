#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <iostream>
#include <string>
#include <vector>

#include "decors.hpp"
#include "display.hpp"
#include "levelManager.hpp"
#include "utilities.h"
#include "player.h"
#include "bullet_player.h"
#include "bomb.h"
#include "crawler.h"
#include "balloon.h"

// Faire le vecteur des décors
// Dessiner vaguement sur paint les couches de décors (ciel, toit/bâtiments), obstacles (pour faire collisions faut qu'ils soient différents))
// Faire le système de 

int main(int argc, char** argv)
{
	int score = 0;

	SDL_Window* window;
	SDL_Renderer* renderer;
	int width_window = 1000;
	int heigh_window = 700;
	if (!SDL_CreateWindowAndRenderer("Mr. Moneypoly", WINDOW_WIDTH, WINDOW_HEIGHT, NULL, &window, &renderer))//SDL_WINDOW_FULLSCREEN
	{
		return 1;
	}
	
	LevelManager& levels = LevelManager::GetInstance();
	levels.GetLevelFile(window, renderer);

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

		// Conditions à vérifier à chaque itération

		if (victoire == true)
		{
			levels.NextLevel();

			if (levels.GetLevel() > 3)
			{
				return 0;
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

		// Mouvements and render
		const Uint64 maintenant = SDL_GetTicksNS();
		const float dt = std::min((maintenant - precedent) / 1.0e9f, 0.05f);
		precedent = maintenant;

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

	return 0;
}


/*
player.Move(dt, { 0, 0, 0, 0 });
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
		projectiles[i]->Move(dt, playerRect);
		if (projectiles[i]->IsOutsideMap())
		{
			projectiles.erase(projectiles.begin() + i);
		}
	}
}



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
}*/
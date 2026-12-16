#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <string>

#include "display.hpp"
#include "levelManager.hpp"
#include "utilities.h"

SDL_Texture* LoadTexture(SDL_Renderer* renderer, const char* name) {
	const char* base = SDL_GetBasePath();
	if (!base) {
		SDL_Log("File game: %s", SDL_GetError());
		return nullptr;
	}
	const std::string path = std::string(base) + "assets/" + name;
	SDL_Texture* image = IMG_LoadTexture(renderer, path.c_str());
	if (!image) SDL_Log("Chargement de %s : %s", path.c_str(), SDL_GetError());
	return image;
}

bool Display(SDL_Renderer* renderer, LevelManager& levels, Game& game, int score)
{
	SDL_SetRenderScale(renderer, 1.0f, 1.0f);
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
	SDL_RenderClear(renderer);

	if (game.pause.IsPaused())
	{
		SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);
		SDL_RenderClear(renderer);

		SDL_SetRenderDrawColor(renderer, 240, 240, 240, 255);

		SDL_SetRenderScale(renderer, 25.0f, 25.0f);
		SDL_RenderDebugTextFormat(renderer, 2, 4, "Pause");
		SDL_SetRenderScale(renderer, 4.8f, 4.8f);
		SDL_RenderDebugTextFormat(renderer, 4, 90, "Cliquez sur espace pour continuer");
	}
	else
	{
		for (int i = 0; i < levels.GetElementsDecors().size(); i++)
		{
			if (!SDL_RenderTexture(renderer, levels.GetElementsDecors()[i]->GetTexture(), NULL, levels.GetElementsDecors()[i]->GetRect())) return false;
		}

		if (levels.GetLevel() > 0 && levels.GetLevel() <= levels.GetMaxLevel())
		{
			for (int i = 0; i < game.GetCurrentEnemies().size(); i++)
			{
				// faut que je passe par un new machin
				SDL_Texture* texture = game.GetCurrentEnemies()[i]->GetTexture();
				SDL_FRect form = game.GetCurrentEnemies()[i]->GetForm();
				if (!SDL_RenderTexture(renderer, texture, NULL, &form)) return false;
			}

			SDL_FRect form = game.player.GetForm();
			if (!SDL_RenderTexture(renderer, game.player.GetTexture(), NULL, &form)) return false;

			if (game.GetProjectiles().size() != 0)
			{
				for (int i = 0; i < game.GetProjectiles().size(); ++i)
				{
					SDL_FRect currentProjectile = game.GetProjectiles()[i]->GetForm();
					SDL_SetRenderDrawColor(renderer, 56, 78, 151, 255);
					SDL_RenderFillRect(renderer, &currentProjectile);
				}
			}

			SDL_SetRenderScale(renderer, 5.0f, 5.0f);
			SDL_SetRenderDrawColor(renderer, 255, 190, 190, 255);
			SDL_RenderDebugTextFormat(renderer, 10, 150, "Score: %d", score);

			SDL_RenderDebugTextFormat(renderer, 200, 150, "Vie: %d", game.player.GetHealth());

			SDL_RenderDebugTextFormat(renderer, 100, 130, "Level: %d", levels.GetLevel());
		}

		if (levels.GetLevel() == levels.GetMaxLevel() + 1)
		{
			SDL_SetRenderDrawColor(renderer, 240, 240, 240, 255);
			SDL_SetRenderScale(renderer, 25.0f, 25.0f);
			SDL_RenderDebugTextFormat(renderer, 2, 4, "Win !!");
		}
	}

	SDL_RenderPresent(renderer);

	return true;
}
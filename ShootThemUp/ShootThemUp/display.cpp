#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <string>

#include "display.hpp"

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

bool Display(SDL_Renderer* renderer, LevelManager& levels, Pause pause, std::vector<Enemy*> current_enemies, std::vector<SDL_FRect> bombs_zone, Player player, std::vector<Projectile*> projectiles, int score, bool game_over)
{
	SDL_SetRenderScale(renderer, 1.0f, 1.0f);
	SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);
	SDL_RenderClear(renderer);

	if (pause.IsPaused())
	{
		SDL_SetRenderDrawColor(renderer, 240, 240, 240, 255);

		SDL_SetRenderScale(renderer, 25.0f, 25.0f);
		SDL_RenderDebugTextFormat(renderer, 2, 4, "Pause");
		SDL_SetRenderScale(renderer, 4.8f, 4.8f);
		SDL_RenderDebugTextFormat(renderer, 4, 90, "Cliquez sur espace pour continuer");
	}
	else if (game_over)
	{
		SDL_SetRenderDrawColor(renderer, 150, 50, 50, 255);
		SDL_RenderClear(renderer);
		SDL_SetRenderDrawColor(renderer, 240, 240, 240, 255);

		SDL_SetRenderScale(renderer, 15.0f, 15.0f);
		SDL_RenderDebugTextFormat(renderer, 2, 4, "Game Over");
		SDL_SetRenderScale(renderer, 4.8f, 4.8f);
		SDL_RenderDebugTextFormat(renderer, 4, 90, "Cliquez sur espace pour rejouer");
	}
	else
	{
		for (int i = 0; i < levels.GetElementsDecors().size(); i++)
		{
			if (!SDL_RenderTexture(renderer, levels.GetElementsDecors()[i]->GetTexture(), NULL, levels.GetElementsDecors()[i]->GetRect())) return false;
		}

		if (levels.GetLevel() > 0 && levels.GetLevel() <= levels.GetMaxLevel())
		{
			for (int i = 0; i < current_enemies.size(); i++)
			{
				SDL_Texture* texture = current_enemies[i]->GetTexture();
				SDL_FRect form = current_enemies[i]->GetForm();
				if (!SDL_RenderTexture(renderer, texture, NULL, &form)) return false;
			}

			if (bombs_zone.size() != 0)
			{
				for (int i = 0; i < bombs_zone.size(); ++i)
				{
					SDL_FRect currentBomb = bombs_zone[i];
					SDL_SetRenderDrawColor(renderer, 255, 191, 107, 255);
					SDL_RenderFillRect(renderer, &currentBomb);
				}
			}

			SDL_FRect form = player.GetForm();
			if (!SDL_RenderTexture(renderer, player.GetTexture(), NULL, &form)) return false;

			if (projectiles.size() != 0)
			{
				for (int i = 0; i < projectiles.size(); ++i)
				{
					SDL_FRect currentProjectile = projectiles[i]->GetForm();
					//SDL_SetRenderDrawColor(renderer, 56, 78, 151, 255);
					//SDL_RenderFillRect(renderer, &currentProjectile);

					if (!SDL_RenderTexture(renderer, projectiles[i]->GetTexture(), NULL, &currentProjectile)) return false;
				}
			}

			SDL_SetRenderScale(renderer, 5.0f, 5.0f);
			SDL_SetRenderDrawColor(renderer, 255, 190, 190, 255);
			SDL_RenderDebugTextFormat(renderer, 10, 155, "Score: %d", score);

			SDL_RenderDebugTextFormat(renderer, 200, 155, "Vie: %d", player.GetHealth());

			SDL_RenderDebugTextFormat(renderer, 100, 155, "Level: %d", levels.GetLevel());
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
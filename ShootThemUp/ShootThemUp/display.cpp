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

bool Display(SDL_Renderer* renderer, LevelManager levels, std::vector<Enemy*>& current_enemies, float time)
{
	SDL_RenderClear(renderer);

	for (int i = 0; i < levels.GetElementsDecors().size(); i++)
	{
		if (!SDL_RenderTexture(renderer, levels.GetElementsDecors()[i].texture, NULL, &levels.GetElementsDecors()[i].rect)) return false;
	}

	for (int i = 0; i < current_enemies.size(); i++)
	{
		// faut que je passe par un new machin
		if (!SDL_RenderTexture(renderer, &current_enemies[i]->GetTexture(), NULL, &current_enemies[i]->GetForm())) return false;
	}

	SDL_RenderPresent(renderer);
	SDL_Delay(12);

	return true;
}

std::vector<Enemy*> UpdateCurrentEnemies(std::vector<Enemy*>& enemies, std::vector<Enemy*>& current_enemies)
{
	for (int i = 0; i < enemies.size(); i++)
	{
		if (enemies[i]->GetTime() == time)
		{
			current_enemies.push_back(enemies[i]);
			enemies.erase(enemies.begin() + i);
		}
	}
}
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

bool Display(SDL_Renderer* renderer, LevelManager levels)
{
	SDL_RenderClear(renderer);

	for (int i = 0; i < levels.GetElementsDecors().size(); i++)
	{
		if (!SDL_RenderTexture(renderer, levels.GetElementsDecors()[i].texture, NULL, &levels.GetElementsDecors()[i].rect)) return false;
	}

	SDL_RenderPresent(renderer);
	SDL_Delay(12);

	return true;
}
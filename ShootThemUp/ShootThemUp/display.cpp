#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <string>

#include "display.hpp"

SDL_Texture* loadTexture(SDL_Renderer* renderer, const char* name) {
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


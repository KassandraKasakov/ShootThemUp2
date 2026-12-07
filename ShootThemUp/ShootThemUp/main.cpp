#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <iostream>
#include <string>
#include <vector>

#include "decors.hpp"
#include "display.hpp"
#include "levelManager.hpp"

int main(int argc, char** argv)
{
	int score = 0;

	SDL_Window* window;
	SDL_Renderer* renderer;
	int width_window = 1000;
	int heigh_window = 700;
	if (!SDL_CreateWindowAndRenderer("Mr. Moneypoly", 1000, 700, NULL, &window, &renderer))//SDL_WINDOW_FULLSCREEN
	{
		return 1;
	}
	
	LevelManager& levels = LevelManager::GetInstance();
	levels.AddElementDecor()

	Decors toit = {{ 0, 0 , 1000.0f, 700.0f }, loadTexture(renderer, "toit.jpg")};
	if (!toit.texture) {
		SDL_DestroyRenderer(renderer);
		SDL_DestroyWindow(window);
		SDL_Quit();
		return 1;
	}

	Decors toit2 = { { 1000.0f, 0 , 1000.0f, 700.0f }, loadTexture(renderer, "toit.jpg") };
	if (!toit2.texture) {
		SDL_DestroyRenderer(renderer);
		SDL_DestroyWindow(window);
		SDL_Quit();
		return 1;
	}

	Uint64 precedent = SDL_GetTicksNS();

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

		const Uint64 maintenant = SDL_GetTicksNS();
		const float dt = std::min((maintenant - precedent) / 1.0e9f, 0.05f);
		precedent = maintenant;

		toit.Move(dt);
		toit2.Move(dt);

		SDL_RenderClear(renderer);

		if (!SDL_RenderTexture(renderer, toit.texture, NULL, &toit.rect)) return false;
		if (!SDL_RenderTexture(renderer, toit2.texture, NULL, &toit2.rect)) return false;

		SDL_RenderPresent(renderer);
		SDL_Delay(12);

	}
	SDL_DestroyTexture(toit.texture);
	SDL_DestroyTexture(toit2.texture);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);

	SDL_Quit();

	return 0;
}
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <algorithm>
#include <cmath>

#include "player.h"


int main(int argc, char** argv)
{
	int score = 0;

	SDL_Window* window;
	SDL_Renderer* renderer;
	SDL_CreateWindowAndRenderer("Mr. Moneypoly", 1000, 700, SDL_WINDOW_RESIZABLE, &window, &renderer);

	Player player;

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
		lastTick = now;

		player.Move(dt);


		SDL_SetRenderDrawColor(renderer, 162, 158, 105, 255);
		SDL_RenderClear(renderer);

		SDL_FRect playerRect = player.GetForm();
		SDL_SetRenderDrawColor(renderer, 155, 108, 94, 255);
		SDL_RenderFillRect(renderer, &playerRect);


		SDL_RenderPresent(renderer);
		SDL_Delay(12);

	}
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);

	SDL_Quit();

	return 0;
}